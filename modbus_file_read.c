/**
 * @file multi_thread_client.c
 * @author digireach (you@domain.com)
 * @brief
 * @version 1.1
 * @date 2022-07-29
 *
 * @copyright Copyright (c) 2022
 *
 * Compile this program with '-lpthread' flag for threading and user defined header 'modbusCommon.c' . Command : 'arm-linux-gnueabihf-gcc modbus_tcp_thread.c modbusCommon.c -o modbus_tcp_thread -lpthread'
 * To remove shared memory using cli created use command 'ipcrm -M <keyInDecimal>'
 *
 */

#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <fcntl.h>  // for open
#include <unistd.h> // for close
#include <pthread.h>
#include <time.h>
#include <errno.h>
#include <stdbool.h>

#define MODBUS_CONNECTION_TYPE 2 /* 1 = Modbus Serial, 2 = Modbus TCP .This must be defined before modbusCommon.h.*/

#include "modbusCommon.h"

#pragma region function declarations

#define CSV_VALID_MINUTES 32 /* Time difference to be considered as latest from current time and csv time.*/

void printResponseByte(unsigned char *buf, int len);
void *modbusTCP(void *arg);
int getModbusStrCount();
int getStrCountByIP(char *ip);
int getIEC104CountByIP(char *ip);
int setMappingDataCSV(mapDetailsStruct *mappingDetail, unsigned char *readbuf, int rowidModbusCount);
int setUnmappedCSVData(int rowid, int dtype, int modbusStartAddress, int totalModbusPoints, int *unmappedModbusListPtr, int unmappedModbusListCtr, int unmappedCount);
bool isCSVLatest();
void setCSVData();

#pragma endregion

int main()
{
    FILE *fp;
    int modStrCount = getModbusStrCount(), i = 0;
    pthread_t thread_id_list[modStrCount];
    int rowidArr[modStrCount], mapidArr[modStrCount];
    char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT DISTINCT m_tcp.ip FROM modbus_str as m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.connection_type = 2 ORDER BY m_str.rowid\';";

    char res[20] = {0}, ipList[modStrCount][15];

    /* Setting global value defined in modbusCommon.h.1 = Modbus Serial, 2 = Modbus TCP. */
    ModbusConnectionType = 2;
    setGlobalModbusRespDataStart();

    /* Setting signal alarm handler in case of segmentation fault or killed to reset all */
    setSignalAlarmHandler();

    fp = popen(command, "r");

    i = 0;
    printf("\nTotalModbus TCP Str = %d\n", modStrCount);

    while (fgets(res, sizeof(res), fp) != NULL)
    {
        printf("\n Modbus Str %d = %s", i, res);
        sscanf(res, "%s", ipList[i]); // only ip
        // sscanf(res, "%d|%d", &rowidArr[i], &mapidArr[i]); //rowid|mapid
        i++;
    }

    i = 0;
    printf("Starting creating thread.\n");
    while (i < modStrCount)
    {
        /*
            -> Passing an int:
                 int i = 42;
                pthread_create(..., my_func, (void *)&i);
            ->Passing a C-string:
                char *str = "UIUC";
                pthread_create(..., my_func, (void *)str);
            ->Passing an array:
                 int arr[100];
                pthread_create(..., my_func, (void *)arr);
        */
        printf("Creating modbus tcp thread for ip %s  %p \n", ipList[i], ipList[i]);
        if (pthread_create(&thread_id_list[i], NULL, modbusTCP, &ipList[i]) != 0)
        {
            printf("Failed to create thread for ip %s\n", ipList[i]);
        }
        printf("Modbus TCP thread created for ip %s \n", ipList[i]);
        i++;
        // usleep(10000);
    }

    // sleep(20);
    i = 0;

    printf("Now waiting for every thread to stop.\n");
    while (i < modStrCount)
    {
        void *retval;
        pthread_join(thread_id_list[i++], &retval);
        if (retval == PTHREAD_CANCELED)
            printf("The thread was canceled - ");
        else
            printf("Returned value %d - ", (int)retval);
        printf("%d:\n", i);
    }
    printf("\nExiting from main function. ");
    return 0;
}

