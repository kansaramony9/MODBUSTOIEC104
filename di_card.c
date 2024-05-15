/**
 * @file modbus_serial.c
 * @author digireach (you@domain.com)
 * @brief
 * @version 1.1
 * @date 2023-06-26
 *
 * @copyright Copyright (c) 2022
 *
 * Compile this program with user defined header 'modbusCommon.c' . Command : 'arm-linux-gnueabihf-gcc modbus_serial.c modbusCommon.c -o modbus_serial'
 * To remove shared memory using cli created use command 'ipcrm -M <keyInDecimal>'
 *
 */

#include <stdio.h>
#include <netinet/in.h>
#include <string.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <fcntl.h>  // for open
#include <unistd.h> // for close
#include <time.h>
#include <errno.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <termios.h> /* POSIX terminal control definitions */
#include <stdbool.h>

// #define MODBUS_CONNECTION_TYPE 1 /* 1 = Modbus Serial, 2 = Modbus TCP.This must be defined before modbusCommon.h */

#include "modbusCommon.h"

int fd;
struct termios options;

#pragma region function declarations

int createDICardShareMemAddress(int rowid, int len, int dtype);
int createModbusStringStatusShareMemAddress(int rowid);
uint8_t getDICardValue(uint16_t diCardNo, int diIndex, datatypeUnion *diData);
// uint8_t getDICardValue(uint16_t diCardNo, int diIndex);
int setDICardData(mapDetailsStruct *mappingDetail, datatypeUnion diCardData);
void modbusSerial(char *arg);
void printResponseByte(unsigned char *buf, int size);
int getStrCount();
int getTotalMappings();

#pragma endregion

