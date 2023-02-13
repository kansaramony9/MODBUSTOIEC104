/**
 * @file multi_thread_client.c
 * @author digireach (you@domain.com)
 * @brief
 * @version 1.1
 * @date 2022-07-29
 *
 * @copyright Copyright (c) 2022
 *
 * Compile this program with '-lpthread' flag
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
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdbool.h>

#define MODBUS_RESP_DATA_START 9

#define MODBUS_SHMEM_START_ADDR 70000 /* Modbus start address */
#define NT_SHMEM_START_ADDR 80000     /* NT flag start address */
#define SQLITE_RESULT_SIZE 100

#pragma region datatype unions / structures

#pragma pack(1)
typedef struct mapping_details
{
    unsigned char modbus_data_format;
    unsigned char bit_masking;
    unsigned char asdu;
    unsigned char address_type;
    unsigned char points;
    unsigned short int rowid;
    unsigned short int mapid;
    int modbus_starting_address;
    int *modbus_mapping_addr_ptr;
    unsigned char *bit_no;
    int *object_address;
    float slope;
    float b_yintercept;
} mapDetailsStruct;

typedef union modbus_dataType_union
{
    unsigned char c[4];
    signed short int short_data_signed;
    unsigned short int short_data_unsigned;
    signed int big_data_signed;
    unsigned int big_data_unsigned;
    float f;
    unsigned char uc;
} modbusDatatypeUnion;

/* Modbus Datatype sequence number starting from 1. Also applied same sequence in UI  configuration*/
enum modbusDataTypeIndex
{
    TYPE_BINARY = 1,
    TYPE_SIGN_INT16,
    TYPE_UNSIGN_INT16,
    TYPE_SIGN_INT32,
    TYPE_UNSIGN_INT32,
    TYPE_FLOAT,
    TYPE_FLOAT_INVERSE
};
#pragma endregion

#pragma region function declarations
void *modbusTCP(void *arg);
void printResponseByte(unsigned char *buf);
int createModbusShareMemAddress(int rowid, int len, int dtype);
int createIEC104ShareMemAddress(int addr, int len, int dtype);
int createNTFlagShareMemAddress(int map);
int setMappingData(mapDetailsStruct *mappingDetail, unsigned char *readbuf, int rowidModbusCount);
modbusDatatypeUnion getModbusData(unsigned char *readbuf, int dtype, int modbusStartAddress, int currentModbusAddress);
int setUnmappedModbusAddressData(unsigned char *readbuf, int rowid, int dtype, int modbusStartAddress, int totalModbusPoints, int *unmappedModbusListPtr, int unmappedModbusListCtr, int unmappedCount);
void spanConversation(mapDetailsStruct *mappingDetails, int iec104ObjectAddress, int position, modbusDatatypeUnion *mdbusData1, modbusDatatypeUnion *mdbusData0);
int getModbusStrCount();
int getStrCountByIP(char *ip);
int getIEC104CountByIP(char *ip);
int resetNTFlagList(int *idListPtr, int len);
int updateValueToShareMemory(int key, union modbus_dataType_union *val, int position, int dtype, int points);
void setUnstructuredMappingDetails(mapDetailsStruct *mappingDetail);
int getDoublePointValue(int point0, int point1);
void setUnmappedModbusAddress(char *modbusTCPStrArr, int *unmappedModbusAddressList, mapDetailsStruct *mappingDetailsList, int totalUnmappedModbusAddress);

#pragma endregion