void *modbusTCP(void *arg)
{
    printf("\n*Inside modbus TCP*\n ");
    char data[100], ip[15] = {0};
    float slope, b_yintercept;
    int sid = 0, ftype = 0, sadd = 0, prevModbusAddress = -2, hadd = 0, ladd = 0, pointsLowerByte = 0, pointsHigherByte = 0, dtype = 0, rowid = -1, map = 0, ab = 0, count = 0, port = 0, objAdd = 0, asdu = 0, point = 0, modStrCount = 0, i = 0, mReadFunStatus, prevRowId = -1, tcpWriteResp = 0, tcpReadRes;
    int sockfd, tempRowid, modbusDataPoints = 0, connectState, modbusStrCount = 0, modbusStrCtr = 0, iec104StrCount = 0, iec104StrCtr = 0, totalModbusAddress = 0, totalMappedModbusAddress = 0, unmappedModbusAddressCtr = 0, rowidTotalMappedModbusAddr = 0;
    char command[300] = {0}, mapSqlCommand[300] = {0}, tempIP[15] = {0}, tempIP2[15] = {0};
    FILE *fp, *fmapSql;

    /* TCP Declaration */
    int so_error;
    socklen_t socketLen;
    struct sockaddr_in serv_addr;
    socklen_t addr_size;
    struct timeval tv;
    fd_set fdset;
    unsigned char writebuf[12] = {0};
    unsigned char readbuf[255] = {0};
    unsigned char temp[50] = {0};

    strcpy(ip, (char *)arg);
    strcpy(tempIP, ip);
    strcpy(tempIP2, ip);

    // printf("\n0\n");
    /* Getting total modbus rows for current ip*/
    modbusStrCount = getStrCountByIP(tempIP);

    // printf("\n1\n");
    /* Getting total mapped rows for current ip*/
    iec104StrCount = getIEC104CountByIP(tempIP2);

    // printf("\n2\n");

    /*Shared Memory IPC declaration*/
    void *mdbusDataPtr, *iec104DataPtr, *ntFlagPtr;
    int modbusSHMIdList[modbusStrCount], modbusRowIdStatusSHMIdList[modbusStrCount], rowidWiseMappedModbusCountList[modbusStrCount], iec104SHMIdList[iec104StrCount], ntSHMIdList[iec104StrCount];
    char modbusTCPStrArr[modbusStrCount][SQLITE_RESULT_SIZE], iec104StrArr[iec104StrCount][SQLITE_RESULT_SIZE], iec104Str[SQLITE_RESULT_SIZE];
    mapDetailsStruct *mappingDetails = (mapDetailsStruct *)malloc(iec104StrCount * sizeof(mapDetailsStruct));
    // mapDetailsStruct mappingDetails[iec104StrCount];

    // printf("\n1. %s", (char *)arg);
    /*
        -> Retrieving an int:
           void *myfunc(void *vptr_value) {
                int value = *((int *)vptr_value);
        -> Retrieving a C-string:
            void *myfunc(void *vptr_value) {
                char *str = (char *)vptr_value;
        -> Retrieving an array:
             void *myfunc(void *vptr_value) {
                int *arr = (int *)vptr_value;
    */
    // rowid = *((int *)arg);

    printf("\n For ip %s total str count is %d\n", tempIP, modbusStrCount);
    tempRowid = rowid;
    // printf("\n 1. IP is %s\n", ip);

    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.points,m_str.data_format,m_str.map,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str INNER JOIN modbusconfig_tcp as m_tcp ON m_str.rowid = m_tcp.rowid LEFT OUTER JOIN map ON map.device = m_str.rowid where m_str.connection_type = 2 AND m_tcp.ip = '%s' GROUP BY m_str.rowid ORDER BY m_str.rowid; \";", tempIP);
    // sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.data_format,m_str.map,m_tcp.ip,m_tcp.port,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str INNER JOIN modbusconfig_tcp as m_tcp ON m_str.rowid = m_tcp.rowid INNER JOIN map ON map.device = m_str.rowid where m_str.connection_type = 2 AND m_tcp.ip = '%s' ORDER BY m_str.rowid; \";", tempIP);
    printf("\n\nCommand %s\n", command);
    // printf("In thread for ip %s\n", ip);
    // printf("\n3\n");

    fp = popen(command, "r");
    modbusStrCtr = 0;
    iec104StrCtr = 0;

    while (fgets(modbusTCPStrArr[modbusStrCtr], sizeof(modbusTCPStrArr[modbusStrCtr]), fp) != NULL)
    {

        printf("\n %d : %s\n", modbusStrCtr, modbusTCPStrArr[modbusStrCtr]);

        // printf("\tcp str=%s", tcpStr[i]);
        sscanf(modbusTCPStrArr[modbusStrCtr], "%d|%x|%x|%d|%x|%x|%d|%d|%d|%d|%d|%d|%d|%f|%f", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte, &modbusDataPoints, &dtype, &map, &objAdd, &asdu, &point, &b_yintercept, &slope);

        /* Calculating total modbus address available */
        totalModbusAddress += modbusDataPoints;

        // printf("\n Total modbus points : %d , points lower byte : %d", totalModbusAddress, pointsLowerByte);

        /*initializing shared memory pointers.  For modbus data format of 32 bit points is twice so dividing by 2 */
        createModbusShareMemAddress(rowid, modbusDataPoints, dtype);

        /* Creating shared memory block for setting modbus string response status for current rowid */
        modbusRowIdStatusSHMIdList[modbusStrCtr] = createModbusStringStatusShareMemAddress(rowid);

        /* Get mapped rows for current rowid */
        sprintf(mapSqlCommand, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT map.mapid,map.object_address,map.bit_masking,map.double_as_single,map.slave_type,map.address_type,map.points,mod_iec.modbus_addr,IFNULL(mod_iec.bit_no,-1) as bit_no,map.b_yintercept,map.slope  FROM map INNER JOIN modbus_iec104_map as mod_iec ON mod_iec.mapid = map.mapid WHERE map.device = '%d' GROUP BY mod_iec.mapid HAVING mod_iec.modbus_addr=0 OR MIN(mod_iec.modbus_addr);\";", rowid);

        /* Resetting b_yintercept and slope */
        b_yintercept = 0;
        slope = 0;

        prevModbusAddress = -2;

        printf("\n map sql : %s", mapSqlCommand);

        fmapSql = popen(mapSqlCommand, "r");
        while (fgets(iec104Str, sizeof(iec104Str), fmapSql) != NULL)
        {
            printf("\n Map SQL Result %d : %s\n", iec104StrCtr, iec104Str);

            // printf("\n5.1\n");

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

            // printf("\n5.2\n");

            // printf("\n Map Str : %d|%d|%d|%d|%d|%d|%d|%d|%f|%f", mappingDetails[iec104StrCtr].mapid, mappingDetails[iec104StrCtr].object_address, mappingDetails[iec104StrCtr].bit_masking, mappingDetails[iec104StrCtr].asdu, mappingDetails[iec104StrCtr].address_type, mappingDetails[iec104StrCtr].points, mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr, mappingDetails[iec104StrCtr].bit_no, mappingDetails[iec104StrCtr].b_yintercept, mappingDetails[iec104StrCtr].slope);

            // printf("\n prevModbusAddress : %d, current Modbus address  : %d", prevModbusAddress, mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr);

            // printf("\n Inside else()>>>>");

            /* If bitmasking disable then adding current rowid to total modbus points and current row id available points. Calculating total modbus mapped for all rowids and for individual row id */
            totalMappedModbusAddress += mappingDetails[iec104StrCtr].points;
            ;
            rowidTotalMappedModbusAddr += mappingDetails[iec104StrCtr].points;
            ;
            // printf("\n5.3\n");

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

            // printf("\n =>>> %d\t%d\n", mappingDetails[iec104StrCtr].mapid, iec104StrCtr);

            /* Creating shared memory block for NT flag with mapid as its identifier. */
            ntSHMIdList[iec104StrCtr] = createNTFlagShareMemAddress(mappingDetails[iec104StrCtr].mapid);

            // printf("\n5.4\n");

            /* Clearing iec104 mapping string buffer */
            memset(iec104Str, 0, sizeof(iec104Str));

            iec104StrCtr++;

        } /* end of while, reading all mapped rows for given row id */

        pclose(fmapSql);

        // printf("\n At end, modstrcounter : %d", modbusStrCtr);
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

    // printf("\n6\n");

    // printf("\n ^Outside while Mapping row id : %d, data format : %d", mappingDetails[0].rowid, mappingDetails[0].modbus_data_format);

    printf("\n Total modbus address : %d, total mapped address: %d", totalModbusAddress, totalMappedModbusAddress);

    /* Creating array with size equal to sum of all modbus unmapped  for all rowids */
    int unmappedModbusAddressList[totalModbusAddress - totalMappedModbusAddress];
    // printf("\n6.1");
    printf("\n Unmapped modbus points before connecting %d\n", totalModbusAddress - totalMappedModbusAddress);
    /* Setting all unmapped modbus address for all rowids into array */
    if ((totalModbusAddress - totalMappedModbusAddress) != 0)
    {
        setUnmappedModbusAddress(modbusTCPStrArr[0], modbusStrCount, unmappedModbusAddressList, mappingDetails, totalModbusAddress - totalMappedModbusAddress);
    }

    // printf("\n7\n");

    while (1)
    {

        // setting all flag to 1;
        resetNTFlagList(ntSHMIdList, iec104StrCount);

        // setting all modbus string flag to 0
        resetAllModbusStatus(modbusRowIdStatusSHMIdList, modbusStrCount);

        while (1)
        {

            modbusStrCtr = 0;
            iec104StrCtr = 0;
            tcpReadRes = 0;
            /* Resetting unmapped list modbus counter to be updated again */
            unmappedModbusAddressCtr = 0;

            sleep(2);

            /* Send/Received modbus over tcp for each row id */
            while (modbusStrCtr < modbusStrCount)
            {
                printf("\n modbusTCPStrArr[%d] = %s", modbusStrCtr, modbusTCPStrArr[modbusStrCtr]);
                sscanf(modbusTCPStrArr[modbusStrCtr], "%d|%x|%x|%d|%x|%x|%d|%d|%d|%d|%20[^|]|%d|%d|%d|%d|%f|%f", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte, &modbusDataPoints, &dtype, &map, tempIP, &port, &objAdd, &asdu, &point, &b_yintercept, &slope);
                /* Start Address starts from given - 1 */
                sadd--;

                if (!isCSVLatest())
                {
                    printf("Breaking from main csv read loop. File is old.\n");
                    tcpReadRes = -1;
                    break;
                }

                tcpReadRes = 1;
                // errno = 0;
                // perror("Error printed by response : ");
                // printf("%s\n", strerror(errno));

                if (iec104StrCount != 0)
                {

                    /* looping through all mapped strings for current row id data to set Modbus & IEC104 Data to shared memory */
                    while (mappingDetails[iec104StrCtr].rowid == rowid)
                    {
                        printf("\n Inside while, rowid : %d, mapid : %d", mappingDetails[iec104StrCtr].rowid, mappingDetails[iec104StrCtr].mapid);

                        setMappingDataCSV(&mappingDetails[iec104StrCtr], readbuf, modbusDataPoints);

                        iec104StrCtr++;
                    }
                }

                // printf("\n9\n");
                // printf("\n rowid : %d ,Data format : %d, start address : %d, points : %d, unmapped modbus counter : %d, total unmapped points : %d \t", rowid, dtype, sadd - 1, pointsLowerByte, unmappedModbusAddressCtr, pointsLowerByte - rowidWiseMappedModbusCountList[modbusStrCtr]);

                /* Setting modbusData for all unmapped modbus address for current rowid */
                printf("\n Unmapped modbus points for rowid %d : %d\n", rowid, modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]);
                if ((modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]) != 0)
                {
                    unmappedModbusAddressCtr = setUnmappedCSVData(rowid, dtype, sadd, modbusDataPoints, unmappedModbusAddressList, unmappedModbusAddressCtr, modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]);
                }

                printf("\n Setting modbus status of rowid : %d \n", rowid);

                /* Updating current modbus string rowid status to 1 indicating data received successfully to shared memory. */
                datatypeUnion modbusResponseStatus;

                modbusResponseStatus.uc = 1;
                updateValueToShareMemory(MODBUS_STATUS_START_ADDR + rowid, &modbusResponseStatus, 0, TYPE_BINARY, 1);

                i++;

                /* Incrementing modbus string array index */
                modbusStrCtr++;

                rowid = 0;
                sadd = 0;
                objAdd = 0;
                asdu = 0;
                point = 0;
                b_yintercept = 0;
                slope = 0;

                // usleep(50000); // delay between strings

            } /* end of while, reading modbus str */

            if (tcpReadRes <= 0)
            {
                // reconnect with tcp so breaking loop
                printf("CSV data is old. So breaking from outer send/receive while loop.\n");

                break;
            }

            // usleep(100000); // delay after sending all requests
            sleep(2); // delay after sending all requests

        } /* end of while , reading all modbus str data for given ip*/
    }

    usleep(100000);
    printf("\nExiting from thread (%s)\n", ip);
    pthread_exit(NULL);
}