int main()
{
    FILE *fp, *fmapSql;

    int modStrCount = getStrCount(), modbusStrCtr = 0, prevModbusAddress = -2, iec104StrCount = getTotalMappings(), iec104StrCtr = 0, unmappedModbusAddressCtr = 0;
    int modbusRowIdStatusSHMIdList[modStrCount], ntSHMIdList[iec104StrCount], rowidWiseMappedModbusCountList[modStrCount];
    char modbusSerialStrArr[modStrCount][SQLITE_RESULT_SIZE], iec104StrArr[iec104StrCount][SQLITE_RESULT_SIZE], iec104Str[SQLITE_RESULT_SIZE], res[SQLITE_RESULT_SIZE] = {0}, mapSqlCommand[400] = {0};
    uint16_t diCardNo = 0, diCardFailedCtr = 0;
    datatypeUnion diCardAnalogVal;

    int rowid = 0, sid = 0, ftype = 0, hadd = 0, ladd = 0, modbusDataPoints = 0, pointsHigherByte = 0, pointsLowerByte = 0, crc1 = 0, crc2, dtype = 0, sadd = 0, map = 0, totalModbusAddress = 0, totalMappedModbusAddress = 0, rowidTotalMappedModbusAddr = 0, serialWriteResp = 0, serialReadResp = 0;

    unsigned char writebuf[12] = {0};
    unsigned char readbuf[255] = {0};
    unsigned char temp[50] = {0};

    float slope, b_yintercept;

    /* Setting global value defined in modbusCommon.h.1 = Modbus Serial, 2 = Modbus TCP, 3= DI Card. */
    ModbusConnectionType = 3;
    setGlobalModbusRespDataStart();

    /* Setting signal alarm handler in case of segmentation fault or killed to reset all */
    setSignalAlarmHandler();

    if (modStrCount <= 0)
    {
        printf("\n No modbus mapping for modbus serial found!\n");
        return 0;
    }

    printf("Connection type : %d ", ModbusConnectionType);

    char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.points,m_str.data_format,m_str.crc_H,m_str.crc_L FROM modbus_str as m_str LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 3 \';";

    mapDetailsStruct *mappingDetails = (mapDetailsStruct *)malloc(iec104StrCount * sizeof(mapDetailsStruct));

    fp = popen(command, "r");

    printf("\nTotalModbus DI Card Str = %d and mappings : %d\n", modStrCount, iec104StrCount);

    while (fgets(modbusSerialStrArr[modbusStrCtr], sizeof(modbusSerialStrArr[modbusStrCtr]), fp) != NULL)
    {

        /* Resetting b_yintercept and slope */
        b_yintercept = 0;
        slope = 0;

        printf("modbusStr %d = %s", modbusStrCtr + 1, modbusSerialStrArr[modbusStrCtr]);

        sscanf(modbusSerialStrArr[modbusStrCtr], "%d|%x|%x|%d|%x|%x|%d|%d|%d|%x|%x", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte, &modbusDataPoints, &dtype, &crc1, &crc2);

        /* Calculating total modbus address available for modbus serial connection */
        totalModbusAddress += modbusDataPoints;

        /*initializing shared memory pointers for current modbus serial rowid. For modbus data format of 32 bit points is twice so dividing by 2*/
        createModbusShareMemAddress(rowid, modbusDataPoints, dtype);

        /* Creating shared memory block for setting modbus string status for current rowid */
        modbusRowIdStatusSHMIdList[modbusStrCtr] = createModbusStringStatusShareMemAddress(rowid);

        /* Get mapped rows for current rowid */
        sprintf(mapSqlCommand, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT map.mapid,map.object_address,map.bit_masking,IFNULL(map.double_as_single,0),map.slave_type,map.address_type,map.points,mod_iec.modbus_addr,IFNULL(mod_iec.bit_no,-1) as bit_no,map.b_yintercept,map.slope FROM map INNER JOIN modbus_iec104_map as mod_iec ON mod_iec.mapid = map.mapid WHERE map.device = '%d' GROUP BY mod_iec.mapid HAVING mod_iec.modbus_addr=0 OR MIN(mod_iec.modbus_addr);\";", rowid);

        fmapSql = popen(mapSqlCommand, "r");

        while (fgets(iec104Str, sizeof(iec104Str), fmapSql) != NULL)
        {
            printf("\n Map SQL Result %d : %s\n", iec104StrCtr + 1, iec104Str);

            /* Float variable used to get data from string buffer and copy to structure members(b_yintercept and slope) due to bus error when set directly using structure member */
            float f1, f2;

            /* Setting data from mapping string by typecasting for given rowid to structure. For float type data, b_yintercept and slope, using external variable since it results into "Bus error (core dumped)" .*/
            sscanf(iec104Str, "%d|%d|%d|%d|%d|%d|%d|%d|%d|%f|%f", &map, &mappingDetails[iec104StrCtr].object_address, &mappingDetails[iec104StrCtr].bit_masking, &mappingDetails[iec104StrCtr].double_pt_as_single_pt, &mappingDetails[iec104StrCtr].asdu, &mappingDetails[iec104StrCtr].address_type, &mappingDetails[iec104StrCtr].points, &mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr, &mappingDetails[iec104StrCtr].bit_no, &b_yintercept, &slope);

            mappingDetails[iec104StrCtr].mapid = map;
            mappingDetails[iec104StrCtr].rowid = rowid;
            mappingDetails[iec104StrCtr].modbus_data_format = dtype;
            mappingDetails[iec104StrCtr].modbus_starting_address = sadd;
            mappingDetails[iec104StrCtr].b_yintercept = b_yintercept;
            mappingDetails[iec104StrCtr].slope = slope;

            if (mappingDetails[iec104StrCtr].bit_masking == 1)
            {

                printf("Bit masking is enabled for rowid : %d , mapping id : %d , previous Modbus AddresS: %d , current modbus address : %d", rowid, map, prevModbusAddress, (int)mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr);
                if ((prevModbusAddress != (int)mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr))
                {
                    /* If bitmasking enable then modbus address used is only 1. Calculating total modbus mapped for all rowids and for individual row id */
                    prevModbusAddress = (int)mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr;
                    totalMappedModbusAddress += 1;
                    rowidTotalMappedModbusAddr += 1;
                }
                printf("\ttotal mapped rows : %d\n", rowidTotalMappedModbusAddr);
            }
            else
            {
                /* If bitmasking disable then adding current rowid to total modbus points and current row id available points. Calculating total modbus mapped for all rowids and for individual row id. */

                totalMappedModbusAddress += (ftype <= 2) && (mappingDetails[iec104StrCtr].asdu >= 4 && mappingDetails[iec104StrCtr].asdu <= 6) ? mappingDetails[iec104StrCtr].points * 2 : mappingDetails[iec104StrCtr].points;
                rowidTotalMappedModbusAddr += (ftype <= 2) && (mappingDetails[iec104StrCtr].asdu >= 4 && mappingDetails[iec104StrCtr].asdu <= 6) ? mappingDetails[iec104StrCtr].points * 2 : mappingDetails[iec104StrCtr].points;
            }

            if (mappingDetails[iec104StrCtr].address_type == 0)
            {
                /**
                 * @brief Set the Unstructured Mapping Details object
                 * If Unstructured type , set mapping bit, modbus address & iec104 address list to given mappingDetails index
                 * Creates individual shared memory block for each object address.
                 */

                setUnstructuredMappingDetails(&mappingDetails[iec104StrCtr]);

                // if (mappingDetails[iec104StrCtr].address_type == 0 && mappingDetails[iec104StrCtr].bit_masking == 0)
                // {

                //     printf("\n*************(TESTING )************************");
                //     for (size_t ik = 0; ik < mappingDetails[iec104StrCtr].points; ik++)
                //     {
                //         printf("\n %d : %d", ik, *(mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr + ik));
                //     }

                //     printf("\n*************(TESTING ENDS)************************");
                // }
            }
            else
            {
                /* If structured type, as object address are in sequence creating shared memory block of size points with key same as object address*/
                createIEC104ShareMemAddress((int)mappingDetails[iec104StrCtr].object_address, mappingDetails[iec104StrCtr].points, mappingDetails[iec104StrCtr].asdu);
            }

            /* Creating shared memory block for NT flag with mapid as its identifier. */
            ntSHMIdList[iec104StrCtr] = createNTFlagShareMemAddress(mappingDetails[iec104StrCtr].mapid);

            /* Clearing iec104 mapping string buffer */
            memset(iec104Str, 0, sizeof(iec104Str));
            iec104StrCtr++;

        } /* end of while, reading all mapped rows for given row id */

        printf("\n Rowid %d has total mapped points %d \n", rowid, rowidTotalMappedModbusAddr);
        /* Setting current row id mapped modbus address count */
        rowidWiseMappedModbusCountList[modbusStrCtr] = rowidTotalMappedModbusAddr;

        // printf("\n i = %d, Rowid = %d, modbus SHM = %d, Object Address = %d, iec104 SHM = %d, mapid = %d, ntflag SHM = %d\n", i, rowid, modbusSHMIdList[i], objAdd, iec104SHMIdList[i], map, ntSHMIdList[i]);

        /* Setting current row id modbus address to 0 to count next row id mapped modbus addres.*/
        rowidTotalMappedModbusAddr = 0;

        /* Setting previous modbus address to -ve since it used in comparison between two iec104 mapping string of same rowid where bit_masking is enabled and also since modbus address maybe 0 so assigning -ve value to avoid clash.*/
        prevModbusAddress = -2;

        /* modbus string counter */
        modbusStrCtr++;

        // printf("\n ^222Inside while Mapping row id : %d, data format : %d\n", mappingDetails[0].rowid, mappingDetails[0].modbus_data_format);

    } /* end of while, reading all rowids for given ip */

    pclose(fp);

    int unmappedModbusAddressList[totalModbusAddress - totalMappedModbusAddress];

    printf("\n Total modbus address : %d , Total mapped modbus address %d , Total unmapped modbus address : %d \n ", totalModbusAddress, totalMappedModbusAddress, totalModbusAddress - totalMappedModbusAddress);

    /* Setting all unmapped modbus address for all rowids into array */
    // if ((totalModbusAddress - totalMappedModbusAddress) != 0)
    // {
    //     setUnmappedModbusAddress(modbusSerialStrArr[0], modStrCount, unmappedModbusAddressList, mappingDetails, totalModbusAddress - totalMappedModbusAddress);
    // }

    /*Connecting to serial port*/

    sleep(1);
    while (1)
    {

        // setting all mapping flag to 1;
        // resetNTFlagList(ntSHMIdList, iec104StrCount);

        // setting all modbus string flag to 0
        // resetAllModbusStatus(modbusRowIdStatusSHMIdList, modStrCount);

        while (1)
        {
            printf("\n ================================");
            /* Resetting unmapped list modbus counter to be updated again */
            unmappedModbusAddressCtr = 0;
            modbusStrCtr = 0;
            iec104StrCtr = 0;

            /* Send/Received modbus over tcp for each row id */
            while (modbusStrCtr < modStrCount)
            {
                /* Updating current modbus string rowid status to 1 indicating data received successfully to shared memory.*/
                datatypeUnion modbusResponseStatus;
                // datatypeUnion modbu;
                modbusResponseStatus.uc = 0;

                serialReadResp = 0;
                serialWriteResp = 0;
                uint8_t expectedModbusBytes = 0;

                printf("\n modbusSerialStrArr[%d] = %s", modbusStrCtr, modbusSerialStrArr[modbusStrCtr]);

                sscanf(modbusSerialStrArr[modbusStrCtr], "%d|%x|%x|%d|%x|%x|%d|%d|%d|%x|%x", &rowid, &sid, &ftype, &diCardNo, &hadd, &ladd, &pointsLowerByte, &modbusDataPoints, &dtype, &crc1, &crc2);

                // diCardAnalogVal = getDICardValue(diCardNo);

                // getDICardValue(diCardNo, 0, &diCardAnalogVal);
                // getDICardValue(diCardNo, 1, &diCardAnalogVal);

                // diCardAnalogVal.c[0] = getDICardValue(diCardNo, 0);
                // diCardAnalogVal.c[1] = getDICardValue(diCardNo, 1);
                do
                {

                    if (getDICardValue(diCardNo, 0, &diCardAnalogVal) && getDICardValue(diCardNo, 1, &diCardAnalogVal))
                    {
                        diCardFailedCtr = 0;
                        /* If DI Card is read successfully */
                        printf("\n For DI card no : 0x%x (1-8 DI)  value is 0x%x | (9-16 DI)  value is 0x%x", diCardNo, diCardAnalogVal.c[0], diCardAnalogVal.c[1]);
                        if (iec104StrCount != 0)
                        {
                            printf("\nChecking for mapping for current row id : %d, iec104 string counter : %d, total iec104 string : %d \n", rowid, iec104StrCtr, iec104StrCount);

                            while (iec104StrCtr < iec104StrCount)
                            // while (mappingDetails[iec104StrCtr].rowid == rowid)
                            {
                                /* looping through all mapped strings for current row id data to set Modbus & IEC104 Data to shared memory */
                                printf("Inside else---while,::::::::::::::: iec104 str ctr : %d ::::::::::::::::::::::: \n", iec104StrCtr);
                                if (mappingDetails[iec104StrCtr].rowid != rowid)
                                {
                                    printf("Inside else---while, breaking before setting no matching rowid found (%d !=  %d)!", mappingDetails[iec104StrCtr].rowid, rowid);
                                    break;
                                }

                                printf("\n Inside else---while, rowid : %d, mapid : %d", mappingDetails[iec104StrCtr].rowid, mappingDetails[iec104StrCtr].mapid);

                                /* Comparing received bytes with sent bytes to verify data */
                                // if ()
                                // {
                                modbusResponseStatus.uc = 1;
                                // printf("\n tttt : %x | %x", diCardAnalogVal.c[0], diCardAnalogVal.c[1]);
                                setDICardData(&mappingDetails[iec104StrCtr], diCardAnalogVal);
                                // }

                                iec104StrCtr++;
                            }
                        }
                    }
                    else
                    {

                        /* If Error reading DI Card */
                        modbusResponseStatus.uc = 0;

                        diCardFailedCtr++;

                        printf("\n Error reading DI Card card no : 0x%x | Failed Ctr: %d ", diCardNo, diCardFailedCtr);
                        if (diCardFailedCtr == 5)
                        {

                            datatypeUnion ntData;
                            ntData.uc = 1;

                            while (iec104StrCtr < iec104StrCount)
                            {
                                /* Breaking loop if mapping not found for current rowid.*/
                                if (mappingDetails[iec104StrCtr].rowid != rowid)
                                {
                                    printf("Inside if---while, breaking before setting no matching rowid found (%d !=  %d)!", mappingDetails[iec104StrCtr].rowid, rowid);
                                    break;
                                }

                                /* Resetting mapid NT Flag. No data found.*/
                                updateValueToShareMemory(NT_SHMEM_START_ADDR + mappingDetails[iec104StrCtr].mapid, &ntData, 0, TYPE_BINARY, 1);

                                iec104StrCtr++;
                            }
                            // resetting di_Card counter
                            diCardFailedCtr = 0;
                            usleep(10000);
                        }
                    }

                } while (diCardFailedCtr != 0);

                updateValueToShareMemory(MODBUS_STATUS_START_ADDR + rowid, &modbusResponseStatus, 0, TYPE_BINARY, 1);

                /* Incrementing modbus string array index */
                modbusStrCtr++;

                rowid = 0;
                sadd = 0;
                b_yintercept = 0;
                slope = 0;
                // usleep(10000);
                usleep(10000);
                // sleep(5);
                // sleep(1);
            }

            // if ((serialReadResp == ModbusRespDataStart && readbuf[ModbusRespDataStart - 1] == 0xb) || serialReadResp <= 0 || serialWriteResp <= 0)
            // {
            //     // reconnect with tcp so breaking loop

            //     break;
            // }
            // sleep(2); // delay after sending all requests
            // sleep(1);
            // usleep(50000);
        }
    }

    printf("\nExiting from main function. ");
    return 0;
}