int main()
{
    FILE *fp;
    int modStrCount = getModbusStrCount(), i = 0;
    pthread_t thread_id_list[modStrCount];
    int rowidArr[modStrCount], mapidArr[modStrCount];
    char *command = "sqlite3 /var/www/html/iec104/db/iec104 \'SELECT DISTINCT m_tcp.ip FROM modbus_str as m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.connection_type = 2 ORDER BY m_str.rowid\';";

    char res[20] = {0}, ipList[modStrCount][15];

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
    int sid = 0, ftype = 0, sadd = 0, hadd = 0, ladd = 0, pointsLowerByte = 0, pointsHigherByte = 0, dtype = 0, rowid = -1, map = 0, ab = 0, count = 0, port = 0, objAdd = 0, asdu = 0, point = 0, modStrCount = 0, i = 0, mReadFunStatus, prevRowId = -1, tcpWriteResp = 0, tcpReadRes;
    int sockfd, tempRowid, connectState, modbusStrCount = 0, modbusStrCtr = 0, iec104StrCount = 0, iec104StrCtr = 0, totalModbusAddress = 0, totalMappedModbusAddress = 0, unmappedModbusAddressCtr = 0, rowidTotalMappedModbusAddr = 0;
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

    printf("\n0\n");
    /* Getting total modbus rows for current ip*/
    modbusStrCount = getStrCountByIP(tempIP);

    printf("\n1\n");
    /* Getting total mapped rows for current ip*/
    iec104StrCount = getIEC104CountByIP(tempIP2);

    printf("\n2\n");

    /*Shared Memory IPC declaration*/
    void *mdbusDataPtr, *iec104DataPtr, *ntFlagPtr;
    int modbusSHMIdList[modbusStrCount], rowidWiseMappedModbusCountList[modbusStrCount], iec104SHMIdList[iec104StrCount], ntSHMIdList[iec104StrCount];
    char modbusTCPStrArr[modbusStrCount][SQLITE_RESULT_SIZE], iec104StrArr[iec104StrCount][SQLITE_RESULT_SIZE], iec104Str[SQLITE_RESULT_SIZE];
    mapDetailsStruct mappingDetails[iec104StrCount];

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

    printf("\nFor ip %s total str count is %d\n", tempIP, modbusStrCount);
    tempRowid = rowid;
    // printf("\n 1. IP is %s\n", ip);

    sprintf(command, "sqlite3 /var/www/html/iec104/db/iec104 \"SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.data_format,m_str.map,m_tcp.ip,m_tcp.port,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str INNER JOIN modbusconfig_tcp as m_tcp ON m_str.rowid = m_tcp.rowid LEFT OUTER JOIN map ON map.device = m_str.rowid where m_str.connection_type = 2 AND m_tcp.ip = '%s' GROUP BY m_str.rowid ORDER BY m_str.rowid; \";", tempIP);
    // sprintf(command, "sqlite3 /var/www/html/iec104/db/iec104 \"SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.data_format,m_str.map,m_tcp.ip,m_tcp.port,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str INNER JOIN modbusconfig_tcp as m_tcp ON m_str.rowid = m_tcp.rowid INNER JOIN map ON map.device = m_str.rowid where m_str.connection_type = 2 AND m_tcp.ip = '%s' ORDER BY m_str.rowid; \";", tempIP);
    // printf("\n\nCommand %s\n", command);
    // printf("In thread for ip %s\n", ip);
    printf("\n3\n");

    fp = popen(command, "r");
    modbusStrCtr = 0;
    iec104StrCtr = 0;

    while (fgets(modbusTCPStrArr[modbusStrCtr], sizeof(modbusTCPStrArr[modbusStrCtr]), fp) != NULL)
    {

        printf("\n4 : %s\n", modbusTCPStrArr[modbusStrCtr]);
        // printf("\tcp str=%s", tcpStr[i]);
        sscanf(modbusTCPStrArr[modbusStrCtr], "%d|%x|%x|%d|%x|%x|%d|%d|%d|%20[^|]|%d|%d|%d|%d|%f|%f", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte, &dtype, &map, ip, &port, &objAdd, &asdu, &point, &b_yintercept, &slope);

        /* Calculating total modbus address available */
        totalModbusAddress += pointsLowerByte;
        // printf("\n Total modbus points : %d , points lower byte : %d", totalModbusAddress, pointsLowerByte);

        /*initializing shared memory pointers*/
        createModbusShareMemAddress(rowid, pointsLowerByte, dtype);

        /* Get mapped rows for current rowid */
        sprintf(mapSqlCommand, "sqlite3 /var/www/html/iec104/db/iec104 \"SELECT map.mapid,map.object_address,map.bit_masking,map.slave_type,map.address_type,map.points,mod_iec.modbus_addr,IFNULL(mod_iec.bit_no,-1) as bit_no,map.b_yintercept,map.slope  FROM map INNER JOIN modbus_iec104_map as mod_iec ON mod_iec.mapid = map.mapid WHERE map.device = '%d' ORDER BY mod_iec.modbus_addr, mod_iec.bit_no LIMIT 1;\";", rowid);

        /* Resetting b_yintercept and slope */
        b_yintercept = 0;
        slope = 0;

        printf("\n map sql : %s", mapSqlCommand);
        fmapSql = popen(mapSqlCommand, "r");
        while (fgets(iec104Str, sizeof(iec104Str), fmapSql) != NULL)
        {
            printf("\n Map SQL Result : %s ", iec104Str);

            printf("\n5.1\n");

            /* Float variable used to get data from string buffer and copy to structure members(b_yintercept and slope) due to bus error when set directly using structure member */
            float f1, f2;

            /* Setting data from mapping string by typecasting for given rowid to structure. For float type data, b_yintercept and slope, using external variable since it results into "Bus error (core dumped)" .*/
            sscanf(iec104Str, "%d|%d|%d|%d|%d|%d|%d|%d|%f|%f", &mappingDetails[iec104StrCtr].mapid, &mappingDetails[iec104StrCtr].object_address, &mappingDetails[iec104StrCtr].bit_masking, &mappingDetails[iec104StrCtr].asdu, &mappingDetails[iec104StrCtr].address_type, &mappingDetails[iec104StrCtr].points, &mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr, &mappingDetails[iec104StrCtr].bit_no, &b_yintercept, &slope);

            mappingDetails[iec104StrCtr].rowid = rowid;
            mappingDetails[iec104StrCtr].modbus_data_format = dtype;
            mappingDetails[iec104StrCtr].modbus_starting_address = sadd - 1;
            mappingDetails[iec104StrCtr].b_yintercept = b_yintercept;
            mappingDetails[iec104StrCtr].slope = slope;

            printf("\n5.2\n");

            printf("\n Map Str : %d|%d|%d|%d|%d|%d|%d|%d|%f|%f", mappingDetails[iec104StrCtr].mapid, mappingDetails[iec104StrCtr].object_address, mappingDetails[iec104StrCtr].bit_masking, mappingDetails[iec104StrCtr].asdu, mappingDetails[iec104StrCtr].address_type, mappingDetails[iec104StrCtr].points, mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr, mappingDetails[iec104StrCtr].bit_no, mappingDetails[iec104StrCtr].b_yintercept, mappingDetails[iec104StrCtr].slope);

            if (mappingDetails[iec104StrCtr].bit_masking == 1)
            {
                /* If bitmasking enable then modbus address used is only 1. Calculating total modbus mapped for all rowids and for individual row id */
                totalMappedModbusAddress += 1;
                rowidTotalMappedModbusAddr += 1;
            }
            else
            {
                /* If bitmasking disable then adding current rowid to total modbus points and current row id available points. Calculating total modbus mapped for all rowids and for individual row id */
                totalMappedModbusAddress += mappingDetails[iec104StrCtr].points;
                rowidTotalMappedModbusAddr += mappingDetails[iec104StrCtr].points;
            }
            if (mappingDetails[iec104StrCtr].address_type == 0)
            {
                /**
                 * @brief Set the Unstructured Mapping Details object
                 * If Unstructured type , set mapping bit, modbus address & iec104 address list to given mappingDetails index
                 * Creates individual shared memory block for each object address.
                 */
                setUnstructuredMappingDetails(&mappingDetails[iec104StrCtr]);
            }
            else
            {
                /* If structured type, as object address are in sequence creating shared memory block of size points with key same as object address*/
                createIEC104ShareMemAddress(objAdd, pointsLowerByte, dtype);
            }

            /* Clearing iec104 mapping string buffer */
            memset(iec104Str, 0, sizeof(iec104Str));

            /* Creating shared memory block for NT flag with mapid as its identifier. */
            createNTFlagShareMemAddress(mappingDetails[iec104StrCtr].mapid);
            iec104StrCtr++;
        } /* end of while, reading all mapped rows for given row id */

        pclose(fmapSql);
        /* Setting current row id mapped modbus address count */
        rowidWiseMappedModbusCountList[modbusStrCtr] = rowidTotalMappedModbusAddr;

        // printf("\n i = %d, Rowid = %d, modbus SHM = %d, Object Address = %d, iec104 SHM = %d, mapid = %d, ntflag SHM = %d\n", i, rowid, modbusSHMIdList[i], objAdd, iec104SHMIdList[i], map, ntSHMIdList[i]);

        rowidTotalMappedModbusAddr = 0;
        modbusStrCtr++;
        // printf("\n ^222Inside while Mapping row id : %d, data format : %d\n", mappingDetails[0].rowid, mappingDetails[0].modbus_data_format);

    } /* end of while, reading all rowids for given ip */

    pclose(fp);

    printf("\n6\n");

    // printf("\n ^Outside while Mapping row id : %d, data format : %d", mappingDetails[0].rowid, mappingDetails[0].modbus_data_format);

    printf("\n Total modbus address : %d, total mapped address: %d", totalModbusAddress, totalMappedModbusAddress);

    /* Creating array with size equal to sum of all modbus unmapped  for all rowids */
    int unmappedModbusAddressList[totalModbusAddress - totalMappedModbusAddress];
    printf("\n6.1");
    /* Setting all unmapped modbus address for all rowids into array */
    setUnmappedModbusAddress(modbusTCPStrArr, unmappedModbusAddressList, mappingDetails, totalModbusAddress - totalMappedModbusAddress);

    printf("\n7\n");
    printf("\nConnecting to %s:%d \n", ip, port);

    printf("\n Map Str : %d|%d|%d|%d|%d|%d|%d|%d|%f|%f", mappingDetails[0].mapid, mappingDetails[0].object_address, mappingDetails[0].bit_masking, mappingDetails[0].asdu, mappingDetails[0].address_type, mappingDetails[0].points, mappingDetails[0].modbus_mapping_addr_ptr, mappingDetails[0].bit_no, mappingDetails[0].b_yintercept, mappingDetails[0].slope);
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

        // FD_ZERO(&fdset);
        // FD_SET(sockfd, &fdset);
        // tv.tv_sec = 2;
        // tv.tv_usec = 0;

        // setting all flag to 1;
        resetNTFlagList(ntSHMIdList, iec104StrCount);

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

        // getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &so_error, &socketLen);

        // printf("Temp %d\n", so_error);
        // perror("Error while connecting  : ");
        // printf("%s %d\n", strerror(errno), so_error);

        while (1)
        {

            modbusStrCtr = 0;
            iec104StrCtr = 0;

            /* Resetting unmapped list modbus counter to be updated again */
            unmappedModbusAddressCtr = 0;

            /* Send/Received modbus over tcp for each row id */
            while (modbusStrCtr < modbusStrCount)
            {
                printf("\n  modbusTCPStrArr[%d] = %s", modbusStrCtr, modbusTCPStrArr[i]);
                sscanf(modbusTCPStrArr[modbusStrCtr], "%d|%x|%x|%d|%x|%x|%d|%d|%d|%20[^|]|%d|%d|%d|%d|%f|%f", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte, &dtype, &map, tempIP, &port, &objAdd, &asdu, &point, &b_yintercept, &slope);
                /* Start Address starts from given - 1 */
                sadd--;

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
                printf("Write Respone %d \n", tcpWriteResp);

                // errno = 0;
                // perror("Error printed by request : ");
                // printf("%s\n", strerror(errno));

                // sleep(1);
                usleep(250000);
                tcpReadRes = read(sockfd, readbuf, 249);
                printf(" Read Response %d\n", tcpReadRes);
                printf("%x %x %x %x %x %x %x %x %x", readbuf[0], readbuf[1], readbuf[2], readbuf[3], readbuf[4], readbuf[5], readbuf[6], readbuf[7], readbuf[8]);
                printf("\n isequal =  %d \n", tcpReadRes == 9);
                if ((tcpReadRes == 9 && readbuf[8] == 0xb) || tcpReadRes <= 0 || tcpWriteResp <= 0)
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
                    printf("\n8 iec104 ctr : %d , rowid : %d\n", iec104StrCtr, mappingDetails[0].rowid);
                    if (iec104StrCount != 0)
                    {

                        /* looping through all mapped strings for current row id data to set Modbus & IEC104 Data to shared memory */
                        while (mappingDetails[iec104StrCtr].rowid == rowid)
                        {
                            setMappingData(&mappingDetails[iec104StrCtr], readbuf, pointsLowerByte);
                            iec104StrCtr++;
                        }
                    }

                    printf("\n9\n");
                    // printf("\n rowid : %d ,Data format : %d, start address : %d, points : %d, unmapped modbus counter : %d, total unmapped points : %d \t", rowid, dtype, sadd - 1, pointsLowerByte, unmappedModbusAddressCtr, pointsLowerByte - rowidWiseMappedModbusCountList[modbusStrCtr]);

                    /* Setting modbusData for all unmapped modbus address for current rowid */
                    unmappedModbusAddressCtr = setUnmappedModbusAddressData(readbuf, rowid, dtype, sadd, pointsLowerByte, &unmappedModbusAddressList, unmappedModbusAddressCtr, pointsLowerByte - rowidWiseMappedModbusCountList[modbusStrCtr]);
                }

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
                usleep(50000); // delay between strings
                memset(readbuf, 0, sizeof(readbuf));
                memset(writebuf, 0, sizeof(writebuf));
            } /* end of while, reading modbus str */

            if ((tcpReadRes == 9 && readbuf[8] == 0xb) || tcpReadRes <= 0 || tcpWriteResp <= 0)
            {
                // reconnect with tcp so breaking loop
                printf("%s:%d disconnected. So breaking from outer send/receive while loop.\n", ip, port);
                close(sockfd);

                break;
            }
            sleep(1); // delay after sending all requests

        } /* end of while , reading all modbus str data for given ip*/
    }
    // } while (so_error == -1);
    close(sockfd);

    usleep(100000);
    printf("\nExiting from thread (%s)\n", ip);
    pthread_exit(NULL);
}