void printResponseByte(unsigned char *buf, int len)
{

    for (int i = 0; i < len; i++)
    {
        printf(" %x", *(buf + i));
    }
    printf("\n");
}

/**
 * @brief Get count of all modbus string for modbus connection type TCP i.e. 2 (1: Modbus Serial, 2: Modbus TCP)
 *
 * @return int
 */
int getModbusStrCount()
{
    FILE *fsql;
    int count = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(DISTINCT m_tcp.ip) from modbus_str m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.connection_type = 2\';", "r");
    fscanf(fsql, "%d", &count);
    pclose(fsql);
    printf("Count : %d \n", count);
    return count;
}

/**
 * @brief Gets count of all modbus string for given ip
 *
 * @param ip Modbus TCP IP address
 * @return int
 */
int getStrCountByIP(char *ip)
{
    // printf("\n INSIDE getStrCountByIP %s", ip);
    FILE *fsql;
    int count = 0;
    char strCountCommand[220] = {0};
    sprintf(strCountCommand, "sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from modbus_str m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.connection_type = 2 AND m_tcp.ip = \"%s\"\';", ip);
    fsql = popen(strCountCommand, "r");
    fscanf(fsql, "%d", &count);
    // printf("\n Total Modbus Strings : %d", count);
    pclose(fsql);
    return count;
}