int createDICardShareMemAddress(int rowid, int len, int dtype)
{
    char keyName[20] = {0};
    int key, shmid;
    sprintf(keyName, "m_%d", rowid);

    key = DICARD_SHMEM_START_ADDR + rowid;

    /*For binary required byte is 1 else for other datatypes using 4 bytes*/
    if (dtype == 1)
    {
        if (len % 8 != 0)
        {
            len = len + (8 - (len % 8));
        }
        shmid = shmget(key, sizeof(unsigned char) * len, 0666 | IPC_CREAT);
    }
    else
    {
        shmid = shmget(key, 4 * len, 0666 | IPC_CREAT);
    }

    if (shmid < 0)
    {
        perror("\nError creating error for row id :");
        printf("%d\n", rowid);
        return -1;
    }
    return shmid;
}

int createDICardStatusShareMemAddress(int rowid)
{
    char keyName[20] = {0};
    int key, shmid;

    key = DICARD_STATUS_START_ADDR + rowid;
    shmid = shmget(key, sizeof(unsigned char), 0666 | IPC_CREAT);
    // key = ftok(keyName, 34);
    if (shmid < 0)
    {
        perror("\nError creating shared memory of nt flag.\n ");
        return -1;
    }
    return shmid;
}
void printResponseByte(unsigned char *buf, int size)
{

    //    for (int i = 0; *(buf + i) != '\0'; i++)
    for (int i = 0; i < size; i++)
    {
        printf("%02X ", *(buf + i));
    }
    printf("\n");
}