void printResponseByte(unsigned char *buf)
{
    printf("\n Received Byte : ");
    for (int i = 0; *(buf + i) != '\0'; i++)
    {
        printf("%x", *buf);
        buf++;
    }
    printf("\n");
}

/**
 * @brief Create a Modbus Share Mem Address object
 * 
 * @param rowid rowid for wh  ich   
 * @param len number of points
 * @param dtype data format of the data received
 * @return int 
 */
int createModbusShareMemAddress(int rowid, int len, int dtype)
{
    char keyName[20] = {0};
    int key, shmid;
    sprintf(keyName, "m_%d", rowid);

    key = MODBUS_SHMEM_START_ADDR + rowid;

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
    // switch (dtype)
    // {
    // case TYPE_BINARY: //Binary
    //     shmid = shmget(key, sizeof(unsigned char) * len, 0666 | IPC_CREAT);
    //     // return (unsigned char *)shmat(shmid, NULL, 0);
    //     break;
    // case TYPE_SIGN_INT16: //Signed Int16
    //     shmid = shmget(key, sizeof(signed short int) * len, 0666 | IPC_CREAT);
    //     // return (short int *)shmat(shmid, NULL, 0);
    //     break;
    // case TYPE_UNSIGN_INT16: //Unsigned Int16
    //     shmid = shmget(key, sizeof(unsigned short int) * len, 0666 | IPC_CREAT);
    //     // return (unsigned short int *)shmat(shmid, NULL, 0);
    //     break;
    // case TYPE_SIGN_INT32: //Signed Int32
    //     shmid = shmget(key, sizeof(signed int) * len, 0666 | IPC_CREAT);
    //     // return (int *)shmat(shmid, NULL, 0);

    //     break;
    // case TYPE_UNSIGN_INT32: //Unsigned Int32
    //     shmid = shmget(key, sizeof(unsigned int) * len, 0666 | IPC_CREAT);
    //     // return (unsigned int *)shmat(shmid, NULL, 0);
    //     break;
    // case TYPE_FLOAT: //Float
    //     shmid = shmget(key, sizeof(float) * len, 0666 | IPC_CREAT);
    //     // return (float *)shmat(shmid, NULL, 0);
    //     break;
    // case TYPE_FLOAT_INVERSE: //Float Inverse
    //     shmid = shmget(key, sizeof(float) * len, 0666 | IPC_CREAT);
    //     // return (float *)shmat(shmid, NULL, 0);
    //     break;
    // default:
    //     shmid = shmget(key, sizeof(int) * len, 0666 | IPC_CREAT);
    //     // return (int *)shmat(shmid, NULL, 0);
    //     break;
    // }
    if (shmid < 0)
    {
        perror("\nError creating error for row id :");
        printf("%d\n", rowid);
        return -1;
    }
    return shmid;
}