/**
 * @brief Gets number of mapped string available for given ip
 *
 * @param ip Modbus tcp IP address whose total iec104 string is to be found
 * @return int
 */
int getIEC104CountByIP(char *ip)
{
    // printf("\n INSIDE getIEC104CountByIP %s", ip);
    FILE *fsql;
    int count = 0;
    char strCountCommand[300] = {0};
    sprintf(strCountCommand, "sqlite3 /www/pages/iec104/db/iec104 \'SELECT COUNT(*) FROM modbus_str m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid INNER JOIN map ON m_str.rowid = map.device WHERE m_str.connection_type = 2 AND m_tcp.ip = \"%s\"\';", ip);
    // printf("\nCommand : %s", strCountCommand);
    fsql = popen(strCountCommand, "r");
    fscanf(fsql, "%d", &count);
    pclose(fsql);
    printf("\n Total Mapping Strings : %d", count);

    return count;
}

int setMappingDataCSV(mapDetailsStruct *mappingDetail, unsigned char *readbuf, int rowidModbusCount)
{
    datatypeUnion modbusData0, ntData;
    unsigned short int points = 0, modbusRowStartAddr, modbusMapStartAddr = 0, bitMapStartNo = 0, currentModbusAddress = 0, iec104CurrentObjectAddress = 0, dtype = mappingDetail->modbus_data_format, iec104ObjectAddressCtr = 0, temp = 0;
    bool isDoublePoint = false;
    modbusRowStartAddr = mappingDetail->modbus_starting_address;

    // int t1 = *(mappingDetail->modbus_mapping_addr_ptr + 2);

    printf("\na.1\n");
    points = mappingDetail->points;
    modbusMapStartAddr = (int)mappingDetail->modbus_mapping_addr_ptr;
    /* If address type is Structured */
    if (mappingDetail->address_type == 1)
    {
        /* Getting current modbus & iec104 mapped start address insequence */
        iec104CurrentObjectAddress = (int)mappingDetail->object_address;
    }
    printf("\na.2\n");

    // printf("\n In setMappingdata, modbus start address : %d, iec104 start address : %d, datatype : %d\n", mappingDetail->modbus_mapping_addr_ptr, mappingDetail->object_address, mappingDetail->modbus_data_format);

    for (int i = 0; i < points; i++)
    {
        printf("\n In setMappingData, i : %d , points : %d", i, points);

        if (mappingDetail->address_type == 1)
        {
            /* If Structured Type */

            currentModbusAddress = modbusMapStartAddr + i;

            iec104ObjectAddressCtr = i;
        }
        else
        {
            /* If Unstructured Type */

            currentModbusAddress = *(mappingDetail->modbus_mapping_addr_ptr + i);

            iec104CurrentObjectAddress = *(mappingDetail->object_address + i);

            /* As object address are not in sequence for Unstructured type, each object address has its own unique key location in shared memory address by its address */
            iec104ObjectAddressCtr = 0;
        }

        /* Getting CSV Data */
        setCSVData(&modbusData0, i);

        printf("\n %d : value : %d , address type : %d , modbus address : %d, iec104 address : %d \n", i, modbusData0.f, mappingDetail->address_type, currentModbusAddress, iec104CurrentObjectAddress);

        /* Updating modbus value to shared memory */

        updateValueToShareMemory(MODBUS_SHMEM_START_ADDR + mappingDetail->rowid, &modbusData0, i, dtype, rowidModbusCount);

        /* Setting iec104 value */
        spanConversation(mappingDetail, iec104CurrentObjectAddress, iec104ObjectAddressCtr, &modbusData0, NULL);
        printf("\n-----\n");

        /* Clearing modbus data old values */
        memset(modbusData0.c, 0, sizeof(modbusData0.c));
    }

    /* Updating nt flag for current mapping string to shared memory */
    ntData.uc = 0;
    updateValueToShareMemory(NT_SHMEM_START_ADDR + mappingDetail->mapid, &ntData, 0, TYPE_BINARY, 1);
}

