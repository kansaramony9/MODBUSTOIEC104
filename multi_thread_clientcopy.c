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

int main()
{
    FILE *fp;
    int modStrCount = getModbusStrCount(), i = 0;
    pthread_t thread_id_list[modStrCount];
    int rowidArr[modStrCount], mapidArr[modStrCount];
    char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.map FROM modbus_str as m_str WHERE m_str.connection_type = 2\';";

    char res[10] = {0};

    fp = popen(command, "r");

    i = 0;
    printf("\nTotalModbus TCP Str = %d\n", modStrCount);

    while (fgets(res, sizeof(res), fp) != 0)
    {
        printf("\n Modbus Str %d = %s", i, res);
        sscanf(res, "%d|%d", &rowidArr[i], &mapidArr[i]);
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
        printf("Creating modbus tcp thread for row id %d \n", rowidArr[i]);
        if (pthread_create(&thread_id_list[i], NULL, modbusTCP, &rowidArr[i]) != 0)
        {
            printf("Failed to create thread for row id %d\n", rowidArr[i]);
        }
        printf("Modbus TCP thread created for row id %d \n", rowidArr[i]);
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
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from modbus_str m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.connection_type = 2\';", "r");
    fscanf(fsql, "%d", &count);
    fclose(fsql);
    return count;
}

void *modbusTCP(void *arg)
{
    printf("*Inside modbus TCP*\n ");
    char data[100], ip[20] = {0};
    float slope, b_yintercept;
    int sid = 0, ftype = 0, hadd = 0, ladd = 0, pointsLowerByte = 0, pointsHigherByte = 0, dtype = 0, rowid = -1, map = 0, ab = 0, count = 0, port = 0, objAdd = 0, asdu = 0, point = 0, modStrCount = 0, i = 0, mReadFunStatus, prevRowId = -1, tcpReadRes;
    int sockfd, tempRowid;
    char command[300] = {0};
    FILE *fp;

    struct sockaddr_in serv_addr;
    socklen_t addr_size;
    struct timeval tv;
    fd_set fdset;

    unsigned char writebuf[12] = {0};
    unsigned char readbuf[255] = {0};
    unsigned char temp[50] = {0};

    printf(" 1. Row id \n");
    rowid = *((int *)arg);
    tempRowid = rowid;
    printf(" 2. Row id %d\n", rowid);

    printf(" 3. Row id % d\n", rowid);
    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.data_format,m_str.map,m_tcp.ip,m_tcp.port,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str INNER JOIN modbusconfig_tcp as m_tcp ON m_str.rowid = m_tcp.rowid LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 2 and m_str.rowid == %d\';", tempRowid);
    printf("Command %s", command);
    printf(" 3. Row id %d\n", rowid);
    printf("In thread for row id %d\n", rowid);
    printf(" 4. Row id %d\n", rowid);

    fp = popen(command, "r");
    printf(" 5. Row id %d\n", rowid);
    fgets(data, sizeof(data), fp);
    printf(" 6. Row id %d\n", rowid);
    pclose(fp);
    printf(" 7. Row id %d\n", rowid);
    sscanf(data, "%d|%x|%x|%x|%x|%d|%d|%d|%20[^|]|%d|%d|%d|%d|%f|%f", &tempRowid, &sid, &ftype, &hadd, &ladd, &pointsLowerByte, &dtype, &map, ip, &port, &objAdd, &asdu, &point, &b_yintercept, &slope);
    printf(" 8. Row id %d\n", rowid);

    printf("\nConnecting to %s:%d \n", ip, port);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        printf("\n Socket creation error \n");
        // return -1;
        pthread_exit(NULL);
    }
    printf(" 9. Row id %d\n", rowid);
    printf(" 10. Row id %d\n", rowid);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, ip, &serv_addr.sin_addr) <= 0)
    {
        printf("\nInvalid address/ Address not supported \n");
        pthread_exit(NULL);
        // return -1;
    }

    fcntl(sockfd, F_SETFL, O_NONBLOCK);

    connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    FD_ZERO(&fdset);
    FD_SET(sockfd, &fdset);
    tv.tv_sec = 2;
    tv.tv_usec = 0;

    if (select(sockfd + 1, NULL, &fdset, NULL, &tv) == 1)
    {
        int so_error;
        socklen_t len = sizeof so_error;

        getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &so_error, &len);

        if (so_error == 0)
        {
            printf("%s:%d is open", ip, port);
        }
    }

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

    while (1)
    {
        write(sockfd, writebuf, 12);

        usleep(300000);
        tcpReadRes = read(sockfd, readbuf, 249);

        //comparing only slave id([6]) and function code[7], BUT NOT NO. OF DATABYTES
        if (readbuf[6] == writebuf[6] && readbuf[7] == writebuf[7])
        {
            setModbusDataUSingIPC(readbuf, dtype);
        }
        sleep(1);
    }

    close(sockfd);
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
        printf("\n Float\n");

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