int createIEC104ShareMemAddress(int addr, int len, int asdu)
{
    char keyName[20] = {0};
    int key, shmid;

    // key = ftok(keyName, 34);
    key = addr;

    /*For Single/Double ASDU type required byte is 1 */
    if (asdu >= 1 && asdu <= 6)
    {
        shmid = shmget(key, sizeof(unsigned char) * len, 0666 | IPC_CREAT);
    }
    else
    {
        /* for other datatypes than Single/Double type using 4 bytes */
        shmid = shmget(key, 4 * len, 0666 | IPC_CREAT);
    }

    if (shmid < 0)
    {
        perror("\nError creating shared memory for asdu object address ");
        printf(" %d\n", addr);
        return -1;
    }
    return shmid;
}

int createNTFlagShareMemAddress(int map)
{
    char keyName[20] = {0};
    int key, shmid;

    key = NT_SHMEM_START_ADDR + map;
    shmid = shmget(key, sizeof(unsigned char), 0666 | IPC_CREAT);
    // key = ftok(keyName, 34);
    if (shmid < 0)
    {
        perror("\nError creating shared memory of nt flag.\n ");
        return -1;
    }
    return shmid;
}

/**
 * @brief Sets all nt flag to 1 indicating data is not available
 * from slave device
 * @param idListPtr address of array consisting shared memory identifier list of all mapping string for the given ip in which this function is called.
 * @param len Total mappings of the ip
 * @return int 
 */
int resetNTFlagList(int *idListPtr, int len)
{
    int resetSHMId;
    unsigned char *ptr;
    for (int i = 0; i < len; i++)
    {
        resetSHMId = *(idListPtr + i);
        ptr = shmat(resetSHMId, NULL, 0);
        if (ptr == (unsigned char *)-1)
        {
            perror("\nNo ptr found.");
            printf("SHM Id : %d", resetSHMId);
            continue;
        }
        *ptr = 1;
        shmdt((void *)ptr);
    }
}

/**
 * @brief Set the modbus address to shared memory as well as to its mapped modbus address.
 * 
 * @param mappingDetail current row id's iec104 mapped details
 * @param readbuf received buffer from slave device
 * @param rowidModbusCount total modbus count for given rowid.
 * @return int 
 */