int setUnmappedCSVData(int rowid, int dtype, int modbusStartAddress, int totalModbusPoints, int *unmappedModbusListPtr, int unmappedModbusListCtr, int unmappedCount)
{

    printf("\n Inside setUnmappedModbusAddressData, rowid = %d, data-format = %d, modbus start address: %d, total modbus points : %d, current unmapped counter : %d, unmapped modbus count : %d", rowid, dtype, modbusStartAddress, totalModbusPoints, unmappedModbusListCtr, unmappedCount);
    int i = 0, currentModbusAddress, j = 0;
    datatypeUnion modbusData;

    for (i = unmappedModbusListCtr, j = 0; i < (unmappedModbusListCtr + unmappedCount); i++, j++)
    {

        printf("\n i = %d, unmapped modbus address %d ,", i, *(unmappedModbusListPtr + i));

        currentModbusAddress = *(unmappedModbusListPtr + i);

        /* Getting modbus data from received data . Passing bit masking 0 as it is used in case of iec104.*/
        setCSVData(&modbusData, i);

        int sharedMemPoints = totalModbusPoints;
        // printf("\n Position : %d : sharedMemPoints : %d\n", position, sharedMemPoints);
        updateValueToShareMemory(MODBUS_SHMEM_START_ADDR + rowid, &modbusData, i, dtype, sharedMemPoints);
    }
    // printf("\n Unmapped modbus last index : %d", unmappedModbusListCtr);
    return i;
}

