/**
 * @file modbus_tcp_thread.c
 * @author digireach (you@domain.com)
 * @brief
 * @version 1.1
 * @date 2023-06-26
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
#include <sys/ipc.h>
#include <sys/shm.h>
#include <pthread.h>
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
int getIEC104CountByIP(char *ip);

void *modbusTCP(void *arg)
{
    printf("\n*Inside modbus TCP*\n ");
    char data[100], ip[15] = {0};
    float slope, b_yintercept;
    int sid = 0, ftype = 0, sadd = 0, prevModbusAddress = -2, hadd = 0, ladd = 0, pointsLowerByte = 0, pointsHigherByte = 0, dtype = 0, rowid = -1, map = 0, ab = 0, count = 0, port = 0, objAdd = 0, asdu = 0, point = 0, modStrCount = 0, i = 0, mReadFunStatus, prevRowId = -1, tcpWriteResp = 0, tcpReadRes = 0;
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

    if (modbusStrCount <= 0)
    {
        printf("\n No modbus mapping for modbus tcp found!\n");
        pthread_exit(NULL);
    }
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

    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.points,m_str.data_format,m_str.map,m_tcp.ip,m_tcp.port,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str INNER JOIN modbusconfig_tcp as m_tcp ON m_str.rowid = m_tcp.rowid LEFT OUTER JOIN map ON map.device = m_str.rowid where m_str.connection_type = 2 AND m_tcp.ip = '%s' GROUP BY m_str.rowid ORDER BY m_str.rowid; \";", tempIP);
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
        sscanf(modbusTCPStrArr[modbusStrCtr], "%d|%x|%x|%d|%x|%x|%d|%d|%d|%d|%20[^|]|%d|%d|%d|%d|%f|%f", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte, &modbusDataPoints, &dtype, &map, ip, &port, &objAdd, &asdu, &point, &b_yintercept, &slope);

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
            if (mappingDetails[iec104StrCtr].bit_masking == 1)
            {

                if ((prevModbusAddress != (int)mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr))
                {
                    // printf("\n Inside if()>>>>");
                    /* If bitmasking enable then modbus address used is only 1. Calculating total modbus mapped for all rowids and for individual row id */
                    prevModbusAddress = (int)mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr;
                    totalMappedModbusAddress += 1;
                    rowidTotalMappedModbusAddr += 1;
                }
            }
            else
            {
                // printf("\n Inside else()>>>>");

                /* If bitmasking disable then adding current rowid to total modbus points and current row id available points. Calculating total modbus mapped for all rowids and for individual row id */
                totalMappedModbusAddress += (ftype <= 2) && (mappingDetails[iec104StrCtr].asdu >= 4 && mappingDetails[iec104StrCtr].asdu <= 6) ? mappingDetails[iec104StrCtr].points * 2 : mappingDetails[iec104StrCtr].points;
                ;
                rowidTotalMappedModbusAddr += (ftype <= 2) && (mappingDetails[iec104StrCtr].asdu >= 4 && mappingDetails[iec104StrCtr].asdu <= 6) ? mappingDetails[iec104StrCtr].points * 2 : mappingDetails[iec104StrCtr].points;
                ;
            }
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

    // printf("\n++++++++++++++++++++++++++++++\n");
    // iec104StrCtr = 0;
    // while (iec104StrCtr < iec104StrCount)
    // {
    //     printf("\n Map Str : %d|%d|%d|%d|%d|%d|%d|%d|%f|%f", mappingDetails[iec104StrCtr].mapid, mappingDetails[iec104StrCtr].object_address, mappingDetails[iec104StrCtr].bit_masking, mappingDetails[iec104StrCtr].asdu, mappingDetails[iec104StrCtr].address_type, mappingDetails[iec104StrCtr].points, mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr, mappingDetails[iec104StrCtr].bit_no, mappingDetails[iec104StrCtr].b_yintercept, mappingDetails[iec104StrCtr].slope);
    //     iec104StrCtr++;
    // }
    // printf("\n++++++++++++++++++++++++++++++\n");

    printf("\nConnecting to %s:%d \n", ip, port);

    // printf("\n Map Str : %d|%d|%d|%d|%d|%d|%d|%d|%f|%f", mappingDetails[0].mapid, mappingDetails[0].object_address, mappingDetails[0].bit_masking, mappingDetails[0].asdu, mappingDetails[0].address_type, mappingDetails[0].points, mappingDetails[0].modbus_mapping_addr_ptr, mappingDetails[0].bit_no, mappingDetails[0].b_yintercept, mappingDetails[0].slope);
    // serv_addr.sin_family = AF_INET;
    // serv_addr.sin_port = htons(port);

    // // Convert IPv4 and IPv6 addresses from text to binary form
    // if (inet_pton(AF_INET, ip, &serv_addr.sin_addr) <= 0)
    // {
    //     printf("\nInvalid address/ Address not supported \n");
    //     pthread_exit(NULL);
    //     // return -1;
    // }

    // fcntl(sockfd, F_SETFL, O_NONBLOCK);
    int j = 0;
    // do
    // {
    // errno = 0;
    int temp11;

    while (1)
    {

        // printf("ConnectState %d \n", connectState);

        // setting all flag to 1;
        resetNTFlagList(ntSHMIdList, iec104StrCount);

        // setting all modbus string flag to 0
        resetAllModbusStatus(modbusRowIdStatusSHMIdList, modbusStrCount);

        /* Creating socket . After disconnection/connection failure the function will try again continously, for this it
        is required to create socket again.*/
        if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        {
            printf("\n Socket creation error \n");
            // return -1;
            pthread_exit(NULL);
        }

        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(port);

        // Convert IPv4 and IPv6 addresses from text to binary form
        if (inet_pton(AF_INET, ip, &serv_addr.sin_addr) <= 0)
        {
            printf("\nInvalid address / Address not supported \n");
            pthread_exit(NULL);
            // return -1;
        }
        /* ----------------- test timeout----------------------------*/
        // FD_ZERO(&fdset);
        // FD_SET(sockfd, &fdset);

        tv.tv_sec = 00;
        tv.tv_usec = 700000;
        // tv.tv_usec = 1000000;

        if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char *)&tv, sizeof(struct timeval)) < 0)
        {
            perror("\nsetsockopt recevive timeout error\n");
            // exit(EXIT_FAILURE);
        }

        // if (setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, (const char *)&tv, sizeof(struct timeval)) < 0)
        // {
        //     perror("\nsetsockopt send timeout error\n");
        //     // exit(EXIT_FAILURE);
        // }

        /* ----------------- test timeout----------------------------*/

        // fcntl(sockfd, F_SETFL, O_NONBLOCK);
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
                temp11 = so_error;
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

        /* Setting All NT Flag to 0 i.e. OK. Bcz for analog values separate nt flag is managed but for di it is remaining so setting all nt flag to 1 once connected over TCP */
        int resetSHMId;
        unsigned char *ptr;
        for (int i = 0; i < iec104StrCount; i++)
        {
            resetSHMId = ntSHMIdList[i];
            // printf("\n In resetNTFlagList, NT FLAG SHMid : %d ", resetSHMId);
            ptr = shmat(resetSHMId, NULL, 0);
            if (ptr == (unsigned char *)-1)
            {
                perror("\nNo ptr found.");
                // printf("SHM Id : %d\n", resetSHMId);
                continue;
            }
            *ptr = 0;
            shmdt((void *)ptr);
        }

        // getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &so_error, &socketLen);

        // printf("Temp %d\n", so_error);
        // perror("Error while connecting  : ");
        // printf("%s %d\n", strerror(errno), so_error);

        while (1)
        {

            modbusStrCtr = 0;
            iec104StrCtr = 0;
            uint8_t expectedModbusBytes = 0;
            int modbusFailResponseCounter = 0;
            /* Resetting unmapped list modbus counter to be updated again */
            unmappedModbusAddressCtr = 0;

            /* Send/Received modbus over tcp for each row id */
            while (modbusStrCtr < modbusStrCount)
            {
                /* Updating current modbus string rowid status to 1 indicating data received successfully to shared memory. */
                datatypeUnion modbusResponseStatus;
                modbusResponseStatus.uc = 0;

                printf("\n modbusTCPStrArr[%d] = %s ", modbusStrCtr, modbusTCPStrArr[modbusStrCtr]);
                sscanf(modbusTCPStrArr[modbusStrCtr], "%d|%x|%x|%d|%x|%x|%d|%d|%d|%d|%20[^|]|%d|%d|%d|%d|%f|%f", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte, &modbusDataPoints, &dtype, &map, tempIP, &port, &objAdd, &asdu, &point, &b_yintercept, &slope);
                /* Start Address starts from given - 1 */
                sadd--;

                if (ftype >= 3)
                {
                    /**
                     * @brief Calculating total response bytes the slave device should return for holding (03)/ input register (04)
                     *  where 9 = TCP Header (6 byte) + slave Id (1 byte) + func. code (1 byte) + total bytes( 1 byte)
                     **/
                    expectedModbusBytes = 9 + (pointsLowerByte * 2);
                }
                else
                {
                    /**
                     * @brief Calculating total response bytes the slave device should return for coil (01)/ input status (02)
                     *  where 9 = TCP Header (6 byte) + slave Id (1 byte) + func. code (1 byte) + total bytes( 1 byte)
                     **/
                    expectedModbusBytes = pointsLowerByte % 8 == 0 ? 9 + (pointsLowerByte / 8) : 9 + ((pointsLowerByte / 8) + 1);
                }

                // printf("%d|%x|%x|%x|%x|%d|%d|%d|%d|%d|%d|%f|%f|%d|%s\n", mappingDetails[iec104StrCtr].rowid, sid, ftype, hadd, ladd, pointsLowerByte, dtype, map, objAdd, asdu, point, b_yintercept, slope, port, ip);
                // perror("Error printed by perror");
                // printf("%s\n", strerror(errno));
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
                usleep(200000);
                tcpReadRes = read(sockfd, readbuf, 249);

                printf("\nWrite Respone %d : ", tcpWriteResp);
                printResponseByte(writebuf, tcpWriteResp);

                // errno = 0;
                // perror("Error printed by request : ");
                // printf("%s\n", strerror(errno));

                // sleep(1);

                printf("\nRead Response %d , Expected Length %d : ", tcpReadRes, expectedModbusBytes);
                printResponseByte(readbuf, tcpReadRes);

                // if ((tcpReadRes == ModbusRespDataStart && readbuf[ModbusRespDataStart - 1] == 0xb) || tcpReadRes <= 0 || tcpWriteResp <= 0 || !(readbuf[0] == writebuf[0] && readbuf[1] == writebuf[1] && expectedModbusBytes == tcpReadRes))
                // {
                //     printf("Incorrect data received !\n");

                //     // printf("Breaking from main send/receive while loop.\n");

                //     // reconnect with tcp so breaking loop
                //     break;
                // }

                // errno = 0;
                // perror("Error printed by response : ");
                // printf("%s\n", strerror(errno));

                // printf("\n Received , Slave ID : %d, Function Code : %d, Total Register : %d", readbuf[6], readbuf[7], readbuf[8]);

                // comparing only slave id([6]) and function code[7] and no. of bytes where ModbusRespDataStart = 9 for tcp 6 (tcp frames) + 1 slave id + 1 function code + 1 [total bytes]
                if ((readbuf[ModbusRespDataStart - 3] == writebuf[ModbusRespDataStart - 3]) && (readbuf[ModbusRespDataStart - 2] == writebuf[ModbusRespDataStart - 2]) && (expectedModbusBytes == tcpReadRes))
                {

                    // printf("\n8 iec104 ctr : %d , total iec104 strings : %d , modbus rowid = %d , iec104 row id : %d\n", iec104StrCtr, iec104StrCount, rowid, mappingDetails[iec104StrCtr].rowid);

                    /* If correct modbus response received then set 1 for showing on UI about current modbus string success status*/
                    modbusResponseStatus.uc = 1;

                    if (iec104StrCount != 0)
                    {

                        /* looping through all mapped strings for current row id data to set Modbus & IEC104 Data to shared memory */
                        while (mappingDetails[iec104StrCtr].rowid == rowid)
                        {
                            printf("\n Inside while, rowid : %d, mapid : %d", mappingDetails[iec104StrCtr].rowid, mappingDetails[iec104StrCtr].mapid);

                            setMappingData(&mappingDetails[iec104StrCtr], readbuf, modbusDataPoints);

                            iec104StrCtr++;
                        }
                    }

                    // printf("\n9\n");
                    // printf("\n rowid : %d ,Data format : %d, start address : %d, points : %d, unmapped modbus counter : %d, total unmapped points : %d \t", rowid, dtype, sadd - 1, pointsLowerByte, unmappedModbusAddressCtr, pointsLowerByte - rowidWiseMappedModbusCountList[modbusStrCtr]);

                    /* Setting modbusData for all unmapped modbus address for current rowid */
                    printf("\n Unmapped modbus points for rowid %d : %d\n", rowid, modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]);
                    if ((modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]) != 0)
                    {
                        unmappedModbusAddressCtr = setUnmappedModbusAddressData(readbuf, rowid, dtype, sadd, modbusDataPoints, unmappedModbusAddressList, unmappedModbusAddressCtr, modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]);
                    }
                }
                else
                {
                    printf("Incorrect data received !\n");
                    modbusResponseStatus.uc = 0;

                    /* Setting modbusData for all unmapped modbus address for current rowid */
                    if ((modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]) != 0)
                    {
                        unmappedModbusAddressCtr = unmappedModbusAddressCtr + (modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]);
                    }

                    /* Checking modbus error function code for all function type i.e. for Coil Status, Input Status, Holding Reg , Input Register. Here highest bit set so 0x80 + function code.*/
                    if ((tcpReadRes == ModbusRespDataStart && ((readbuf[ModbusRespDataStart - 2] >= 0x81) && (readbuf[ModbusRespDataStart - 2] <= 0x84))))
                    {
                        printf("\n Modbus Exception Detected ! Error code 0x %x \n", readbuf[ModbusRespDataStart - 1]);
                        if (iec104StrCount != 0)
                        {
                            datatypeUnion ntData;
                            ntData.uc = 1;
                            while (iec104StrCtr < iec104StrCount)
                            {
                                // printf("Inside if---while of modbus error,::::::::::::::: iec104 str ctr : %d ::::::::::::::::::::::: \n", iec104StrCtr);

                                /* Breaking loop if mapping not found for current rowid.*/
                                if (mappingDetails[iec104StrCtr].rowid != rowid)
                                {
                                    // printf("Inside if---while, breaking before setting no matching rowid found (%d !=  %d)!", mappingDetails[iec104StrCtr].rowid, rowid);
                                    break;
                                }

                                /* Resetting mapid NT Flag. No data found.*/
                                // updateValueToShareMemory(NT_SHMEM_START_ADDR + mappingDetails[iec104StrCtr].mapid, &ntData, 0, TYPE_BINARY, 1);

                                iec104StrCtr++;
                            }
                        }
                    }
                    else if (tcpWriteResp <= 0 || tcpReadRes <= 0)
                    {
                        modbusFailResponseCounter++;

                        // if (modbusStrCtr == 9)
                        // {
                        //     printf("\n Waiting fror 20 seconds....\n");
                        //     sleep(20);
                        //     tcpWriteResp = write(sockfd, writebuf, 12);
                        //     printf("\n Written . waiting for 5 seconds \n");

                        //     sleep(5);
                        //     tcpReadRes = read(sockfd, readbuf, 249);
                        //     printf("\n Checking write state again. Write response %d , read response : %d\n", tcpWriteResp, tcpReadRes);
                        // }

                        // getsockopt(sockfd, SOL_BLUETOOTH, SO_ERROR, &so_error, &socketLen);
                        // temp11 = so_error;
                        // printf("\n Socket error %d \n", ip, port, j++, so_error);
                        // printf("\nUnexpected count received.\n");
                        // break;
                    }
                }

                printf("\n Setting modbus status of rowid : %d \n", rowid);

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
                // usleep(100000); // delay between strings
                memset(readbuf, 0, sizeof(readbuf));
                memset(writebuf, 0, sizeof(writebuf));

            } /* end of while, reading modbus str */

            printf("\n Modbus Fail Response counter : %d \n", modbusFailResponseCounter);
            // sleep(5);
            if (modbusFailResponseCounter == modbusStrCount)
            // if ((tcpReadRes == 9 && readbuf[8] == 0xb) || tcpReadRes <= 0 || tcpWriteResp <= 0 || !(readbuf[0] == writebuf[0] && readbuf[1] == writebuf[1] && expectedModbusBytes == tcpReadRes))
            {
                // reconnect with tcp so breaking loop
                printf("%s:%d disconnected. So breaking from outer send/receive while loop.\n", ip, port);
                close(sockfd);

                break;
            }
            usleep(100000); // delay after sending all requests
            // sleep(1); // delay after sending all requests

        } /* end of while , reading all modbus str data for given ip*/
    }
    // } while (so_error == -1);
    close(sockfd);

    usleep(100000);
    printf("\nExiting from thread (%s)\n", ip);
    pthread_exit(NULL);
}

#pragma endregion

int main()
{

    FILE *fp;
    int modStrCount = getModbusStrCount(), i = 0;
    pthread_t thread_id_list[modStrCount];
    int rowidArr[modStrCount], mapidArr[modStrCount];
    char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT DISTINCT m_tcp.ip FROM modbus_str as m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.connection_type = 2 ORDER BY m_str.rowid\';";

    char res[20] = {0}, ipList[modStrCount][15];

    /* Setting global value defined in modbusCommon.h.1 = Modbus Serial, 2 = Modbus TCP, 3 = DI Card, 4 = Modbus TCP Meter Status */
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