int setMappingData(mapDetailsStruct *mappingDetail, unsigned char *readbuf, int rowidModbusCount)
{
    modbusDatatypeUnion modbusData1, modbusData0, bitMaskingModbusData, ntData;
    short unsigned int points = 0, modbusRowStartAddr, modbusMapStartAddr = 0, bitMapStartNo = 0, currentModbusAddress = 0, iec104CurrentObjectAddress = 0, dtype = mappingDetail->modbus_data_format, iec104ObjectAddressCtr = 0, temp = 0;
    bool isDoublePoint = false;
    modbusRowStartAddr = mappingDetail->modbus_starting_address;

    // printf("\n In setMappingdata, modbus start address : %d , iec104 start address : %d, datatype : %d", mappingDetail->modbus_mapping_addr_ptr, mappingDetail->object_address, mappingDetail->modbus_data_format);
    /* If address type is Structured */
    if (mappingDetail->address_type == 1)
    {
        /* Getting current modbus & iec104 mapped start address insequence */
        modbusMapStartAddr = (int)mappingDetail->modbus_mapping_addr_ptr;
        iec104CurrentObjectAddress = (int)mappingDetail->object_address;
    }

    /* If bit masking is enabled */
    if (mappingDetail->bit_masking == 1)
    {
        /* Getting current bit masked address value and updating to shared memory */
        bitMaskingModbusData = getModbusData(readbuf, mappingDetail->modbus_data_format, modbusRowStartAddr, modbusMapStartAddr);
        updateValueToShareMemory(MODBUS_SHMEM_START_ADDR + mappingDetail->rowid, &bitMaskingModbusData, modbusMapStartAddr - modbusRowStartAddr, dtype, rowidModbusCount);

        /* Setting modbus data of current mapped bit masked modbus address byte to readbuf */
        readbuf = bitMaskingModbusData.c;
        modbusRowStartAddr = 0;
        bitMapStartNo = (int)mappingDetail->bit_no;
        dtype = TYPE_BINARY;
        isDoublePoint = mappingDetail->asdu >= 4 && mappingDetail->asdu <= 6;
    }

    for (size_t i = 0; i < mappingDetail->points; i++)
    {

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
                currentModbusAddress = modbusMapStartAddr + i;
            }
            /* Getting IEC104 Object Address */

            /* Increment object address as it is in sequence */
            // iec104CurrentObjectAddress++;

            /* Setting index number for value of object address to be added in shared memory block at key same as iec104 starting object address. E.g. Object address = 3001 and total points = 12 then for 3003 location in shared memory will be address of 3001 + 2 (value of i)  */
            iec104ObjectAddressCtr = i;
        }
        else
        {
            /* If Unstructured Type */

            if (mappingDetail->bit_masking == 1)
            {
                /* Bitmasking is enabled and bit no is not in sequence so getting bit no from array by adding array address with offset value*/
                currentModbusAddress = *(mappingDetail->bit_no + i);
            }
            else
            {
                /* Here modbus address is not in sequence so getting address from array by adding array's address with offset value */
                currentModbusAddress = *(mappingDetail->modbus_mapping_addr_ptr + i);
            }

            /* Getting iec104 object address from array by getting value of address added with index value*/
            iec104CurrentObjectAddress = *(mappingDetail->modbus_mapping_addr_ptr + i);

            /* As object address are not in sequence for Unstructured type, each object address has its own unique key location in shared memory address by its address */
            iec104ObjectAddressCtr = 0;
        }

        /* Getting Modbus Data */
        modbusData1 = getModbusData(readbuf, dtype, modbusRowStartAddr, currentModbusAddress);

        /* Updating modbus value to shared memory if bitmasking not available as in this loop modbus data contains bit value of single modbus address that is updated already before for loop */
        if (mappingDetail->bit_masking != 1)
        {
            updateValueToShareMemory(MODBUS_SHMEM_START_ADDR + mappingDetail->rowid, &modbusData1, currentModbusAddress - modbusRowStartAddr, dtype, rowidModbusCount);
        }

        if (isDoublePoint && (i % 2 == 0))
        {
            /* If double point and reading first point then skip and get 2nd point value then set IEC104 value */
            modbusData0 = modbusData1;
            continue;
        }

        /* Setting iec104 value */
        spanConversation(mappingDetail, iec104CurrentObjectAddress, iec104ObjectAddressCtr, &modbusData1, &modbusData0);

        /* Clearing modbus data old values */
        memset(modbusData1.c, 0, sizeof(modbusData1.c));
        memset(modbusData0.c, 0, sizeof(modbusData0.c));
    }

    /* Updating nt flag for current mapping string to shared memory */
    ntData.uc = 0;
    updateValueToShareMemory(NT_SHMEM_START_ADDR + mappingDetail->mapid, &ntData, 0, TYPE_BINARY, 1);
}

/**
 * @brief Set the Unmapped Modbus Address Data to shared memory block
 * 
 * @param readbuf modbus data buffer in bytes read from slave
 * @param rowid rowid whose modbus data is to be updated
 * @param dtype data type in which data is to be set
 * @param modbusStartAddress current row id modbus starting address
 * @param totalModbusPoints current row id total available modbus points
 * @param unmappedModbusListPtr all unmapped list for given ip array pointer
 * @param unmappedModbusListCtr all unmapped list counter. It will be the starting index indicating start of current rowid unmapped data incremented by previous rowid unmapped modbus count.
 * @param unmappedCount current rowid unmapped modbus address count
 * @return int 
 */
int setUnmappedModbusAddressData(unsigned char *readbuf, int rowid, int dtype, int modbusStartAddress, int totalModbusPoints, int *unmappedModbusListPtr, int unmappedModbusListCtr, int unmappedCount)
{

    // printf("\n Inside setUnmappedModbusAddressData, rowid = %d, data-format = %d, modbus start address: %d, total modbus points : %d, current unmapped counter : %d, unmapped modbus count : %d", rowid, dtype, modbusStartAddress, totalModbusPoints, unmappedModbusListCtr, unmappedCount);
    int i = unmappedModbusListCtr, currentModbusAddress;
    modbusDatatypeUnion modbusData;

    for (; i < (unmappedModbusListCtr + unmappedCount); i++)
    {
        currentModbusAddress = *(unmappedModbusListPtr + i);
        modbusData = getModbusData(readbuf, dtype, modbusStartAddress, currentModbusAddress);
        // printf("\n i = %d, unmapped modbus address %d , modbus data : %f", i, *(unmappedModbusListPtr + i), modbusData.f);
        updateValueToShareMemory(MODBUS_SHMEM_START_ADDR + rowid, &modbusData, currentModbusAddress - modbusStartAddress, dtype, totalModbusPoints);
    }
    // printf("\n Unmapped modbus last index : %d", unmappedModbusListCtr);
    return i;
}

/**
 * @brief Get the Modbus Data from buffer received from the slave device for given  modbus address.
 * 
 * @param readbuf address of array consisting of bytes received from slave device.
 * @param dtype data format in which the data is to be converted.
 * @param modbusStartAddress modbus starting address to which the data is requested to be read from.
 * @param currentModbusAddress current modbus address whose value is to be fetched from received buffer and returned.
 * @return modbusDatatypeUnion 
 */