bool isCSVLatest()
{
    FILE *fcmd;
    int minutes = 0;
    char *cmd = "echo $((($(date \"+%s\") - $(date -d \"$(sed '2!d' TorrentCharnaka.csv | cut -d ',' -f2 | awk -F '[- ]' '{print $3\"-\"$2\"-\"$1\" \"$4}')\" \"+%s\"))/60))";

    fcmd = popen("echo $((($(date \"+%s\") - $(date -d \"$(sed '2!d' TorrentCharnaka.csv | cut -d ',' -f2 | awk -F '[- ]' '{print $3\"-\"$2\"-\"$1\" \"$4}')\" \"+%s\"))/60))", "r");
    fscanf(fcmd, "%d", &minutes);
    pclose(fcmd);

    printf("\nTotal difference from current time and csv time : %d", minutes);

    if (minutes <= CSV_VALID_MINUTES)
    {
        return true;
    }

    return false;
}

void setCSVData(datatypeUnion *csvData, int dataIndex)
{
    FILE *fcmd;
    int minutes = 0;

    char strCountCommand[300] = {0};
    int colId = dataIndex + 2; /* Leaving 2 where 1 for name and 1 for datetime*/

    sprintf(strCountCommand, "tail /home/root/TorrentCharnaka.csv -n 1 | cut -d ',' -f%d", colId);

    // printf("\n In setCSVData, cmd = %s", strCountCommand);
    fcmd = popen(strCountCommand, "r");
    fscanf(fcmd, "%f", &csvData->f);
    pclose(fcmd);

    printf("\nFor col %d data is : %f", colId, csvData->f);
}