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
#include <stdint.h>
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
#include <stdbool.h>
#include <termios.h> /* POSIX terminal control definitions */
#include <errno.h>

// #define MODBUS_CONNECTION_TYPE 1 /* 1 = Modbus Serial, 2 = Modbus TCP.This must be defined before modbusCommon.h */

#include "modbusCommon.h"

int fd;
struct termios options;
int LIVE_DATA_TIMEOUT_IN_SECONDS = 30;

#pragma region function declarations

void modbusSerial(char *arg);
void printResponseByte(unsigned char *buf, int size);
int getModbusStrCount();
int getTotalMappings();
void readHTTPDataFromSharedMemory(int key, int len, int dtype, int addr, uint8_t *dataPtr);
int setHTTP_IEC104MappingData(mapDetailsStruct *mappingDetail, unsigned char *readbuf, int rowidModbusCount, int isDataOld);
long getModbusDataTimestampFromSharedMem(int rowid);
long get_current_timestamp_in_seconds();
void createModbusBytes(int coil_values[], int num_coils, unsigned char *modbusBytes, int *num_bytes);
int checkSharedMemExists(int key, int len);
int createModbusDataTimestampSharedMem(int rowid);

#pragma endregion

int main()
{

    FILE *fp, *fmapSql;
    long currentTimestamp, modbusDataTimestamp;
    int isDataOld;
    int modStrCount = getModbusStrCount(), modbusStrCtr = 0, prevModbusAddress = -2, iec104StrCount = getTotalMappings(), iec104StrCtr = 0, unmappedModbusAddressCtr = 0;
    int modbusRowIdStatusSHMIdList[modStrCount], ntSHMIdList[iec104StrCount], rowidWiseMappedModbusCountList[modStrCount];
    char modbusSerialStrArr[modStrCount][SQLITE_RESULT_SIZE], iec104StrArr[iec104StrCount][SQLITE_RESULT_SIZE], iec104Str[SQLITE_RESULT_SIZE], res[SQLITE_RESULT_SIZE] = {0}, mapSqlCommand[400] = {0};
    datatypeUnion defaultTimestamp;

    int rowid = 0, sid = 0, ftype = 0, hadd = 0, ladd = 0, modbusDataPoints = 0, pointsHigherByte = 0, pointsLowerByte = 0, crc1 = 0, crc2, dtype = 0, sadd = 0, map = 0, totalModbusAddress = 0, totalMappedModbusAddress = 0, rowidTotalMappedModbusAddr = 0, serialWriteResp = 0, serialReadResp = 0;

    unsigned char writebuf[12] = {0};
    unsigned char readbuf[255] = {0};
    unsigned char temp[50] = {0};

    float slope, b_yintercept;

    /* Setting global value defined in modbusCommon.h.1 = Modbus Serial, 2 = Modbus TCP. 3 = DI Card. 4 = Remote IFD*/
    ModbusConnectionType = 4;
    ModbusRespDataStart = 3;
    // setGlobalModbusRespDataStart();

    /* Setting signal alarm handler in case of segmentation fault or killed to reset all */
    setSignalAlarmHandler();

    if (modStrCount <= 0)
    {
        printf("\n No device registered of 'Remote IFD'!\n");
        return 0;
    }

    printf("Connection type : %d , response start byte index : %d", ModbusConnectionType, ModbusRespDataStart);
    char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.points,m_str.data_format,m_str.crc_H,m_str.crc_L FROM modbus_str as m_str LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 4 \';";

    mapDetailsStruct *mappingDetails = (mapDetailsStruct *)malloc(iec104StrCount * sizeof(mapDetailsStruct));

    fp = popen(command, "r");

    printf("\nTotalModbus Remote IFD Str = %d and mappings : %d\n", modStrCount, iec104StrCount);

    while (fgets(modbusSerialStrArr[modbusStrCtr], sizeof(modbusSerialStrArr[modbusStrCtr]), fp) != NULL)
    {

        /* Resetting b_yintercept and slope */
        b_yintercept = 0;
        slope = 0;

        printf("modbusStr %d = %s", modbusStrCtr + 1, modbusSerialStrArr[modbusStrCtr]);

        sscanf(modbusSerialStrArr[modbusStrCtr], "%d|%x|%x|%d|%x|%x|%d|%d|%d|%x|%x", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte, &modbusDataPoints, &dtype, &crc1, &crc2);

        /* Calculating total modbus address available for modbus serial connection */
        totalModbusAddress += modbusDataPoints;

        int checkSize = 0, len = modbusDataPoints;
        if (dtype == 1)
        {
            if (len % 8 != 0)
            {
                len = len + (8 - (len % 8));
            }
            checkSize = len;
        }
        else
        {
            checkSize = 4 * len;
        }

        /* CHecking if given rowid shared memory block is created or not*/
        if (checkSharedMemExists(MODBUS_SHMEM_START_ADDR + rowid, checkSize) != 1)
        {
            printf("\r\n No shared memory block of modbus data for rowid : %d. So creating one at %p", rowid, MODBUS_SHMEM_START_ADDR + rowid);

            /*initializing shared memory pointers for current modbus serial rowid. For modbus data format of 32 bit points is twice so dividing by 2*/
            createModbusShareMemAddress(rowid, modbusDataPoints, dtype);
        }

        if (checkSharedMemExists(MODBUS_TIMESTAMP_SHMEM_START_ADDR + rowid, sizeof(long)) != 1)
        {
            printf("\r\n No shared memory block of modbus data timestamp found for rowid : %d. So creating one at %p", rowid, MODBUS_TIMESTAMP_SHMEM_START_ADDR + rowid);
            createModbusDataTimestampSharedMem(rowid);
            memset(defaultTimestamp.c, '\0', sizeof(defaultTimestamp.c));
            updateValueToShareMemory(MODBUS_TIMESTAMP_SHMEM_START_ADDR + rowid, &defaultTimestamp, 0, TYPE_UNSIGN_INT32, 1);
        }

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
            mappingDetails[iec104StrCtr].modbus_starting_address = sadd - 1;
            mappingDetails[iec104StrCtr].b_yintercept = b_yintercept;
            mappingDetails[iec104StrCtr].slope = slope;

            if (mappingDetails[iec104StrCtr].bit_masking == 1)
            {

                printf("Bit masking is enabled for rowid : %d , mapping id : %d , previous Modbus AddresS: %d , current modbus address : %d", rowid, map, prevModbusAddress, (intptr_t)mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr);
                if ((prevModbusAddress != (intptr_t)mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr))
                {
                    /* If bitmasking enable then modbus address used is only 1. Calculating total modbus mapped for all rowids and for individual row id */
                    prevModbusAddress = (intptr_t)mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr;
                    totalMappedModbusAddress += 1;
                    rowidTotalMappedModbusAddr += 1;
                }
                printf("total mapped rows : %d\n", rowidTotalMappedModbusAddr);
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
                createIEC104ShareMemAddress((intptr_t)mappingDetails[iec104StrCtr].object_address, mappingDetails[iec104StrCtr].points, mappingDetails[iec104StrCtr].asdu);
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
    if ((totalModbusAddress - totalMappedModbusAddress) != 0)
    {
        setUnmappedModbusAddress(modbusSerialStrArr[0], modStrCount, unmappedModbusAddressList, mappingDetails, totalModbusAddress - totalMappedModbusAddress);
    }

    sleep(1);
    while (1)
    {

        // setting all mapping flag to 1;
        // resetNTFlagList(ntSHMIdList, iec104StrCount);

        // setting all modbus string flag to 0
        // resetAllModbusStatus(modbusRowIdStatusSHMIdList, modStrCount);

        while (1)
        {

            /* Resetting unmapped list modbus counter to be updated again */
            unmappedModbusAddressCtr = 0;
            modbusStrCtr = 0;
            iec104StrCtr = 0;

            /* Send/Received modbus over tcp for each row id */
            while (modbusStrCtr < modStrCount)
            {
                /* Updating current modbus string rowid status to 1 indicating data received successfully to shared memory.*/
                datatypeUnion modbusResponseStatus;
                modbusResponseStatus.uc = 0;

                serialReadResp = 0;
                serialWriteResp = 0;
                uint8_t expectedModbusBytes = 0, totalReadBytes = 0;

                printf("\n modbusSerialStrArr[%d] = %s", modbusStrCtr, modbusSerialStrArr[modbusStrCtr]);

                sscanf(modbusSerialStrArr[modbusStrCtr], "%d|%x|%x|%d|%x|%x|%d|%d|%d|%x|%x", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte, &modbusDataPoints, &dtype, &crc1, &crc2);

                sadd--;

                if (ftype >= 3)
                {
                    /**
                     * @brief Calculating total response bytes the slave device should return for holding (03)/ input register (04)
                     *  where 5 = slave Id (1 byte) + func. code (1 byte) + total bytes( 1 byte) + crc (2 bytes)
                     **/
                    expectedModbusBytes = 5 + (pointsLowerByte * 2);
                    totalReadBytes = pointsLowerByte * 2;
                }
                else
                {
                    /**
                     * @brief Calculating total response bytes the slave device should return for coil (01)/ input status (02)
                     *  where 5 = slave Id (1 byte) + func. code (1 byte) + total bytes( 1 byte) + crc (2 bytes)
                     **/

                    expectedModbusBytes = pointsLowerByte % 8 == 0 ? 5 + (pointsLowerByte / 8) : 5 + ((pointsLowerByte / 8) + 1);
                    totalReadBytes = pointsLowerByte % 8 == 0 ? (pointsLowerByte / 8) : ((pointsLowerByte / 8) + 1);
                }

                writebuf[0] = sid;
                writebuf[1] = ftype;
                writebuf[2] = hadd;
                writebuf[3] = ladd;
                writebuf[4] = pointsHigherByte;
                writebuf[5] = pointsLowerByte;
                writebuf[6] = crc1;
                writebuf[7] = crc2;

                printf("\na.Write Respone %d : ", serialWriteResp);
                printf("%x %x %x %x %x %x %x %x\n", writebuf[0], writebuf[1], writebuf[2], writebuf[3], writebuf[4], writebuf[5], writebuf[6], writebuf[7]);

                readbuf[0] = sid;
                readbuf[1] = ftype;
                readbuf[2] = totalReadBytes;
                readHTTPDataFromSharedMemory(MODBUS_SHMEM_START_ADDR + rowid, modbusDataPoints, dtype, sadd, readbuf);

                /* Using strlen returns character received until null character and not entire length i.e. 255.Since read() function does not provide correct value of received bytes from slave device so using strlen() then reseting entire buffer. */
                // serialReadResp = strlen(readbuf);
                printf("b.Read Response %d , Expected Length %d : ", serialReadResp, expectedModbusBytes);
                printf("\n Print the all byte \n");
                printResponseByte(readbuf, expectedModbusBytes);

                currentTimestamp = get_current_timestamp_in_seconds(); // revert to this
                modbusDataTimestamp = getModbusDataTimestampFromSharedMem(rowid);

                isDataOld = (currentTimestamp - modbusDataTimestamp) > LIVE_DATA_TIMEOUT_IN_SECONDS ? 1 : 0;

                modbusResponseStatus.uc = !isDataOld;

                printf("rowid : %d | Current timestamp in seconds : %ld | data timestamp in seconds : %ld | is data old : %d \n", rowid, currentTimestamp, modbusDataTimestamp, isDataOld);
                // if ((serialReadResp == ModbusRespDataStart && readbuf[ModbusRespDataStart - 1] == 0xb) || serialReadResp <= 0 || serialWriteResp <= 0 || !(readbuf[0] == writebuf[0] && readbuf[1] == writebuf[1] && expectedModbusBytes == serialReadResp))
                // {
                //     // printf("Breaking from main send/receive while loop.\n");
                //     printf("Incorrect data received !\n");

                //     datatypeUnion ntData;
                //     ntData.uc = 1;
                //     while (iec104StrCtr < iec104StrCount)
                //     {
                //         printf("Inside if---while,::::::::::::::: iec104 str ctr : %d ::::::::::::::::::::::: \n", iec104StrCtr);

                //         /* Breaking loop if mapping not found for current rowid.*/
                //         if (mappingDetails[iec104StrCtr].rowid != rowid)
                //         {
                //             printf("Inside if---while, breaking before setting no matching rowid found (%d !=  %d)!", mappingDetails[iec104StrCtr].rowid, rowid);
                //             break;
                //         }

                //         /* Resetting mapid NT Flag. No data found.*/
                //         updateValueToShareMemory(NT_SHMEM_START_ADDR + mappingDetails[iec104StrCtr].mapid, &ntData, 0, TYPE_BINARY, 1);

                //         iec104StrCtr++;
                //     }

                //     /* Setting modbusData for all unmapped modbus address for current rowid */
                //     if ((modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]) != 0)
                //     {
                //         unmappedModbusAddressCtr = unmappedModbusAddressCtr + (modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]);
                //     }

                //     // break;
                // }
                // else
                // {
                if (iec104StrCount != 0)
                {
                    printf("Checking for mapping for current row id : %d, iec104 string counter : %d, total iec104 string : %d \n", rowid, iec104StrCtr, iec104StrCount);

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

                        setHTTP_IEC104MappingData(&mappingDetails[iec104StrCtr], readbuf, modbusDataPoints, isDataOld);
                        // }

                        iec104StrCtr++;
                    }
                }
                // }

                /* Setting modbusData for all unmapped modbus address for current rowid */
                // if ((modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]) != 0)
                // {
                //     unmappedModbusAddressCtr = setUnmappedModbusAddressData(readbuf, rowid, dtype, sadd, modbusDataPoints, unmappedModbusAddressList, unmappedModbusAddressCtr, modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]);
                // }
                // }

                updateValueToShareMemory(MODBUS_STATUS_START_ADDR + rowid, &modbusResponseStatus, 0, TYPE_BINARY, 1);

                /* Incrementing modbus string array index */
                modbusStrCtr++;

                rowid = 0;
                sadd = 0;
                b_yintercept = 0;
                slope = 0;
                currentTimestamp = 0;
                modbusDataTimestamp = 0;
                isDataOld = -1;

                memset(readbuf, 0, sizeof(readbuf));
                memset(writebuf, 0, sizeof(writebuf));

                usleep(150000);
            }

            if ((serialReadResp == ModbusRespDataStart && readbuf[ModbusRespDataStart - 1] == 0xb) || serialReadResp <= 0 || serialWriteResp <= 0)
            {
                // reconnect with tcp so breaking loop

                break;
            }
            sleep(150000); // delay after sending all requests
        }
    }
    close(fd); /* Closing serial port */

    printf("\nExiting from main function. ");
    return 0;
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

int getModbusStrCount()
{
    FILE *fsql;
    int count = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from modbus_str where connection_type = 4 \';", "r");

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
    sprintf(strCountCommand, "sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from modbus_str m_str INNER JOIN map ON m_str.rowid = map.device WHERE m_str.connection_type = 4 \';");

    fsql = popen(strCountCommand, "r");
    fscanf(fsql, "%d", &count);
    // printf("\n Total Modbus Strings : %d", count);
    pclose(fsql);
    return count;
}

void readHTTPDataFromSharedMemory(int key, int len, int dtype, int addr, uint8_t *dataPtr)
{
    uint16_t i = 0, dataCtr = 0, totalBytes = 0;
    int shmid;
    uint8_t *ptr;
    if (dtype == 1)
    {
        if (len % 8 != 0)
        {
            len = len + (8 - (len % 8));
        }

        shmid = shmget(key, sizeof(unsigned char) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);

        totalBytes = sizeof(unsigned char) * len;

        // Example coil values: 1, 1, 0, 1, 0, 0, 1, 0, 1, 1
        int coil_values[totalBytes];
        int num_coils = sizeof(coil_values) / sizeof(coil_values[0]);

        for (i = 0; i < totalBytes; i++)
        {
            coil_values[i] = *(ptr + i);
            // printf("\r\n i : %d | data : %x ", i, *(dataPtr + dataCtr));
        }

        // Array to store Modbus coil bytes
        unsigned char modbusBytes[(num_coils + 7) / 8]; // Enough space to store the coil bytes (rounded up)
        int num_bytes = 0;                              // Number of bytes generated

        // Create Modbus bytes
        createModbusBytes(coil_values, num_coils, modbusBytes, &num_bytes);

        // Print the resulting Modbus bytes
        printf("Number of Modbus bytes: %d\n", num_bytes);
        for (dataCtr = 3, i = 0; i < num_bytes; dataCtr++, i++)
        {
            printf("Byte %d: 0x%02X\n", i + 1, modbusBytes[i]);
            *(dataPtr + dataCtr) = modbusBytes[i];
        }
    }
    else
    {
        shmid = shmget(key, 4 * len, 0666 | IPC_EXCL);
        totalBytes = 4 * len;

        // printf("\r\n In readHTTPDataFromSharedMemory, Received shmid : %d, total bytes : %d", shmid, totalBytes);
        ptr = shmat(shmid, NULL, 0);

        for (dataCtr = 3, i = 0; i < totalBytes; dataCtr++, i++)
        {
            *(dataPtr + dataCtr) = *(ptr + i);
            // printf("\r\n i : %d | data : %x ", i, *(dataPtr + dataCtr));
        }
    }

    shmdt(ptr);
}

int setHTTP_IEC104MappingData(mapDetailsStruct *mappingDetail, unsigned char *readbuf, int rowidModbusCount, int isDataOld)
{
    datatypeUnion modbusData1, modbusData0, bitMaskingModbusData, ntData;
    unsigned int points = 0, modbusRowStartAddr, modbusMapStartAddr = 0, bitMapStartNo = 0, currentModbusAddress = 0, iec104CurrentObjectAddress = 0, dtype = mappingDetail->modbus_data_format, iec104ObjectAddressCtr = 0, temp = 0;
    bool isDoublePoint = false;
    modbusRowStartAddr = mappingDetail->modbus_starting_address;

    // int t1 = *(mappingDetail->modbus_mapping_addr_ptr + 2);

    printf("\na.1\n");
    points = mappingDetail->points;
    modbusMapStartAddr = (intptr_t)mappingDetail->modbus_mapping_addr_ptr;
    /* If address type is Structured */
    if (mappingDetail->address_type == 1)
    {
        /* Getting current modbus & iec104 mapped start address insequence */
        iec104CurrentObjectAddress = (intptr_t)mappingDetail->object_address;
    }
    printf("\na.2\n");
    /* If bit masking is enabled */
    if (mappingDetail->bit_masking == 1)
    {

        /* Getting current bit masked address value and updating to shared memory */
        bitMaskingModbusData = getModbusData(readbuf, mappingDetail->modbus_data_format, modbusRowStartAddr, modbusMapStartAddr, mappingDetail->bit_masking);

        int updateShareMemPosition = dtype > 3 ? (modbusMapStartAddr - modbusRowStartAddr) / 2 : (modbusMapStartAddr - modbusRowStartAddr);

        printf("\na.2.1\n", bitMaskingModbusData.short_data_unsigned);

        // updateValueToShareMemory(MODBUS_SHMEM_START_ADDR + mappingDetail->rowid, &bitMaskingModbusData, updateShareMemPosition, dtype, rowidModbusCount);
        printf("\na.2.2\n");
        /* Setting modbus data of current mapped bit masked modbus address byte to readbuf */
        readbuf = bitMaskingModbusData.c;
        modbusRowStartAddr = 0;
        bitMapStartNo = (intptr_t)mappingDetail->bit_no;
        printf("\na.2.3 | %x %x\n", readbuf[0], readbuf[1]);
        dtype = TYPE_BINARY;
    }

    /* Checking if ASDU type is Double point . Returns true if ASDU type is between 4 and 6*/
    isDoublePoint = (mappingDetail->asdu >= 4) && (mappingDetail->asdu <= 6) && mappingDetail->double_pt_as_single_pt != 1;

    /* For Double point, modbus points is 2x*/
    if (isDoublePoint)
    {

        points = mappingDetail->points * 2;
    }

    printf("\na.3\n");
    // printf("\n In setMappingdata, modbus start address : %d, iec104 start address : %d, datatype : %d\n", mappingDetail->modbus_mapping_addr_ptr, mappingDetail->object_address, mappingDetail->modbus_data_format);

    for (int i = 0; i < points; i++)
    {
        printf("\n In setMappingData, i : %d , points : %d", i, points);
        if (mappingDetail->address_type == 1)
        {
            /* If Structured Type */

            if (mappingDetail->bit_masking == 1)
            {
                /* If bitmasking enabled so getting current bit no  by adding offset value as it is in seq */
                currentModbusAddress = bitMapStartNo + i;
            }
            else
            {
                /* modbus address in sequence so adding start address with offset value to get current modbus address */
                currentModbusAddress = mappingDetail->modbus_data_format > 3 ? modbusMapStartAddr + (i * 2) : modbusMapStartAddr + i;
            }
            /* Getting IEC104 Object Address */

            /* Setting index number for value of object address to be added in shared memory block at key same as iec104 starting object address. E.g. Object address = 3001 and total points = 12 then for 3003 location in shared memory will be address of 3001 + 2 (value of i)  */
            /* Also if ASDU type is double point then total mapping structures  would be half of current points that is used for this loop(for double point it is already multiplied by 2 before for loop) so indexing will be half of current index.*/
            iec104ObjectAddressCtr = isDoublePoint ? (i / 2) : i;
        }
        else
        {
            /* If Unstructured Type */

            if (mappingDetail->bit_masking == 1)
            {
                /* Bitmasking is enabled and bit no is not in sequence so getting bit no from array by adding array address with offset value. */
                currentModbusAddress = *(mappingDetail->bit_no + i);
            }
            else
            {
                /* Here modbus address is not in sequence so getting address from array by adding array's address with offset value */

                currentModbusAddress = *(mappingDetail->modbus_mapping_addr_ptr + i);
                printf("\n %d modbus addr : %d", i, mappingDetail->modbus_mapping_addr_ptr[i]);
            }

            /* Getting iec104 object address from array by getting value of address added with index value*/
            /* Also if ASDU type is double point then total mapping structures  would be half of current points that is used for this loop(for double point it is already multiplied by 2 before for loop) so indexing will be half of current index.*/
            iec104CurrentObjectAddress = isDoublePoint ? *(mappingDetail->object_address + (i / 2)) : *(mappingDetail->object_address + i);

            /* As object address are not in sequence for Unstructured type, each object address has its own unique key location in shared memory address by its address */
            iec104ObjectAddressCtr = 0;
        }

        /* Getting Modbus Data */
        modbusData1 = getModbusData(readbuf, dtype, modbusRowStartAddr, currentModbusAddress, mappingDetail->bit_masking);

        printf("\n %d : value : %d , address type : %d , modbus address : %d, iec104 address : %d \n", i, modbusData1.uc, mappingDetail->address_type, currentModbusAddress, iec104CurrentObjectAddress);

        /* Updating modbus value to shared memory if bitmasking not available as in this loop modbus data contains bit value of single modbus address that is updated already before for loop */
        if (mappingDetail->bit_masking != 1)
        {
            /* For modbus data format of 32-bit type difference between two addresses are in multiples of 2 as data if formed of 2 modbus register address.*/
            int modbusPosition = mappingDetail->modbus_data_format > 3 ? (currentModbusAddress - modbusRowStartAddr) / 2 : currentModbusAddress - modbusRowStartAddr;

            // updateValueToShareMemory(MODBUS_SHMEM_START_ADDR + mappingDetail->rowid, &modbusData1, modbusPosition, dtype, rowidModbusCount);
        }

        if (isDoublePoint && (i % 2 == 0))
        {
            /* If double point and reading first point then skip and get 2nd point value then set IEC104 value */
            modbusData0 = modbusData1;
            continue;
        }

        /* Setting iec104 value */
        spanConversation(mappingDetail, iec104CurrentObjectAddress, iec104ObjectAddressCtr, &modbusData1, &modbusData0);
        printf("\n-----\n");

        /* Clearing modbus data old values */
        memset(modbusData1.c, 0, sizeof(modbusData1.c));
        memset(modbusData0.c, 0, sizeof(modbusData0.c));
    }

    /* Updating nt flag to 0 (old data flag is 0) i.e. indicating data are live or to 1 if it is old (olda data flag is 1) for current mapping string to shared memory */
    ntData.uc = isDataOld == 1 ? 1 : 0;
    updateValueToShareMemory(NT_SHMEM_START_ADDR + mappingDetail->mapid, &ntData, 0, TYPE_BINARY, 1);
}

long getModbusDataTimestampFromSharedMem(int rowid)
{
    key_t key = MODBUS_TIMESTAMP_SHMEM_START_ADDR + rowid; // The key used for shared memory
    int shmid;
    long *shm; // Pointer to the shared memory
    long timestamp;

    // Get the shared memory segment (using the same key and 0666 permissions)
    shmid = shmget(key, sizeof(long), 0666); // Same size as when written (8 bytes for long)
    if (shmid < 0)
    {
        perror("shmget");
        exit(1);
    }

    // Attach the shared memory to the process
    shm = (long *)shmat(shmid, NULL, 0);
    if (shm == (long *)(-1))
    {
        perror("shmat");
        exit(1);
    }

    // Read the timestamp (stored as a 64-bit integer)
    timestamp = *shm; // Dereference to get the timestamp value

    printf("Timestamp read from shared memory (rowid : %d): %ld\n", rowid, timestamp);

    // Detach from the shared memory
    if (shmdt(shm) == -1)
    {
        perror("shmdt");
        exit(1);
    }

    return timestamp;
}

long get_current_timestamp_in_seconds()
{
    // Buffer to store the output from the date command
    char buffer[128];

    // Open a pipe to the date command
    FILE *fp = popen("date +%s", "r");
    if (fp == NULL)
    {
        perror("popen");
        return -1; // Return an error value
    }

    // Read the output of the command (the timestamp)
    if (fgets(buffer, sizeof(buffer), fp) == NULL)
    {
        perror("fgets");
        fclose(fp);
        return -1; // Return an error value
    }

    // Close the pipe
    fclose(fp);

    // Convert the string to a long integer (timestamp in seconds)
    long timestamp = strtol(buffer, NULL, 10);

    // Return the timestamp
    return timestamp;
}

void createModbusBytes(int coil_values[], int num_coils, unsigned char *modbusBytes, int *num_bytes)
{
    int byte_index = 0;           // Index to store each byte in the modbusBytes array
    unsigned char modbusByte = 0; // Initialize the byte to 0

    for (int i = 0; i < num_coils; i++)
    {
        if (coil_values[i] == 1)
        {
            modbusByte |= (1 << (i % 8)); // Set the corresponding bit for each coil (coil 0 -> bit 0, coil 1 -> bit 1, etc.)
        }

        // When we have processed 8 coils, store the byte and reset for the next byte
        if ((i + 1) % 8 == 0 || i == num_coils - 1)
        {
            modbusBytes[byte_index++] = modbusByte; // Store the generated byte
            modbusByte = 0;                         // Reset the byte for the next group of coils
        }
    }

    // Update the number of bytes generated
    *num_bytes = byte_index;
}

int checkSharedMemExists(int key, int len)
{
    // Get the shared memory segment ID
    int shm_id = shmget(key, len, 0666); // 1024 is the size, 0666 is permissions

    // Check if the shared memory segment exists or not
    if (shm_id == -1)
    {
        if (errno == EEXIST)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        return 1;
        printf("Shared memory created or exists.\n");
    }
}

int createModbusDataTimestampSharedMem(int rowid)
{
    int key, shmid;

    key = MODBUS_TIMESTAMP_SHMEM_START_ADDR + rowid;
    shmid = shmget(key, 8, 0777 | IPC_CREAT);
    // key = ftok(keyName, 34);
    if (shmid < 0)
    {
        perror("\nError creating shared memory of modbus timestamp .\n ");
        return -1;
    }
    return shmid;
}