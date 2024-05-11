/**
 * @file
 * @author digireach (you@domain.com)
 * @brief
 * @version 1.1
 * @date 2022-07-29
 *
 * @copyright Copyright (c) 2022
 *
 * Compile this program with user defined header 'modbusCommon.c' . Command : 'arm-linux-gnueabihf-gcc modbus_tcp_meter_status.c modbusCommon.c -o modbus_tcp_meter_status'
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
// #include <pthread.h>
#include <time.h>
#include <errno.h>
#include <stdbool.h>
#include <signal.h>

#define MODBUS_CONNECTION_TYPE 2 /* 1 = Modbus Serial, 2 = Modbus TCP .This must be defined before modbusCommon.h.*/

#include "modbusCommon.h"

#pragma region function declarations

void printResponseByte(unsigned char *buf, int len);
int getModbusStrCount();
int getStrCountByIP(char *ip);
int getIEC104Count();
int isModbusTCPRunning();
void interrupt_handler(int signum);
#pragma endregion

int main()
{
    int sid = 0, ftype = 0, sadd = 0, prevModbusAddress = -2, hadd = 0, ladd = 0, pointsLowerByte = 0, pointsHigherByte = 0, dtype = 0, rowid = -1, map = 0, ab = 0, count = 0, port = 0, objAdd = 0, asdu = 0, point = 0, modStrCount = 0, i = 0, j = 0, mReadFunStatus, tcpWriteResp = 0, tcpReadRes, meterRowId = 0, tempPort = 0;

    int sockfd, tempRowid, modbusDataPoints = 0, connectState, modbusStrCount = 0, modbusStrCtr = 0, iec104StrCount = 0, iec104StrCtr = 0, totalModbusAddress = 0;
    datatypeUnion modbusStatusData, ntVal;

    char command[500] = {0}, mapSqlCommand[300] = {0}, ip[15] = {0}, tempIP[15] = {0}, res[20] = {0};

    char modbusStr[SQLITE_RESULT_SIZE] = {0};

    modbusStrCount = getModbusStrCount();

    if (modbusStrCount <= 0)
    {
        printf("\n No matching modbus string found for connection type 'Modbus TCP Meter Status'!");
        return 0;
        // sscanf(res, "%d|%d", &rowidArr[i], &mapidArr[i]); //rowid|mapid
    }

    /* Getting total mapped rows for current ip*/
    iec104StrCount = getIEC104Count();

    char modbusTCPStrArr[modbusStrCount][SQLITE_RESULT_SIZE], iec104Str[SQLITE_RESULT_SIZE];
    mapDetailsStruct *mappingDetails = (mapDetailsStruct *)malloc(iec104StrCount * sizeof(mapDetailsStruct));
    int modbusRowIdStatusSHMIdList[modbusStrCount], mapidList[iec104StrCount], ntSHMIdList[iec104StrCount];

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

    FILE *fp, *fmapSql;

    // Multiple signals
    signal(SIGINT, interrupt_handler);
    signal(SIGSEGV, interrupt_handler);
    signal(SIGTERM, interrupt_handler);

    // int modStrCount = getModbusStrCount(), i = 0;
    // pthread_t thread_id_list[modStrCount];
    // int rowidArr[modStrCount], mapidArr[modStrCount];

    // if (!isModbusTCPRunning())
    // {
    //     return 0;
    // }

    /* Setting global value defined in modbusCommon.h.1 = Modbus Serial, 2 = Modbus TCP, 3 = DI Card, 4 = Modbus TCP Meter Status*/
    ModbusConnectionType = 4;
    setGlobalModbusRespDataStart();

    /* Setting signal alarm handler in case of segmentation fault or killed to reset all */
    setSignalAlarmHandler();

    printf("\n Getting modbus tcp meter status strings ::");

    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT m_str1.rowid,m_str1.sid_hex,m_str1.fun,m_str1.sadd,m_str1.sadd_H,m_str1.sadd_L,m_str1.len,m_str1.points,m_str1.data_format,m_str1.lower_limit as meterRowId,m_str1.map,m_tcp.ip,m_tcp.port FROM modbus_str as m_str1 INNER JOIN modbusconfig_tcp as m_tcp ON m_str1.rowid = m_tcp.rowid INNER JOIN modbus_str as m_str2 ON  m_str1.lower_limit = m_str2.rowid WHERE m_str1.connection_type = 4; \";");

    fp = popen(command, "r");
    modbusStrCtr = 0;
    iec104StrCtr = 0;
    while (fgets(modbusTCPStrArr[modbusStrCtr], sizeof(modbusTCPStrArr[modbusStrCtr]), fp) != NULL)
    {

        printf("\n %d : %s\n", modbusStrCtr, modbusTCPStrArr[modbusStrCtr]);
        sscanf(modbusTCPStrArr[modbusStrCtr], "%d|%x|%x|%d|%x|%x|%d|%d|%d|%d|%d|%20[^|]|%d", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte, &modbusDataPoints, &dtype, &meterRowId, &map, ip, &port);

        if (modbusStrCtr == 0)
        {
            strcpy(tempIP, ip);
            tempPort = port;
            printf("\n IP:Port = %s:%d", ip, port);
        }

        /*initializing shared memory pointers.  For modbus data format of 32 bit points is twice so dividing by 2 */
        createModbusShareMemAddress(rowid, modbusDataPoints, dtype);

        /* Creating shared memory block for setting modbus string response status for current rowid */
        modbusRowIdStatusSHMIdList[modbusStrCtr] = createModbusStringStatusShareMemAddress(rowid);

        /* Getting mapped iec104 rows for meter rowid set in lower limit for connection type 4 in `modbus_str` table   */
        sprintf(mapSqlCommand, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT map.mapid FROM map INNER JOIN modbus_iec104_map as mod_iec ON mod_iec.mapid = map.mapid WHERE map.device = '%d' GROUP BY mod_iec.mapid HAVING mod_iec.modbus_addr=0 OR MIN(mod_iec.modbus_addr);\"", meterRowId);

        fmapSql = popen(mapSqlCommand, "r");
        while (fgets(iec104Str, sizeof(iec104Str), fmapSql) != NULL)
        {
            printf("\n Map SQL Result %d : %s\n", iec104StrCtr, iec104Str);

            sscanf(iec104Str, "%d", &map);
            mappingDetails[iec104StrCtr].mapid = map;
            mappingDetails[iec104StrCtr].rowid = meterRowId;
            printf("\n After setting in structure,meter row id %d and mapid %d", meterRowId, map);

            /* Creating shared memory block for NT flag with mapid as its identifier. */
            ntSHMIdList[iec104StrCtr] = createNTFlagShareMemAddress(mappingDetails[iec104StrCtr].mapid);

            /* Clearing iec104 mapping string buffer */
            memset(iec104Str, 0, sizeof(iec104Str));

            iec104StrCtr++;
        }

        pclose(fmapSql);

        /* modbus string counter */
        modbusStrCtr++;
    }

    // i = 0;
    // printf("\nTotalModbus TCP Str = %d\n", modStrCount);

    pclose(fp);

    printf("\n IP:Port = %s:%d", tempIP, port);
    while (1)
    {

        // printf("ConnectState %d \n", connectState);

        // FD_ZERO(&fdset);
        // FD_SET(sockfd, &fdset);
        // tv.tv_sec = 2;
        // tv.tv_usec = 0;

        // setting all flag to 1;
        resetNTFlagList(ntSHMIdList, iec104StrCount);

        // setting all modbus string flag to 0
        resetAllModbusStatus(modbusRowIdStatusSHMIdList, modbusStrCount);

        /* Creating socket . After disconnection/connection failure the function will try again continously, for this it
        is required to create socket again.*/
        if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        {
            printf("\n Socket creation error \n");
            return -1;
            // pthread_exit(NULL);
        }

        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(port);

        // Convert IPv4 and IPv6 addresses from text to binary form
        if (inet_pton(AF_INET, ip, &serv_addr.sin_addr) <= 0)
        {
            printf("\nInvalid address / Address not supported \n");

            return -1;
        }

        fcntl(sockfd, F_SETFL, O_NONBLOCK);
        do
        {

            /**
             * @brief returns -1 if not connected.
             *
             */
            connectState = connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

            if (select(sockfd + 1, NULL, &fdset, NULL, &tv) == 1)
            {

                socketLen = sizeof so_error;

                getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &so_error, &socketLen);
                int temp11 = so_error;
                printf("%s:%d is open so trying again for %d times . Socket error %d \n", ip, port, j++, so_error);
                // if (so_error != 0)
                // {
                //     printf("%s:%d is open so trying again for %d times . Socket error %d \n", ip, port, j++, so_error);
                //     // close(sockfd);
                //     continue;
                // }
            }

            printf("%s:%d is disconnected. State %d \n", ip, port, connectState);
            sleep(1);

        } while (connectState == -1); // tries until connection is not established i.e. until connect() does not return 0

        printf("%s:%d is connected!. State %d \n", ip, port, connectState);

        // getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &so_error, &socketLen);

        // printf("Temp %d\n", so_error);
        // perror("Error while connecting  : ");
        // printf("%s %d\n", strerror(errno), so_error);
        while (1)
        {

            char tempIP[15] = {0};
            uint8_t expectedModbusBytes = 0;
            modbusStrCtr = 0;
            iec104StrCtr = 0;

            i = 0;
            uint16_t rowid = 0;
            /* Send/Received modbus over tcp for each row id */
            while (modbusStrCtr < modbusStrCount)
            {
                // m_str1.rowid, m_str1.sid_hex, m_str1.fun, m_str1.sadd, m_str1.sadd_H, m_str1.sadd_L, m_str1.len, m_str1.points, m_str1.data_format, m_str1.lower_limit, m_str1.map, m_tcp.ip, m_tcp.port

                printf("\n modbusTCPStrArr[%d] = %s", modbusStrCtr, modbusTCPStrArr[modbusStrCtr]);
                sscanf(modbusTCPStrArr[modbusStrCtr], "%d|%x|%x|%d|%x|%x|%d|%d|%d|%d|%d|%20[^|]|%d", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte, &modbusDataPoints, &dtype, &meterRowId, &map, tempIP, &port);

                printf("\n %d|%x|%x|%d|%x|%x|%d|%d|%d|%d|%d|%s|%d", rowid, sid, ftype, sadd, hadd, ladd, pointsLowerByte, modbusDataPoints, dtype, meterRowId, map, tempIP, port);
                /**
                 * @brief Calculating total response bytes the slave device should return for coil (01)/ input status (02)
                 *  where 9 = TCP Header (6 byte) + slave Id (1 byte) + func. code (1 byte) + total bytes( 1 byte)
                 **/
                expectedModbusBytes = pointsLowerByte % 8 == 0 ? 9 + (pointsLowerByte / 8) : 9 + ((pointsLowerByte / 8) + 1);
                // /* Start Address starts from given - 1 */

                // printf("%d|%x|%x|%x|%x|%d|%d|%d|%d|%d|%d|%f|%f|%d|%s\n", mappingDetails[iec104StrCtr].rowid, sid, ftype, hadd, ladd, pointsLowerByte, dtype, map, objAdd, asdu, point, b_yintercept, slope, port, ip);
                // perror("Error printed by perror");
                // printf("%s\n", strerror(errno));

                // for meter status default is coil
                ftype = 1;

                writebuf[0] = 0x01;
                writebuf[1] = 0x00;
                writebuf[2] = 0x00;
                writebuf[3] = 0x00;
                writebuf[4] = 0x00;
                writebuf[5] = 0x06;
                writebuf[6] = sid;
                writebuf[7] = ftype;
                writebuf[8] = hadd;
                writebuf[9] = ladd;
                writebuf[10] = pointsHigherByte;
                writebuf[11] = pointsLowerByte;

                // getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &so_error, &socketLen);
                // printf("Socket Error :: %d\n", so_error);

                tcpWriteResp = write(sockfd, writebuf, 12);

                // errno = 0;
                // perror("Error printed by request : ");
                // printf("%s\n", strerror(errno));

                // sleep(1);
                usleep(250000);
                tcpReadRes = read(sockfd, readbuf, 249);

                printf("\nWrite Respone %d : ", tcpWriteResp);
                printResponseByte(writebuf, tcpWriteResp);

                printf("\nRead Response %d , Expected Length %d : ", tcpReadRes, expectedModbusBytes);
                printResponseByte(readbuf, tcpReadRes);

                // comparing only slave id([6]) and function code[7] and no. of bytes where ModbusRespDataStart = 9 for tcp 6 (tcp frames) + 1 slave id + 1 function code + 1 [total bytes]
                // if ((readbuf[ModbusRespDataStart - 3] == writebuf[ModbusRespDataStart - 3]) && (readbuf[ModbusRespDataStart - 2] == writebuf[ModbusRespDataStart - 2]) && (expectedModbusBytes == tcpReadRes))
                // {
                // }
                // else
                // {
                //     printf("Incorrect data received !\n");
                //     modbusResponseStatus.uc = 0;
                // }

                if ((tcpReadRes == ModbusRespDataStart && readbuf[ModbusRespDataStart - 1] == 0xb) || tcpReadRes <= 0 || tcpWriteResp <= 0)
                {
                    // printf("Breaking from main send/receive while loop.\n");

                    // reconnect with tcp so breaking loop
                    break;
                }

                // errno = 0;
                // perror("Error printed by response : ");
                // printf("%s\n", strerror(errno));

                // printf("\n Received , Slave ID : %d, Function Code : %d, Total Register : %d", readbuf[6], readbuf[7], readbuf[8]);

                // comparing only slave id([6]) and function code[7], BUT NOT NO. OF DATABYTES
                if (readbuf[6] == writebuf[6] && readbuf[7] == writebuf[7])
                {
                    printf("\nasdasdasdasd %d\n", iec104StrCount);
                    // printf("\n8 iec104 ctr : %d , total iec104 strings : %d , modbus rowid = %d , iec104 row id : %d\n", iec104StrCtr, iec104StrCount, rowid, mappingDetails[iec104StrCtr].rowid);

                    if (iec104StrCount != 0)
                    {
                        i = 0;

                        // printf("Inside if iec104StrCount %d\n ", iec104StrCount);

                        /* Fetching modbus data from buffer */
                        modbusStatusData = getModbusData(readbuf, TYPE_BINARY, sadd, sadd, 0);

                        // modbusStatusData.uc = modbusStatusData.uc;

                        printf("\na.2.3 | %x %x\n", modbusStatusData.c[0], modbusStatusData.c[1]);

                        updateValueToShareMemory(MODBUS_SHMEM_START_ADDR + rowid, &modbusStatusData, 0, dtype, modbusDataPoints);

                        /* looping through all mapped strings for current row id data to set NT Data to shared memory */
                        while (i < iec104StrCount)
                        {
                            printf("\n Updating str %d, Mapping id : %d, Mapping rowid : %d | Meter row id : %d", i, mappingDetails[iec104StrCtr].mapid, mappingDetails[iec104StrCtr].rowid, meterRowId);

                            if (mappingDetails[iec104StrCtr].rowid != meterRowId)
                            {
                                printf("\n Inside if---while, breaking before setting no matching rowid found (%d !=  %d)!", mappingDetails[iec104StrCtr].rowid, meterRowId);
                                break;
                            }

                            // /* Fetching bit from modbus data */
                            // ntVal = getModbusData(modbusStatusData.c, TYPE_BINARY, 0, i, 1);

                            // if (ntVal.uc == 0)
                            // {
                            //     ntVal.uc = 1;
                            // }
                            // else
                            // {
                            //     ntVal.uc = 0;
                            // }

                            /* Updating ntflag for given mapid with the bit fetched from modbus data*/
                            updateValueToShareMemory(NT_SHMEM_START_ADDR + mappingDetails[iec104StrCtr].mapid, &modbusStatusData, 0, TYPE_BINARY, 1);

                            // setMappingData(&mappingDetails[iec104StrCtr], readbuf, modbusDataPoints);

                            i++;
                            iec104StrCtr++;
                        }
                    }
                }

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
                meterRowId = 0;

                memset(readbuf, 0, sizeof(readbuf));
                memset(writebuf, 0, sizeof(writebuf));

                usleep(500); // delay after sending all requests

            } /* end of while, reading modbus str */
        }
    }

    // } while (so_error == -1);
    close(sockfd);

    printf("\nExiting from main function. ");
    return 0;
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
 * @brief Get count of all modbus string for modbus connection type Modbus TCP Meter Status i.e. 4 (1: Modbus Serial, 2: Modbus TCP, 3: DI Card, 4: Modbus TCP Meter Status)
 *
 * @return int
 */