int getStrCount()
{
    FILE *fsql;
    int count = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from modbus_str where connection_type = 3 \';", "r");

    fscanf(fsql, "%d", &count);
    fclose(fsql);
    return count;
}

/**
 * @brief Gets count of all mapping string for serial connection
 *
 * @return int
 */
int getTotalMappings()
{
    // printf("\n INSIDE getStrCountByIP %s", ip);
    FILE *fsql;
    int count = 0;
    char strCountCommand[220] = {0};
    sprintf(strCountCommand, "sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from modbus_str m_str INNER JOIN map ON m_str.rowid = map.device WHERE m_str.connection_type = 3 \';");

    fsql = popen(strCountCommand, "r");
    fscanf(fsql, "%d", &count);
    // printf("\n Total Modbus Strings : %d", count);
    pclose(fsql);
    return count;
}

uint8_t getDICardValue(uint16_t diCardNo, int diIndex, datatypeUnion *diData)
// uint8_t getDICardValue(uint16_t diCardNo, int diIndex)
{
    FILE *fcmd, *fcmd1;
    datatypeUnion val;
    uint8_t t1, t2;
    char strCountCommand1[100] = {0}, strCountCommand2[100] = {0}, res[50] = {0};

    /* Reading first 8 bit analog converted value */
    sprintf(strCountCommand1, " /usr/sbin/i2cget -y 1 0x%x %d", diCardNo, diIndex);
    fcmd = popen(strCountCommand1, "r");
    // fscanf(fcmd, "%x", &val.c[0]);
    fscanf(fcmd, "%s", &res);
    pclose(fcmd);

    if (strlen(res) == 0)
    {
        return false;
    }
    sscanf(res, "%x", &t1);

    diData->c[diIndex] = t1;
    // val.c[0] = t1;
    // printf("\n res : %s | len : %d | data : %x", res, strlen(res), diData->c[diIndex]);

    // printf("\n For DI card no : 0x%x (1-8 DI) | cmd '%s' | value is 0x%x", diCardNo, strCountCommand1, val.c[0]);
    return true;
}