modbusDatatypeUnion getModbusData(unsigned char *readbuf, int dtype, int modbusStartAddress, int currentModbusAddress)
{
    int i = 0, dataByteCtr = 0;

    /* diff is the difference between the modbus start address and modbus address whose value is to be found*/
    int diff = currentModbusAddress - modbusStartAddress;
    int start, bit_no, dataByte = 0;

    // printf("\n ** S.Id : %d , F.Code : %d ,To.Bytes : %d, modbusStartAddress : %d , current modbus address : %d \n", *(readbuf + 6), *(readbuf + 7), *(readbuf + 8), modbusStartAddress, currentModbusAddress);
    modbusDatatypeUnion modbusData;
    // printf("\n Slave id : %d", readbuf + 6);
    switch (dtype)
    {
    case TYPE_BINARY: // Binary
        /* start is the index number of databyte. MODBUS_RESP_DATA_START contains the position at which data byte starts in received buffer.For coil, 1 byte consists of 8 individual coil status, so dividing diff by 8 gives index position of data byte in which current modbus address coil value is present  */
        start = MODBUS_RESP_DATA_START + (diff / 8);
        /* Getting remaining from difference gets actual bit position at which coil status is present */
        bit_no = diff % 8;
        dataByte = *(readbuf + start);
        modbusData.uc = dataByte >> bit_no & 1;
        break;

    case TYPE_SIGN_INT16: // Signed Int16
        start = MODBUS_RESP_DATA_START + (diff * 2);
        for (i = 1; i >= 0; i--, start++)
        {
            // printf("%d \t", *(readbuf + i));
            modbusData.c[i] = *(readbuf + start);
        }
        break;
    case TYPE_UNSIGN_INT16: // Unsigned Int16
        start = MODBUS_RESP_DATA_START + (diff * 2);
        for (i = 1; i >= 0; i--, start++)
        {
            // printf("%d \t", *(readbuf + i));
            modbusData.c[i] = *(readbuf + start);
        }
        break;
    case TYPE_SIGN_INT32: // Signed Int32
        start = MODBUS_RESP_DATA_START + (diff * 4);
        for (i = 3; i >= 0; i--, start++)
        {
            // printf("%d \t", *(readbuf + i));
            modbusData.c[i] = *(readbuf + start);
        }
        break;
    case TYPE_UNSIGN_INT32: // Unsigned Int32
        start = MODBUS_RESP_DATA_START + (diff * 4);
        for (i = 3; i >= 0; i--, start++)
        {
            // printf("%d \t", *(readbuf + i));
            modbusData.c[i] = *(readbuf + start);
        }
        break;
    case TYPE_FLOAT: // Float
        start = MODBUS_RESP_DATA_START + (diff * 4);
        for (i = 3; i >= 0; i--, start++)
        {
            // printf("%d \t", *(readbuf + i));
            modbusData.c[i] = *(readbuf + start);
        }
        break;
    case TYPE_FLOAT_INVERSE: // Float Inverse Mid-Big Endian (BADC)
        start = MODBUS_RESP_DATA_START + (diff * 4);
        // printf("\n Float Inverse start : %d , difference : %d \n", start, diff);
        for (i = 1; i >= 0; i--, start++)
        {
            // printf("%d \t", *(readbuf + start));
            modbusData.c[i] = *(readbuf + start);
        }
        for (i = 3; i >= 2; i--, start++)
        {
            // printf("%d \t", *(readbuf + start));
            modbusData.c[i] = *(readbuf + start);
        }
        // printf("\n diff: %d | %x %x %x %x |  %f", diff, modbusData.c[0], modbusData.c[1], modbusData.c[2], modbusData.c[3], modbusData.f);
        break;
    default:
        printf("No matching data format found!\n");
        break;
    }

    return modbusData;
}

/**
 * @brief Writes value to shared memory block for given key.
 * 
 * @param key key will be the modbus address,object address or nt flag id
 * @param val union holding value to be converted to given data format and store to shared memory.
 * @param position position at which given value is to be stored in shared memory block.
 * @param dtype data format to which the given value is to be converted.
 * @param points Number of points a given key contains.
 * @return int 
 */
int updateValueToShareMemory(int key, union modbus_dataType_union *val, int position, int dtype, int points)
{
    void *ptr;

    int shmid;

    /* Getting shared memory identifier for given key. */
    if (dtype == TYPE_BINARY)
    {
        /* For binary type each address will hold 1 byte of data */
        shmid = shmget(key, sizeof(unsigned char) * points, 0666 | IPC_EXCL);
    }
    else
    {
        /* For other than binary type each address will hold 4 byte of data */
        shmid = shmget(key, 4 * points, 0666 | IPC_EXCL);
    }

    /* Attaching shared memory block to the current program. */
    ptr = shmat(shmid, NULL, 0);

    /* Setting value to shared memory block for given data format */
    switch (dtype)
    {
    case TYPE_BINARY: // Binary
        /**
         * @brief First converts the void pointer to unsigned char 1 byte pointer
         * and increments the pointer at the position from the start to which the value is to be placed.
         */
        *((unsigned char *)ptr + position) = val->uc;
        // printf("\nIn updateValueToShareMemory position : %d, value : %d", position, *((unsigned char *)ptr + position));
        // return (unsigned char *)shmat(shmid, NULL, 0);
        break;
    case TYPE_SIGN_INT16: // Signed Int16
        *((short int *)ptr + position) = val->short_data_signed;

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_UNSIGN_INT16: // Unsigned Int16
        *((unsigned short int *)ptr + position) = val->short_data_unsigned;

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_SIGN_INT32: // Signed Int32
        *((int *)ptr + position) = val->big_data_signed;

        // return shmat(shmid, NULL, 0);

        break;
    case TYPE_UNSIGN_INT32: // Unsigned Int32
        *((unsigned int *)ptr + position) = val->big_data_unsigned;

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_FLOAT: // Float
        *((float *)ptr + position) = val->f;

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_FLOAT_INVERSE: // Float Inverse
        *((float *)ptr + position) = val->f;

        // return shmat(shmid, NULL, 0);
        break;
    default:
        *((int *)ptr + position) = val->big_data_signed;

        // return (int *)shmat(shmid, NULL, 0);
        break;
    }

    /* Detaching shared memory block from the program */
    shmdt(ptr);
}

/**
 * @brief Calculates spanning value from modbus value for iec104
 * for given slope and b_yintercept. Writes this converted value to 
 * shared memory.
 * @param mappingDetails struct containing all mapping details for given modbus address and iec104 address
 * @param iec104ObjectAddress object address acts as key to which the iec104 value is to be written in shared memory block. If Address type is Structured then object address will be the start address or Unstructured then actual object address.
 * @param position Position at which the value is to be placed in shared memory block. For Structured only it will be different else for Unstructured it will be 0 as each object address in this case will act as single shared memory location.
 * @param mdbusData1 Modbus value that is to be converted. For ASDU type Double Point it will be the value of bit 1.
 * @param mdbusData0 Modbus value in case of ASDU type Double Point only for bit 0.
 */
