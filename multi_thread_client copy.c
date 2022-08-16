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

#pragma region datatype unions
union int_dataType_union
{
    unsigned char c[4];
    signed short int short_data_signed;
    unsigned short int short_data_unsigned;
    signed int big_data_signed;
    unsigned int big_data_unsigned;
};
union float_dataType_union
{
    unsigned char c[4];
    float f;
};

#pragma endregion

void setModbusDataUSingIPC(unsigned char readbuf[], int dtype);
void *modbusTCP(void *arg);
int getModbusStrCount();
int getStrCountByIP(char *ip);
void printResponseByte(unsigned char *buf);

int main()
{
    FILE *fp;
    int modStrCount = getModbusStrCount(), i = 0;
    pthread_t thread_id_list[modStrCount];
    int rowidArr[modStrCount], mapidArr[modStrCount];
    char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT DISTINCT m_tcp.ip FROM modbus_str as m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.connection_type = 2 ORDER BY m_str.rowid\';";

    char res[20] = {0}, ipList[modStrCount][20];

    fp = popen(command, "r");

    i = 0;
    printf("\nTotalModbus TCP Str = %d\n", modStrCount);

    while (fgets(res, sizeof(res), fp) != 0)
    {
        printf("\n Modbus Str %d = %s", i, res);
        sscanf(res, "%s", ipList[i]); //only ip
        // sscanf(res, "%d|%d", &rowidArr[i], &mapidArr[i]); //rowid|mapid
        i++;
    }

    i = 0;
    printf("Starting creating thread.\n");
    while (i < 2)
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
        printf("Creating modbus tcp thread for ip %s \n", ipList[i]);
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
    while (i < 2)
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

int getModbusStrCount()
{
    FILE *fsql;
    int count = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(DISTINCT m_tcp.ip) from modbus_str m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.connection_type = 2\';", "r");
    fscanf(fsql, "%d", &count);
    fclose(fsql);
    printf("Count : %d \n", count);
    return count;
}
int getStrCountByIP(char *ip)
{
    FILE *fsql;
    int count = 0;
    char strCountCommand[220] = {0};
    sprintf(strCountCommand, "sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from modbus_str m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.connection_type = 2 AND m_tcp.ip = \"%s\"\';", ip);
    fsql = popen(strCountCommand, "r");
    fscanf(fsql, "%d", &count);
    fclose(fsql);
    return count;
}

void *modbusTCP(void *arg)
{
    printf("\n*Inside modbus TCP*\n ");
    char data[100], ip[20] = {0};
    float slope, b_yintercept;
    int sid = 0, ftype = 0, hadd = 0, ladd = 0, pointsLowerByte = 0, pointsHigherByte = 0, dtype = 0, rowid = -1, map = 0, ab = 0, count = 0, port = 0, objAdd = 0, asdu = 0, point = 0, modStrCount = 0, i = 0, mReadFunStatus, prevRowId = -1, tcpWriteResp = 0, tcpReadRes;
    int sockfd, tempRowid, connectState;
    char command[300] = {0}, tempIP[20] = {0}, tcpStrCount;
    FILE *fp;

    int so_error;
    socklen_t socketLen;
    struct sockaddr_in serv_addr;
    socklen_t addr_size;
    struct timeval tv;
    fd_set fdset;

    unsigned char writebuf[12] = {0};
    unsigned char readbuf[255] = {0};
    unsigned char temp[50] = {0};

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
    strcpy(ip, (char *)arg);

    strcpy(tempIP, ip);
    tcpStrCount = getStrCountByIP(tempIP);
    printf("\nFor ip %s total str count is %d\n", tempIP, tcpStrCount);
    char tcpStr[tcpStrCount][100];
    tempRowid = rowid;
    printf("\n 1. IP is %s\n", ip);

    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.data_format,m_str.map,m_tcp.ip,m_tcp.port,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str INNER JOIN modbusconfig_tcp as m_tcp ON m_str.rowid = m_tcp.rowid LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 2 AND m_tcp.ip = '%s' ORDER BY m_str.rowid \";", tempIP);
    // sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.data_format,m_str.map,m_tcp.ip,m_tcp.port,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str INNER JOIN modbusconfig_tcp as m_tcp ON m_str.rowid = m_tcp.rowid LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 2 and m_str.rowid == %d\';", tempRowid); //by row id getting specific string
    // printf("\n\nCommand %s\n", command);
    // printf("In thread for ip %s\n", ip);

    fp = popen(command, "r");
    i = 0;
    while (fgets(tcpStr[i], sizeof(tcpStr[i]), fp) != 0)
    {

        // printf("\tcp str=%s", tcpStr[i]);
        sscanf(tcpStr[i], "%d|%x|%x|%x|%x|%d|%d|%d|%20[^|]|%d|%d|%d|%d|%f|%f", &rowid, &sid, &ftype, &hadd, &ladd, &pointsLowerByte, &dtype, &map, ip, &port, &objAdd, &asdu, &point, &b_yintercept, &slope);
        i++;
    }
    pclose(fp);

    printf("\nConnecting to %s:%d \n", ip, port);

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
        if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        {
            printf("\n Socket creation error \n");
            // return -1;
            pthread_exit(NULL);
        }

        do
        {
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

        } while (connectState == -1);
        printf("%s:%d is connected!. State %d \n", ip, port, connectState);

        // getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &so_error, &socketLen);

        // printf("Temp %d\n", so_error);
        // perror("Error while connecting  : ");
        // printf("%s %d\n", strerror(errno), so_error);

        while (1)
        {

            i = 0;

            while (i != tcpStrCount)
            {
                printf("tcpStr[%d] = %s", i, tcpStr[i]);
                sscanf(tcpStr[i], "%d|%x|%x|%x|%x|%d|%d|%d|%20[^|]|%d|%d|%d|%d|%f|%f", &rowid, &sid, &ftype, &hadd, &ladd, &pointsLowerByte, &dtype, &map, tempIP, &port, &objAdd, &asdu, &point, &b_yintercept, &slope);
                printf("%d|%x|%x|%x|%x|%d|%d|%d|%d|%d|%d|%f|%f|%d|%s\n", rowid, sid, ftype, hadd, ladd, pointsLowerByte, dtype, map, objAdd, asdu, point, b_yintercept, slope, port, ip);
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
                errno = 0;
                perror("Error printed by request : ");
                printf("%s\n", strerror(errno));

                // sleep(1);
                usleep(300000);
                tcpReadRes = read(sockfd, readbuf, 249);

                if (tcpReadRes == 0)
                {
                    // printf("Breaking from main send/receive while loop.\n");

                    //reconnect with tcp so breaking loop
                    break;
                }
                printf("Write Respone %d , Read Response %d\n", tcpWriteResp, tcpReadRes);

                errno = 0;
                perror("Error printed by response : ");
                printf("%s\n", strerror(errno));

                //comparing only slave id([6]) and function code[7], BUT NOT NO. OF DATABYTES
                if (readbuf[6] == writebuf[6] && readbuf[7] == writebuf[7])
                {
                    // setModbusDataUSingIPC(readbuf, dtype);
                }
                i++;

                usleep(50000); //delay between strings
                memset(readbuf, 0, sizeof(readbuf));
                memset(writebuf, 0, sizeof(writebuf));
            }
            if (tcpReadRes == 0 || tcpWriteResp == 0)
            {
                //reconnect with tcp so breaking loop
                printf("%s:%d disconnected. So breaking from outer send/receive while loop.\n", ip, port);
                close(sockfd);

                break;
            }
            sleep(1); //delay after sending all requests
        }
    }
    // } while (so_error == -1);
    close(sockfd);

    usleep(100000);
    printf("\nExiting from thread (%s)\n", ip);
    pthread_exit(NULL);
}