// uint8_t getDICardValue(uint16_t diCardNo, int diIndex)
// {
//     FILE *fcmd, *fcmd1;
//     datatypeUnion val;
//     uint8_t t1, t2;
//     char strCountCommand1[100] = {0}, strCountCommand2[100] = {0}, res[50] = {0};

//     /* Reading first 8 bit analog converted value */
//     sprintf(strCountCommand1, " /usr/sbin/i2cget -y 1 0x%x %d", diCardNo, diIndex);
//     fcmd = popen(strCountCommand1, "r");
//     // fscanf(fcmd, "%x", &val.c[0]);
//     fscanf(fcmd, "%x", &t1);
//     pclose(fcmd);
//     // val.c[0] = t1;
//     printf("\n t1 : %x", t1);
//     // printf("\n For DI card no : 0x%x (1-8 DI) | cmd '%s' | value is 0x%x", diCardNo, strCountCommand1, val.c[0]);
//     return t1;
// }
// datatypeUnion getDICardValue(uint16_t diCardNo)
// {
//     FILE *fcmd, *fcmd1;
//     datatypeUnion val;
//     uint8_t t1, t2;
//     char strCountCommand1[100] = {0}, strCountCommand2[100] = {0};

//     /* Reading first 8 bit analog converted value */
//     sprintf(strCountCommand1, "i2cget -y 1 0x%x 0", diCardNo);
//     fcmd = popen(strCountCommand1, "r");
//     // fscanf(fcmd, "%x", &val.c[0]);
//     fscanf(fcmd, "%x", &t1);
//     pclose(fcmd);
//     val.c[0] = t1;
//     printf("\n For DI card no : 0x%x (1-8 DI) | cmd '%s' | value is 0x%x", diCardNo, strCountCommand1, val.c[0]);