void spanConversation(mapDetailsStruct *mappingDetails, int iec104ObjectAddress, int position, modbusDatatypeUnion *mdbusData1, modbusDatatypeUnion *mdbusData0)
// void spanConversation(int iec104DataShMId, union modbus_dataType_union *mdbusData, int position, int asdu, float b_yintercept, float slope, int dtype)
{
    int doublePointvalue = 0, points = 0;
    modbusDatatypeUnion iec104Data;

    if (mappingDetails->address_type == 1)
    {
        points = mappingDetails->points;
    }

    if (mappingDetails->asdu >= 1 && mappingDetails->asdu <= 3) // SINGLE POINT
    {
        updateValueToShareMemory(iec104ObjectAddress, mdbusData1, position, TYPE_BINARY, points);
    }
    else if (mappingDetails->asdu >= 4 && mappingDetails->asdu <= 6) // DOUBLE POINT
    {
        iec104Data.uc = getDoublePointValue(mdbusData0->uc, mdbusData1->uc);
        updateValueToShareMemory(iec104ObjectAddress, &iec104Data, position, TYPE_BINARY, points);
    }
    else if (mappingDetails->asdu >= 7 && mappingDetails->asdu <= 9) // MEASURED SCALED
    {
        iec104Data.big_data_signed = (mappingDetails->slope * mdbusData1->big_data_signed) + mappingDetails->b_yintercept;
        updateValueToShareMemory(iec104ObjectAddress, &iec104Data, position, TYPE_SIGN_INT16, points);
    }
    else if (mappingDetails->asdu >= 10 && mappingDetails->asdu <= 12) /// FLOAT
    {
        iec104Data.f = (mappingDetails->slope * mdbusData1->f) + mappingDetails->b_yintercept;
        // printf("\nIn spanconversation, original : %f , span value : %f , slope : %f , b_yintercept : %f\n", mdbusData1->f, iec104Data.f, mappingDetails->slope, mappingDetails->b_yintercept);
        updateValueToShareMemory(iec104ObjectAddress, &iec104Data, position, TYPE_FLOAT, points);
    }
    else if (mappingDetails->asdu >= 13 && mappingDetails->asdu <= 15) // MEASURED NORMALIZED POINT
    {
        iec104Data.f = (mappingDetails->slope * mdbusData1->f) + mappingDetails->b_yintercept;
        updateValueToShareMemory(iec104ObjectAddress, &iec104Data, position, TYPE_FLOAT, points);
    }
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
    fsql = popen("sqlite3 /var/www/html/iec104/db/iec104 \'select COUNT(DISTINCT m_tcp.ip) from modbus_str m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.connection_type = 2\';", "r");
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
    sprintf(strCountCommand, "sqlite3 /var/www/html/iec104/db/iec104 \'select COUNT(*) from modbus_str m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.connection_type = 2 AND m_tcp.ip = \"%s\"\';", ip);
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
    sprintf(strCountCommand, "sqlite3 /var/www/html/iec104/db/iec104 \'SELECT COUNT(*) FROM modbus_str m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid INNER JOIN map ON m_str.rowid = map.device WHERE m_str.connection_type = 2 AND m_tcp.ip = \"%s\"\';", ip);
    // printf("\nCommand : %s", strCountCommand);
    fsql = popen(strCountCommand, "r");
    fscanf(fsql, "%d", &count);
    pclose(fsql);
    printf("\n Total Mapping Strings : %d", count);

    return count;
}

/**
 * @brief Sets all mapped modbus address or bit no mapped
 * with respect to iec104 address in given struct.
 * This struct consists rowid, mapid and other required mapping information.
 * @param mappingDetail struct containing all mapping details whose unstructured iec14 mapping is to be set
 */
void setUnstructuredMappingDetails(mapDetailsStruct *mappingDetail)
{
    FILE *fsql;
    int i = 0, count = 0, rowid, modbus_addr, bit_no, mapid = mappingDetail->mapid, object_address, points;
    char command[220] = {0}, res[50] = {0};

    /* If ASDU type is double point then total rows will be 2X of points */
    if (mappingDetail->asdu >= 4 && mappingDetail->asdu <= 6)
    {
        points = mappingDetail->points * 2;
    }

    /* Declaring unstructured array list with size equal to points */
    int modbusAddrList[points], objectAddressList[points];
    unsigned char bitNoList[points];

    /* Getting unstructured rows of modbus to iec104 object address mapping for given mapid */
    sprintf(command, "sqlite3 /var/www/html/iec104/db/iec104 \'SELECT modbus_addr,bit_no,object_address FROM modbus_iec104_map as mod_iec WHERE mod_iec.mapid = '%d' ORDER BY mod_iec.modbus_addr, mod_iec.bit_no;\';", mapid);
    fsql = popen(command, "r");

    /* Iterating to each row for getting mapped modbus address, its bit_no and object address */
    while (fgets(res, sizeof(res), fsql) != NULL)
    {

        sscanf(res, "%d|%d|%d", &modbusAddrList[i], &bitNoList[i], &objectAddressList[i]);

        /* Creating individual shared memory block with object address as key and length is 1 */
        createIEC104ShareMemAddress(objectAddressList[i], 1, mappingDetail->asdu);
        i++;
    }

    mappingDetail->object_address = objectAddressList;
    if (mappingDetail->bit_masking == 1)
    {
        /* If bitmasking is enabled then setting bit array list only with pointer, as modbus address is already assigned while setting modbus address.  */
        mappingDetail->bit_no = bitNoList;
    }
    else
    {
        /* If not bitmasking then setting modbus array list with pointer */
        mappingDetail->modbus_mapping_addr_ptr = modbusAddrList;
    }
    // fscanf(fsql, "%d", &count);
    pclose(fsql);
}

/**
 * @brief Get the Double Point Value
 * 
 * @param point0 Bit 0 Value.
 * @param point1 Bit 1 Value
 * @return int 0 if bit-0 is 0 & bit-1 is 0 = INDETERMINATE 
 * 1 if bit-0 is 1 & bit-1 is 0 = OFF 
 * 2 if bit-0 is 0 & bit-1 is 1 = ON 
 * 3 if bit-0 is 1 & bit-1 is 1 = INDETERMINATE 
 */