int getModbusStrCount()
{
    FILE *fsql;
    int count = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from modbus_str where connection_type = 4 \';", "r");

    fscanf(fsql, "%d", &count);
    fclose(fsql);
    // printf("\nModbus Str count : %d", count);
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
int getIEC104Count()
{
    // printf("\n INSIDE getIEC104CountByIP %s", ip);
    FILE *fsql;
    int count = 0;
    char strCountCommand[300] = {0};
    sprintf(strCountCommand, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT SUM(ct) FROM (SELECT COUNT(DISTINCT mod_iec.mapid) as ct FROM modbus_str m_str INNER JOIN modbus_iec104_map mod_iec ON m_str.rowid = mod_iec.rowid WHERE m_str.connection_type = 2 GROUP BY mod_iec.mapid ORDER BY mod_iec.modbus_addr)\";");
    // printf("\nCommand : %s", strCountCommand);
    fsql = popen(strCountCommand, "r");
    fscanf(fsql, "%d", &count);
    pclose(fsql);
    printf("\n Total Mapping Strings : %d", count);

    return count;
}

int isModbusTCPRunning()
{
    FILE *fp;
    int response = -1;

    fp = popen("pidof modbus_tcp_thread", "r");
    fscanf(fp, "%d", &response);
    pclose(fp);

    printf("pid=%d\n", response);
    if (response > 2)
    {

        printf("Modbus TCP running..\n");
        response = 1;
    }
    else // if modbus_tcp is not running and devices are present then run again
    {
        printf("Modbus TCP not running..\n");
        response = 0;
    }
    return response;
}

void interrupt_handler(int signum)
{

    printf("Caught Ctrl+C / Segmentation fault / Kill signal detected.\n");

    int rowid, mapid;
    char command[400] = {0}, mapSqlCommand[400] = {0}, res[10] = {0}, sqlRes[10] = {0};
    FILE *fsql, *fmapSql;
    datatypeUnion modbusResponseStatus, iec104ResponseStatus;

    modbusResponseStatus.uc = 0;
    iec104ResponseStatus.uc = 1; // FOr iec104 map NT Flag is set to 1 for data not available

    printf("\n ============================================>Resetting all rowid for connection type : %d\n", ModbusConnectionType);

    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT m_str.rowid FROM modbus_str as m_str WHERE m_str.description NOT LIKE '%%STATUS%%' AND m_str.connection_type = %d ORDER BY m_str.rowid; \";", ModbusConnectionType);

    fsql = popen(command, "r");

    /* Iterating for all rowid for given connection type(Modbus TCP / Modbus Serial)*/
    while (fgets(res, sizeof(res), fsql) != NULL)
    {
        sscanf(res, "%d", &rowid);
        printf("\n Resetting rowid : %d", rowid);

        /* Setting 0 to current rowid connection state*/
        // updateValueToShareMemory(MODBUS_STATUS_START_ADDR + rowid, &modbusResponseStatus, 0, TYPE_BINARY, 1);

        /* Get mapped rows for current rowid */

        sprintf(mapSqlCommand, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT mapid  FROM map WHERE map.device = '%d' ORDER BY mapid;\";", rowid);

        fmapSql = popen(mapSqlCommand, "r");

        while (fgets(sqlRes, sizeof(sqlRes), fmapSql) != NULL)
        {
            sscanf(sqlRes, "%d", &mapid);
            printf(", Resetting mapid : %d", mapid);
            /* Setting NT flag 1 to current mapid */
            updateValueToShareMemory(NT_SHMEM_START_ADDR + mapid, &iec104ResponseStatus, 0, TYPE_BINARY, 1);
        }

        rowid = 0;
        mapid = 0;
    }

    // Terminate program
    exit(signum);
}