//     // memset(strCountCommand, '\0', sizeof(strCountCommand));

//     /* Reading last 8 bit analog converted value */
//     sprintf(strCountCommand2, "i2cget -y 1 0x%x 1", diCardNo);
//     fcmd1 = popen(strCountCommand2, "r");
//     // fscanf(fcmd1, "%x", &val.c[1]);
//     // fscanf(fcmd1, "%x", &t2);
//     // val.c[1] = t2;
//     pclose(fcmd1);
//     // printf("\n For DI card no : 0x%x (9-16 DI) | cmd '%s' | value is 0x%x\r\n", diCardNo, strCountCommand2, val.c[1]);

//     // printf("\n Total Modbus Strings : %d", count);
//     return val;
// }

int setDICardData(mapDetailsStruct *mappingDetail, datatypeUnion diCardData)
{

    uint8_t bitMapStartNo = 0, currentBitNo = 0, currentBit1Val = 0, currentBit0Val = 0, dataBitNo = 0, dataByte = 0;
    uint16_t points = mappingDetail->points, iec104CurrentObjectAddress = 0, iec104ObjectAddressCtr = 0;
    bool isDoublePoint = false;
    datatypeUnion ntData, iec104Data, modbusData;

    // bitMapStartNo = mappingDetail->bit_no;

    /* Checking if ASDU type is Double point . Returns true if ASDU type is between 4 and 6*/
    isDoublePoint = (mappingDetail->asdu >= 4) && (mappingDetail->asdu <= 6) && mappingDetail->double_pt_as_single_pt != 1;

    /* For Double point, modbus points is 2x*/
    if (isDoublePoint)
    {

        points = mappingDetail->points * 2;
    }

    /* Setting Modbus Data */
    updateValueToShareMemory(MODBUS_SHMEM_START_ADDR + mappingDetail->rowid, &diCardData, 0, TYPE_UNSIGN_INT16, 1);

    printf("\n Inside setDICardData, points : %d, asdu : %d, 1-8 DI Val : 0x%x, 9-16 DI Val : 0x%x", points, mappingDetail->asdu, diCardData.c[0], diCardData.c[1]);
    for (int i = 0; i < points; i++)
    {
        /* Bitmasking is enabled and bit no is not in sequence so getting bit no from array by adding array address with offset value. */
        currentBitNo = *(mappingDetail->bit_no + i);

        /* Also if ASDU type is double point then total mapping structures  would be half of current points that is used for this loop(for double point it is already multiplied by 2 before for loop) so indexing will be half of current index.*/
        iec104CurrentObjectAddress = isDoublePoint ? *(mappingDetail->object_address + (i / 2)) : *(mappingDetail->object_address + i);

        /* As object address are not in sequence for Unstructured type, each object address has its own unique key location in shared memory address by its address */
        iec104ObjectAddressCtr = 0;

        dataBitNo = currentBitNo % 8;

        dataByte = diCardData.c[currentBitNo / 8];

        /* Getting DI data for current bit */
        currentBit1Val = !(dataByte >> dataBitNo & 1);

        if (isDoublePoint && (i % 2 == 0))
        {
            /* If double point and reading first point then skip and get 2nd point value then set IEC104 value */
            currentBit0Val = currentBit1Val;
            continue;
        }

        if (mappingDetail->asdu >= 1 && mappingDetail->asdu <= 3) // SINGLE POINT
        {
            iec104Data.uc = currentBit1Val;
            printf("\n %d : address type : %d , current Bit : %d, analog value : %x, bit value : %d ,iec104 address : %d \n", i, mappingDetail->address_type, currentBitNo, dataByte, currentBit1Val, iec104CurrentObjectAddress);
            updateValueToShareMemory(iec104CurrentObjectAddress, &iec104Data, 0, TYPE_BINARY, 1);
        }
        else if (mappingDetail->asdu >= 4 && mappingDetail->asdu <= 6) // DOUBLE POINT
        {
            /**
             * @brief Considering single point as double point
             *
             */
            if (mappingDetail->double_pt_as_single_pt == 1)
            {
                printf("\n %d : address type : %d , current Bit : %d, analog value : %x, (Double as Single) bit value : %d ,iec104 address : %d \n", i, mappingDetail->address_type, currentBitNo, dataByte, currentBit1Val, iec104CurrentObjectAddress);
                if (currentBit1Val == 0)
                {
                    /* For single point value 0(OFF) = Double point 1 (OFF) */
                    iec104Data.uc = 1;
                }
                else if (currentBit1Val == 1)
                {
                    /* For single point value 1(ON) = Double point 2 (ON) */
                    iec104Data.uc = 2;
                }
                else
                {
                    iec104Data.uc = 0;
                }
            }
            else
            {

                iec104Data.uc = getDoublePointValue(currentBit0Val, currentBit1Val);
            }
            printf("\n %d : address type : %d , current Bit : %d, analog value : %x, bit value : %d ,iec104 address : %d \n", i, mappingDetail->address_type, currentBitNo, dataByte, iec104Data.uc, iec104CurrentObjectAddress);
            // printf("\nIn spanconversation, Double point 4/5/6 point0 Val = %d, point1 Val = %d, iec104 Val = %d\n", mdbusData0->uc, mdbusData1->uc, iec104Data.uc);
            updateValueToShareMemory(iec104CurrentObjectAddress, &iec104Data, 0, TYPE_BINARY, 1);
        }
    }
    ntData.uc = 0;
    updateValueToShareMemory(NT_SHMEM_START_ADDR + mappingDetail->mapid, &ntData, 0, TYPE_BINARY, 1);
}