int getDoublePointValue(int point0, int point1)
{
    int doublePointValue;
    if (point0 == 0 && point1 == 0)
    {
        /*  00 = INDETERMINATE */
        doublePointValue = 0;
    }
    else if (point0 == 0 && point1 == 1)
    {
        /*  10 = OFF */
        doublePointValue = 1;
    }
    else if (point0 == 1 && point1 == 0)
    {
        /*  01 = ON */
        doublePointValue = 2;
    }
    else if (point0 == 1 && point1 == 1)
    {
        /* 11 = INDETERMINATE */
        doublePointValue = 3;
    }
    return doublePointValue;
}

/**
 * @brief Set the Unmapped Modbus Address object
 * 
 * @param modbusTCPStrArr all modbus tcp string 
 * @param unmappedModbusAddressList pointer requiring address of array initialized with count same as sum of all unmapped modbus address of each rowid
 * @param mappingDetailsList mapping details pointer pointing to all mapped struct
 * @param totalUnmappedModbusAddress unmapped modbus count
 */
void setUnmappedModbusAddress(char *modbusTCPStrArr, int *unmappedModbusAddressList, mapDetailsStruct *mappingDetailsList, int totalUnmappedModbusAddress)
{
    int i = 0, modStrCtr = 0, unmappedModbusAddressCtr = 0, prevRowId = -1, modbusStartAddress = 0, modbusEndAddress = 0, currentModbusMappedAddr = -1;
    char command[200] = {0}, res[5] = {0};
    FILE *fsql, *fmapSql;

    int rowid, sid, ftype, sadd, hadd, ladd, pointsLowerByte;
    printf("\n6.3\n");
    /* Iterating through all modbus string for each rowid*/
    while (*(modbusTCPStrArr + (modStrCtr * SQLITE_RESULT_SIZE)) != '\0')
    {
        sscanf((modbusTCPStrArr + (modStrCtr * SQLITE_RESULT_SIZE)), "%d|%x|%x|%d|%x|%x|%d", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte);
        sadd--;
        /* Setting modbus start address and end address equal to adding total points to start address */
        modbusStartAddress = sadd;
        modbusEndAddress = sadd + pointsLowerByte;

        // printf("\n In setUnmappedModbusAddress, start address : %d, end address : %d ", modbusStartAddress, modbusEndAddress);

        /* Getting all mapped modbus address for given rowid */
        sprintf(command, "sqlite3 /var/www/html/iec104/db/iec104 \"SELECT modbus_addr FROM modbus_iec104_map WHERE rowid = '%d' GROUP BY modbus_addr ORDER BY modbus_addr;\"", rowid);
        // printf("\n-----====== setUnmappedModbusAddress() command : %s", command);

        fmapSql = popen(command, "r");

        for (size_t i = modbusStartAddress; i < modbusEndAddress; i++)
        {

            /* iterating to each mapped modbus address */
            while ((currentModbusMappedAddr < 1 || i > currentModbusMappedAddr) && fgets(res, sizeof(res), fmapSql) != NULL)
            {
                // printf("\n mapped addr : %s`", res);
                sscanf(res, "%d", &currentModbusMappedAddr);
            }

            // printf("\n i : %d, checkModbusaddress : %d, current mapped modbus : %d", unmappedModbusAddressCtr, i, currentModbusMappedAddr);

            /* Copying all unmapped modbus address to array which are less than currently mapped modbus address. */
            if (i != currentModbusMappedAddr)
            {
                // printf("\n --if i : %d, unmapped modbus address : %d", unmappedModbusAddressCtr, i);

                *(unmappedModbusAddressList + unmappedModbusAddressCtr) = i;
                unmappedModbusAddressCtr++;
            }
        }
        memset(command, 0, sizeof(command));
        memset(res, 0, sizeof(res));
        modStrCtr++;
        currentModbusMappedAddr = -1;
    }
}
// void setUnmappedModbusAddress(char *modbusTCPStrArr, int *unmappedModbusAddressList, mapDetailsStruct *mappingDetailsList, int totalUnmappedModbusAddress)
// {
//     int i = 0, modStrCtr = 0, unmappedModbusAddressCtr = 0, prevRowId = -1, modbusStartAddress = 0, modbusEndAddress = 0, currentModbusMappedAddr = 0;
//     char command[200] = {0}, res[5] = {0};
//     FILE *fsql, *fmapSql;

//     int rowid, sid, ftype, sadd, hadd, ladd, pointsLowerByte;

//     /* Iterating through all modbus string for each rowid*/
//     while (*(modbusTCPStrArr + (modStrCtr * 50)) != '\0')
//     {

//         sscanf((modbusTCPStrArr + (modStrCtr * 50)), "%d|%x|%x|%d|%x|%x|%d", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte);

//         /* Setting modbus start address and end address equal to adding total points to start address */
//         modbusStartAddress = sadd;
//         modbusEndAddress = sadd + pointsLowerByte;

//         /* Getting all mapped modbus address for given rowid */
//         sprintf(command, "SELECT modbus_addr FROM modbus_iec104_map WHERE rowid = '%d' GROUP BY modbus_addr ORDER BY modbus_addr;", rowid);

//         fmapSql = popen(command, "r");
//         /* iterating to each mapped modbus address */
//         while (fgets(res, sizeof(res), fmapSql) != 0)
//         {
//             sscanf(res, "%d", &currentModbusMappedAddr);
//             /* iterating through all modbus address in sequence */
//             while (modbusStartAddress != modbusEndAddress)
//             {
//                 /*  Stores all modbus address previous to current mapped address and breaks the loop if current modbus address is already mapped */
//                 if (modbusStartAddress == currentModbusMappedAddr)
//                 {
//                     break;
//                 }

//                 /* Sets current address value to the pointer pointer to array at given position */
//                 *(unmappedModbusAddressList + unmappedModbusAddressCtr) = modbusStartAddress;

//                 /* Incrementing modbus address */
//                 modbusStartAddress++;
//                 unmappedModbusAddressCtr++;
//             }

//             /* Incrementing modbus to next address in sequence as current modbus address is already mapped and new incremented will be used to compared next mapped address in sequence */
//             modbusStartAddress++;
//         }
//         memset(command, 0, sizeof(command));
//         memset(res, 0, sizeof(res));
//         modStrCtr++;
//     }
// }