void setModbusDataUSingIPC(unsigned char readbuf[], int dtype)
{
    int start = 9, repeat = 0, a = 0, z = 0;
    int bin_i, bin_j, bin_f, filedatact = 0;
    unsigned char filedatabuf[300] = {0};
    unsigned char temp[50] = {0};
    union int_dataType_union u2;
    union float_dataType_union u;

    // printf("Inside setModbusDataUSingIPC");
    // printf("buf=%x\n", readbuf[0]);
    // printf("buf=%x\n", readbuf[1]);
    // printf("buf=%x\n", readbuf[2]);
    // printf("buf=%x\n", readbuf[3]);
    // printf("buf=%x\n", readbuf[4]);
    // printf("buf=%x\n", readbuf[5]);
    // printf("buf=%x\n", readbuf[6]);
    // printf("buf=%x\n", readbuf[7]);
    // printf("buf=%x\n", readbuf[8]);
    // printf("buf=%x\n", readbuf[9]);
    // printf("buf=%x\n", readbuf[10]);
    // printf("buf=%x\n", readbuf[11]);
    // printf("buf=%x\n", readbuf[12]);
    // printf("buf=%x\n", readbuf[13]);
    // printf("buf=%x\n", readbuf[14]);
    // printf("buf=%x\n", readbuf[15]);
    // printf("buf=%x\n", readbuf[16]);
    // printf("buf=%x\n", readbuf[17]);
    // printf("buf=%x\n", readbuf[18]);
    // return;
    switch (dtype)
    {
    case 1: //Binary
        printf("\nBinary\n");
        repeat = readbuf[8];
        bin_j = 0;
        for (a = 0; a < repeat; a++)
        {
            bin_f = readbuf[start];
            for (bin_i = 0, bin_j = bin_j; bin_i <= 7; bin_i++, bin_j++)
            {
                // sprintf(&bin_buf[bin_j], "%d", (bin_f >> bin_i) & 1);
                if (bin_j == 0)
                {
                    sprintf(&filedatabuf[filedatact], "%d", (bin_f >> bin_i) & 1);
                }
                else
                {
                    sprintf(&filedatabuf[filedatact], ",%d", (bin_f >> bin_i) & 1);
                    filedatact++;
                }
                filedatact++;
            }
            start++;
            printf("buf2=%s and total reg %d\n", filedatabuf, repeat);
        }

        break;
    case 2: //Signed Int16
        printf("\n Signed Int 16\n");
        repeat = readbuf[8] / 2;
        for (a = 0; a < repeat; a++)
        {
            for (z = 1; z >= 0; z--, start++)
            {
                u2.c[z] = readbuf[start];
                //printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
            }
            printf("\r\nvalue got::%d\r\n", u2.short_data_signed);
            if (a == 0)
            {
                sprintf(temp, "%d", u2.short_data_signed); //appending first value to string
                                                           // sprintf(command, "echo -n \"%d\" > /www/pages/iec104/data_text/id%d.txt", u2.short_data_signed, rowidd);
                                                           // system(command);
            }
            else
            {
                sprintf(temp, ",%d", u2.short_data_signed); //appending new values to original string
                                                            // sprintf(command, "echo -n \",%d\" >> /www/pages/iec104/data_text/id%d.txt", u2.short_data_signed, rowidd);
                                                            // system(command);
            }
            strcat(filedatabuf, temp);

            //storing generated value separated by comma value to file
        }

        break;
    case 3: //Unsigned Int16
        printf("\n Unsigned Int 16\n");
        repeat = readbuf[8] / 2;
        for (a = 0; a < repeat; a++)
        {
            for (z = 1; z >= 0; z--, start++)
            {
                u2.c[z] = readbuf[start];
                //printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
            }
            printf("\r\nvalue got::%d\r\n", u2.short_data_unsigned);
            if (a == 0)
            {
                sprintf(temp, "%d", u2.short_data_unsigned); //appending first value to string
                                                             // sprintf(command, "echo -n \"%d\" > /www/pages/iec104/data_text/id%d.txt", u2.short_data_unsigned, rowidd);
                                                             // system(command);
            }
            else
            {
                sprintf(temp, ",%d", u2.short_data_unsigned); //appending new values to original string
                                                              // sprintf(command, "echo -n \",%d\" >> /www/pages/iec104/data_text/id%d.txt", u2.short_data_unsigned, rowidd);
                                                              // system(command);
            }
            strcat(filedatabuf, temp);
        }

        break;
    case 4: //Signed Int32
        printf("\n Signed Int 32\n");
        repeat = readbuf[8] / 4;
        for (a = 0; a < repeat; a++)
        {
            for (z = 3; z >= 0; z--, start++)
            {
                u2.c[z] = readbuf[start];
                //printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
            }
            //	printf("a:%d\n", a);
            printf("\r\nvalue got::%d\r\n", u2.big_data_signed);

            if (a == 0)
            {
                sprintf(temp, "%d", u2.big_data_signed); //appending first value to string
                                                         // sprintf(command, "echo -n \"%d\" > /www/pages/iec104/data_text/id%d.txt", u2.big_data_signed, rowidd);
                                                         // system(command);
            }
            else
            {
                sprintf(temp, ",%d", u2.big_data_signed); //appending new values to original string

                // sprintf(command, "echo -n \",%d\" >> /www/pages/iec104/data_text/id%d.txt", u2.big_data_signed, rowidd);
                // system(command);
            }
            strcat(filedatabuf, temp);
        }

        break;
    case 5: //Unsigned Int32
        printf("\n Unsigned Int 32\n");

        repeat = readbuf[8] / 4;
        for (a = 0; a < repeat; a++)
        {
            for (z = 3; z >= 0; z--, start++)
            {
                u2.c[z] = readbuf[start];
                //printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
            }
            //	printf("a:%d\n", a);
            printf("\r\nvalue got::%d\r\n", u2.big_data_unsigned);
            if (a == 0)
            {
                sprintf(temp, "%d", u2.big_data_unsigned); //appending first value to string
                                                           // sprintf(command, "echo -n \"%d\" > /www/pages/iec104/data_text/id%d.txt", u2.big_data_unsigned, rowidd);
                                                           // system(command);
            }
            else
            {
                sprintf(temp, ",%d", u2.big_data_unsigned); //appending new values to original string
                                                            // sprintf(command, "echo -n \",%d\" >> /www/pages/iec104/data_text/id%d.txt", u2.big_data_unsigned, rowidd);
                                                            // system(command);
            }
            strcat(filedatabuf, temp);
        }

        break;
    case 6: //Float
        printf("\n Float Inverse\n");

        repeat = readbuf[8] / 4;
        for (a = 0; a < repeat; a++)
        {
            for (z = 3; z >= 0; z--, start++)
            {
                u.c[z] = readbuf[start];
                //printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
            }
            //	printf("a:%d\n", a);
            printf("\r\nvalue got::%f\r\n", u.f);
            if (a == 0)
            {
                sprintf(temp, "%.3f", u.f); //appending first value to string
                                            // sprintf(command, "echo -n \"%.3f\" > /www/pages/iec104/data_text/id%d.txt", u.f, rowidd);
                                            // system(command);
            }
            else
            {
                sprintf(temp, ",%.3f", u.f); //appending new values to original string
                                             // sprintf(command, "echo -n \",%.3f\" >> /www/pages/iec104/data_text/id%d.txt", u.f, rowidd);
                                             // system(command);
            }
            strcat(filedatabuf, temp);
        }

        break;
    case 7: //Float Inverse
        printf("\n Float Inverse\n");

        repeat = readbuf[8] / 4;
        printf("case 7\n");
        for (a = 0; a < repeat; a++)
        {
            for (z = 1; z >= 0; z--, start++)
            {
                u.c[z] = readbuf[start];
            }
            for (z = 3; z >= 2; z--, start++)
            {
                u.c[z] = readbuf[start];
            }
            //	printf("a:%d\n", a);
            printf("\r\nvalue got::%f\r\n", u.f);
            if (a == 0)
            {

                sprintf(temp, "%.3f", u.f); //appending first value to string

                // sprintf(command, "echo -n \"%.3f\" > /www/pages/iec104/data_text/id%d.txt", u.f, rowidd);
                // system(command);
            }
            else
            {
                sprintf(temp, ",%.3f", u.f); //appending new values to original string

                // sprintf(command, "echo -n \",%.3f\" >> /www/pages/iec104/data_text/id%d.txt", u.f, rowidd);
                // system(command);
            }
            strcat(filedatabuf, temp);
        }

        // sprintf(command,"/home/root/spamconversatio %d %d %d %d &",rowidd,map,llimit,ulimit);
        // system(command);
        break;
    default:
        printf("dont know what to do\n");
        break;
    }
}
void printResponseByte(unsigned char *buf)
{
    printf("\nReceived Byte");
    for (int i = 0; *buf != '\0'; i++)
    {
        printf("%x", *buf);
        buf++;
    }
    printf("\n");
}