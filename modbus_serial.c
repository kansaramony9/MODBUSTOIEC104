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
#include <termios.h> /* POSIX terminal control definitions */

#define MODBUS_SHMEM_START_ADDR 70000 /* Modbus start address */
#define NT_SHMEM_START_ADDR 80000     /* NT flag start address */

#pragma region datatype unions
union modbus_dataType_union
{
    unsigned char c[4];
    signed short int short_data_signed;
    unsigned short int short_data_unsigned;
    signed int big_data_signed;
    unsigned int big_data_unsigned;
    float f;
    unsigned char uc;
};
union float_dataType_union
{
    unsigned char c[4];
};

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

int fd;

#pragma region function declarations
void setModbusDataUSingIPC(unsigned char *readbuf, int dtype, int modbusDataShMId, int iec104DataShMId, int ntFlagShMId, int map, int asdu, float b_yintercept, float slope);
int open_port();
void modbusSerial(char *arg);
// void *modbusSerial(void *arg);
int getModbusStrCount();
int getStrCountByIP(char *ip);
void printResponseByte(unsigned char *buf);
int createModbusShareMemAddress(int rowid, int len, int dtype);
int createIEC104ShareMemAddress(int addr, int len, int dtype);
int createNTFlagShareMemAddress(int map);
void spanConversation(int iec104DataShMId, union modbus_dataType_union *mdbusData, int position, int asdu, float b_yintercept, float slope, int dtype);
int resetNTFlagList(int *idListPtr, int len);
int updateValueToShareMemory(int shmid, union modbus_dataType_union *val, int position, int dtype);
#pragma endregion

int main()
{
    FILE *fp;
    int modStrCount = getModbusStrCount(), i = 0;
    pthread_t thread_id_list[modStrCount];
    int rowidArr[modStrCount], mapidArr[modStrCount];
    // char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT DISTINCT m_tcp.ip FROM modbus_str as m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.connection_type = 2 ORDER BY m_str.rowid\';";
    char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.crc_H,m_str.crc_L,m_str.data_format,m_str.map,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 1 \';";

    char res[20] = {0}, modbusStr[modStrCount][50];

    fp = popen(command, "r");

    i = 0;

    printf("\nTotalModbus TCP Str = %d\n", modStrCount);

    while (i < modStrCount)
    {
        fgets(modbusStr[i], sizeof(modbusStr[i]), fp);
        printf("modbusStr %d = %s", i, modbusStr[i]);
        i++;
    }
    pclose(fp);

    /*Connecting to serial port*/
    open_port();

    while (1)
    {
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
            printf("Str %d = %s", i, modbusStr[i]);
            // printf("Creating modbus tcp thread for ip %s \n", modbusStr[i]);
            modbusSerial(modbusStr[i]);
            // if (pthread_create(&thread_id_list[i], NULL, modbusSerial, &modbusStr[i]) != 0)
            // {
            //     printf("Failed to create thread for ip %s\n", modbusStr[i]);
            // }
            // printf("Modbus TCP thread created for ip %s \n", modbusStr[i]);
            i++;
            // usleep(10000);
        }
        sleep(1);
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

    close(fd); /* Closing serial port */

    printf("\nExiting from main function. ");
    return 0;
}

int getModbusStrCount()
{
    FILE *fsql;
    int count = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from modbus_str where connection_type = 1 \';", "r");
    fscanf(fsql, "%d", &count);
    fclose(fsql);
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

int open_port()
{
    int Baud_Rate, BAUD;
    int DATABITS, Data_Bits;
    int STOPBITS, Stop_Bits;
    int PARITYON, PARITY, Parity;
    unsigned char portPath[200] = {0};
    char port[50] = {0};
    FILE *fp = popen("sqlite3 /www/pages/iec104/db/iec104 \' select baudrate,databits,stopbits,parity,serial_port from modbusconfig_rtu\';", "r");
    fscanf(fp, "%d|%d|%d|%d|%s", &Baud_Rate, &Data_Bits, &Stop_Bits, &Parity, port);
    fclose(fp);
    printf("Connecting to serial port %s\n", port);

    sprintf(portPath, "/dev/%s", port);
    fd = open(portPath, O_RDWR | O_NOCTTY | O_EXCL);
    //fd = open("/dev/ttyLP3", O_RDWR | O_NOCTTY | O_EXCL);
    printf("Opening port %s\n", portPath);
    if (fd == -1)
    {
        perror("Cannot open \n");
    }
    else
        printf("Port Opened.\n");
    fcntl(fd, F_SETFL, 0);
    struct termios options;
    //tcgetattr(fd, &options);
    memset(&options, 0, sizeof(struct termios));

    switch (Baud_Rate)
    {

    case 38400:
        BAUD = B38400;
        break;
    case 19200:
        BAUD = B19200;
        break;
    case 9600:
        BAUD = B9600;
        break;
    case 4800:
        BAUD = B4800;
        break;
    case 2400:
        BAUD = B2400;
        break;
    case 1800:
        BAUD = B1800;
        break;
    case 1200:
        BAUD = B1200;
        break;
    case 600:
        BAUD = B600;
        break;
    case 300:
        BAUD = B300;
        break;
    case 200:
        BAUD = B200;
        break;
    case 150:
        BAUD = B150;
        break;
    case 134:
        BAUD = B134;
        break;
    case 110:
        BAUD = B110;
        break;
    case 75:
        BAUD = B75;
        break;
    case 50:
        BAUD = B50;
        break;
    default:
        BAUD = B9600;
    }

    switch (Data_Bits)
    {
    case 8:
    default:
        DATABITS = CS8;
        break;
    case 7:
        DATABITS = CS7;
        break;
    case 6:
        DATABITS = CS6;
        break;
    case 5:
        DATABITS = CS5;
        break;
    }

    switch (Stop_Bits)
    {
    case 1:
    default:
        STOPBITS = 0;
        break;
    case 2:
        STOPBITS = CSTOPB;
        break;
    }

    printf("\nPARITY = %d, PARENB = %d, PARITYON = %d\n", PARITY, PARENB, PARITYON);
    cfsetispeed(&options, BAUD);
    cfsetospeed(&options, BAUD);
    switch (Parity)
    {
    case 0:
    default: //none
        printf("\n* NONE *");
        options.c_cflag &= ~PARENB;
        break;
    case 1: //odd
        printf("\n* ODD *");

        options.c_cflag |= (PARODD | PARENB);
        printf("\nPARITY ODD VALUE = %d\n", PARODD);
        break;
    case 2: //even
        printf("\n* EVEN *");
        options.c_cflag |= PARENB;
        options.c_cflag &= ~PARODD;
        PARITY = 0;
        break;
    }
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;
    options.c_cflag &= ~CSTOPB;
    // options.c_cflag &= ~PARENB;
    options.c_iflag &= ICANON | ECHO | ECHOE | ISIG; /* Non Cannonical mode */
    options.c_iflag &= ~INPCK;
    options.c_iflag &= ~(IXON | IXOFF | IXANY);
    options.c_cc[VMIN] = 0;
    options.c_cc[VTIME] = 10;
    //options.c_cflag |= BAUD | DATABITS | STOPBITS | PARITYON | PARITY | CLOCA| CREAD;
    options.c_iflag |= IGNBRK; /* Disable XON/XOFF flow control both i/p and o/p */
    if (tcsetattr(fd, TCSANOW, &options) < 0)
    {
        return -1;
    }

    return fd;
}

void modbusSerial(char *arg)
// void *modbusSerial(void *arg)
{
    printf("\n*Inside modbus Serial*\n ");
    char data[100], modbusStr[50] = {0}, tempStr[50] = {0};
    float slope, b_yintercept;
    int sid = 0, ftype = 0, hadd = 0, ladd = 0, crc1 = 0, crc2 = 0, pointsLowerByte = 0, pointsHigherByte = 0, dtype = 0, rowid = -1, map = 0, ab = 0, count = 0, port = 0, objAdd = 0, asdu = 0, point = 0, modStrCount = 0, i = 0, mReadFunStatus, prevRowId = -1, tcpWriteResp = 0, tcpReadRes;
    int sockfd, tempRowid, connectState;
    char command[300] = {0}, tcpStrCount;
    FILE *fp;

    // strcpy(modbusStr, (char *)arg);
    strcpy(modbusStr, (char *)arg);
    strcpy(tempStr, modbusStr);

    /*Shared Memory IPC declaration*/
    // tcpStrCount = getStrCountByIP(tempIP);
    int mdbusSHMId = 0, iec104SHMId, ntFlagSHMId;
    // int modbusSHMIdList[tcpStrCount], iec104SHMIdList[tcpStrCount], ntSHMIdList[tcpStrCount];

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

    // char tcpStr[tcpStrCount][100];
    // tempRowid = rowid;
    printf("\n String is %s\n", modbusStr);

    // sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.data_format,m_str.map,m_tcp.ip,m_tcp.port,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str INNER JOIN modbusconfig_tcp as m_tcp ON m_str.rowid = m_tcp.rowid LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 2 AND m_tcp.ip = '%s' ORDER BY m_str.rowid \";", tempIP);
    // sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.data_format,m_str.map,m_tcp.ip,m_tcp.port,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str INNER JOIN modbusconfig_tcp as m_tcp ON m_str.rowid = m_tcp.rowid LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 2 and m_str.rowid == %d\';", tempRowid); //by row id getting specific string
    // printf("\n\nCommand %s\n", command);
    // printf("In thread for ip %s\n", ip);

    // fp = popen(command, "r");
    // i = 0;
    // while (fgets(tcpStr[i], sizeof(tcpStr[i]), fp) != 0)
    // {

    // printf("\tcp str=%s", tcpStr[i]);
    // sscanf(tcpStr[i], "%d|%x|%x|%x|%x|%d|%d|%d|%20[^|]|%d|%d|%d|%d|%f|%f", &rowid, &sid, &ftype, &hadd, &ladd, &pointsLowerByte, &dtype, &map, ip, &port, &objAdd, &asdu, &point, &b_yintercept, &slope);

    // /*initializing shared memory pointers*/
    // mdbusSHMId[i] = createModbusShareMemAddress(rowid, pointsLowerByte, dtype);
    // if (map != 0)
    // {
    //     iec104SHMIdList[i] = createIEC104ShareMemAddress(objAdd, pointsLowerByte, dtype);
    //     ntSHMIdList[i] = createNTFlagShareMemAddress(map);
    // }

    // printf("\n i = %d, Rowid = %d, modbus SHM = %d, Object Address = %d, iec104 SHM = %d, mapid = %d, ntflag SHM = %d\n", i, rowid, modbusSHMIdList[i], objAdd, iec104SHMIdList[i], map, ntSHMIdList[i]);

    //     i++;
    // }
    // pclose(fp);

    sscanf(modbusStr, "%d|%x|%x|%x|%x|%d|%x|%x|%d|%d|%d|%d|%d|%f|%f", &rowid, &sid, &ftype, &hadd, &ladd, &pointsLowerByte, &crc1, &crc2, &dtype, &map, &objAdd, &asdu, &point, &b_yintercept, &slope);

    /*initializing shared memory pointers*/
    mdbusSHMId = createModbusShareMemAddress(rowid, pointsLowerByte, dtype);
    if (map != 0)
    {
        iec104SHMId = createIEC104ShareMemAddress(objAdd, pointsLowerByte, dtype);
        ntFlagSHMId = createNTFlagShareMemAddress(map);
    }

    //setting all flag to 1;

    // resetNTFlagList(&ntFlagSHMId, 1);

    // do
    // {
    // errno = 0;
    // while (1)
    // {

    // do
    // {

    // /**
    //  * @brief returns -1 if not connected.
    //  *
    //  */
    // connectState = connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    // if (select(sockfd + 1, NULL, &fdset, NULL, &tv) == 1)
    // {

    //     socketLen = sizeof so_error;

    //     getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &so_error, &socketLen);
    //     temp11 = so_error;
    //     printf("%s:%d is open so trying again for %d times . Socket error %d \n", ip, port, j++, so_error);
    //     // if (so_error != 0)
    //     // {
    //     //     printf("%s:%d is open so trying again for %d times . Socket error %d \n", ip, port, j++, so_error);
    //     //     // close(sockfd);
    //     //     continue;
    //     // }
    // }

    // printf("%s:%d is disconnected. State %d \n", ip, port, connectState);
    // sleep(1);

    // } while (connectState == -1); //tries until connection is not established i.e. until connect() does not return 0

    // perror("Error while connecting  : ");
    // printf("%s %d\n", strerror(errno), so_error);

    /*Send/Received modbus over tcp*/
    // while (1)
    // {

    //     i = 0;

    //     while (i != tcpStrCount)
    //     {
    // printf("tcpStr[%d] = %s", i, tcpStr[i]);
    // sscanf(tcpStr[i], "%d|%x|%x|%x|%x|%d|%d|%d|%20[^|]|%d|%d|%d|%d|%f|%f", &rowid, &sid, &ftype, &hadd, &ladd, &pointsLowerByte, &dtype, &map, tempIP, &port, &objAdd, &asdu, &point, &b_yintercept, &slope);
    // printf("%d|%x|%x|%x|%x|%d|%d|%d|%d|%d|%d|%f|%f|%d|%s\n", rowid, sid, ftype, hadd, ladd, pointsLowerByte, dtype, map, objAdd, asdu, point, b_yintercept, slope, port, ip);
    // perror("Error printed by perror");
    // printf("%s\n", strerror(errno));

    writebuf[0] = sid;
    writebuf[1] = ftype;
    writebuf[2] = hadd;
    writebuf[3] = ladd;
    writebuf[4] = pointsHigherByte;
    writebuf[5] = pointsLowerByte;
    writebuf[6] = crc1;
    writebuf[7] = crc2;

    // getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &so_error, &socketLen);
    // printf("Socket Error :: %d\n", so_error);

    tcpWriteResp = write(fd, writebuf, 8);
    printf("Write Respone %d \n", tcpWriteResp);

    // errno = 0;
    // perror("Error printed by request : ");
    // printf("%s\n", strerror(errno));

    // sleep(1);
    usleep(50000);
    tcpReadRes = read(fd, readbuf, 249);
    printf(" Read Response %d\n", tcpReadRes);
    // printf("%x %x %x", readbuf[0], readbuf[1], readbuf[2]);
    // printf("\n isequal =  %d \n", tcpReadRes == 9);
    // if ((tcpReadRes == 9 && readbuf[2] == 0xb) || tcpReadRes <= 0 || tcpWriteResp <= 0)
    // {
    //     // printf("Breaking from main send/receive while loop.\n");

    //     //reconnect with tcp so breaking loop
    //     break;
    // }

    // errno = 0;
    // perror("Error printed by response : ");
    // printf("%s\n", strerror(errno));

    //comparing only slave id([0]) and function code[1], BUT NOT NO. OF DATABYTES
    if (readbuf[0] == writebuf[0] && readbuf[1] == writebuf[1])
    {
        setModbusDataUSingIPC(readbuf, dtype, mdbusSHMId, iec104SHMId, ntFlagSHMId, map, asdu, b_yintercept, slope);
    }
    else
    {
        if (map != 0)
        {
            union modbus_dataType_union u2;
            u2.short_data_signed = 1;
            updateValueToShareMemory(ntFlagSHMId, &u2, 0, TYPE_SIGN_INT16);
        }
    }
    // i++;

    objAdd = 0;
    asdu = 0;
    point = 0;
    b_yintercept = 0;
    slope = 0;
    usleep(100000); //delay between strings
    memset(readbuf, 0, sizeof(readbuf));
    memset(writebuf, 0, sizeof(writebuf));
    // }

    if ((tcpReadRes == 3 && readbuf[2] == 0xb) || tcpReadRes <= 0 || tcpWriteResp <= 0)
    {
        //reconnect with tcp so breaking loop
        // printf("%s:%d disconnected. So breaking from outer send/receive while loop.\n", ip, port);
        // close(sockfd);

        // break;
    }
    // sleep(1); //delay after sending all requests
    // }
    // }
    // } while (so_error == -1);
    // close(fd);

    // usleep(100000);
    // printf("\nExiting from thread rowid (%d)\n", rowid);
    // pthread_exit(NULL);
}

void setModbusDataUSingIPC(unsigned char *readbuf, int dtype, int modbusDataShMId, int iec104DataShMId, int ntFlagShMId, int map, int asdu, float b_yintercept, float slope)
{
    int start = 3, repeat = 0, a = 0, z = 0;
    int bin_i, bin_j, bin_f, dbCnt = 0;
    unsigned char temp[50] = {0};
    union modbus_dataType_union u2;

    // printf("Inside setModbusDataUSingIPC");
    // printf("buf=%x\n", readbuf[0]);
    // printf("buf=%x\n", readbuf[1]);
    // printf("buf=%x\n", readbuf[2]);
    // printf("buf=%x\n", readbuf[3]);
    // printf("buf=%x\n", readbuf[4]);
    // printf("buf=%x\n", readbuf[5]);
    // printf("buf=%x\n", readbuf[6]);
    // printf("buf=%x\n", readbuf[7]);
    // printf("buf=%x\n", readbuf[2]);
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

    case TYPE_BINARY: //Binary
        printf("\nBinary\n");
        repeat = readbuf[2];
        bin_j = 0;
        unsigned char p1, p2;
        for (a = 0; a < repeat; a++)
        {
            bin_f = readbuf[start];
            for (bin_i = 0, bin_j = bin_j; bin_i <= 7; bin_i++, bin_j++)
            {
                // sprintf(&bin_buf[bin_j], "%d", (bin_f >> bin_i) & 1);
                u2.uc = (bin_f >> bin_i) & 1;

                /* Writing modbus value to modbus shared memory*/
                updateValueToShareMemory(modbusDataShMId, &u2, a, dtype);

                /* Double point iec104 setting value */

                if (map != 0)
                {
                    if ((asdu >= 4 && asdu <= 6))
                    {
                        if ((bin_i % 2 != 0))
                        {
                            p2 = (bin_f >> bin_i) & 1;
                            if (p1 == 0 && p2 == 0)
                            {
                                u2.uc = 0;
                            }
                            else if (p1 == 0 && p2 == 1)
                            {
                                u2.uc = 1;
                            }
                            else if (p1 == 1 && p2 == 0)
                            {
                                u2.uc = 2;
                            }
                            else if (p1 == 1 && p2 == 1)
                            {
                                u2.uc = 3;
                            }

                            spanConversation(iec104DataShMId, &u2, dbCnt, asdu, b_yintercept, slope, dtype);
                            dbCnt++;
                            continue;
                        }
                        p1 = (bin_f >> bin_i) & 1;
                    }
                    else
                    {
                        /* Writing value to iec104 shared memory for SINGLE POINT*/
                        spanConversation(iec104DataShMId, &u2, bin_j, asdu, b_yintercept, slope, dtype);
                    }
                }
            }
            start++;
        }

        break;
    case TYPE_SIGN_INT16: //Signed Int16
        printf("\n Signed Int 16\n");
        repeat = readbuf[2] / 2;
        for (a = 0; a < repeat; a++)
        {
            for (z = 1; z >= 0; z--, start++)
            {
                u2.c[z] = readbuf[start];
                //printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
            }
            printf("\r\nvalue got %d::%d\r\n", a + 1, u2.short_data_signed);

            /* Writing modbus value to modbus shared memory*/
            updateValueToShareMemory(modbusDataShMId, &u2, a, TYPE_SIGN_INT16);

            /* Converting modbus to iec104 value after spanning and writing to iec104 shared memory */
            if (map != 0)
            {

                /* Converting int to float for union. Note, here it does not convert int to float */
                if (asdu >= 10 && asdu <= 15)
                {
                    printf("\n  Before value : %d", u2.short_data_signed);
                    u2.f = (float)u2.short_data_signed;
                    printf("\n  after value : %f", u2.f);
                }
                spanConversation(iec104DataShMId, &u2, a, asdu, b_yintercept, slope, dtype);
            }
        }
        break;
    case TYPE_UNSIGN_INT16: //Unsigned Int16
        printf("\n Unsigned Int 16\n");
        repeat = readbuf[2] / 2;
        for (a = 0; a < repeat; a++)
        {
            for (z = 1; z >= 0; z--, start++)
            {
                u2.c[z] = readbuf[start];
                //printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
            }
            printf("\r\nvalue got %d ::%d\r\n", a + 1, u2.short_data_unsigned);

            /* Writing modbus value to modbus shared memory*/
            updateValueToShareMemory(modbusDataShMId, &u2, a, TYPE_UNSIGN_INT16);

            /* Converting modbus to iec104 value after spanning and writing to iec104 shared memory */
            if (map != 0)
            {
                /* Converting int to float for union. Note, here it does not convert int to float */
                if (asdu >= 10 && asdu <= 15)
                {
                    u2.f = (float)u2.short_data_unsigned;
                }
                spanConversation(iec104DataShMId, &u2, a, asdu, b_yintercept, slope, dtype);
            }
        }

        break;
    case TYPE_SIGN_INT32: //Signed Int32
        printf("\n Signed Int 32\n");
        repeat = readbuf[2] / 4;
        for (a = 0; a < repeat; a++)
        {
            for (z = 3; z >= 0; z--, start++)
            {
                u2.c[z] = readbuf[start];
                //printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
            }
            //	printf("a:%d\n", a);
            printf("\r\nvalue got %d::%d\r\n", a + 1, u2.big_data_signed);

            /* Writing modbus value to modbus shared memory*/
            updateValueToShareMemory(modbusDataShMId, &u2, a, TYPE_SIGN_INT32);

            /* Converting modbus to iec104 value after spanning and writing to iec104 shared memory */
            if (map != 0)
            {
                /* Converting int to float for union. Note, here it does not convert int to float */

                if (asdu >= 10 && asdu <= 15)
                {
                    u2.f = (float)u2.big_data_signed;
                }
                spanConversation(iec104DataShMId, &u2, a, asdu, b_yintercept, slope, dtype);
            }
        }

        break;
    case TYPE_UNSIGN_INT32: //Unsigned Int32
        printf("\n Unsigned Int 32\n");

        repeat = readbuf[2] / 4;
        for (a = 0; a < repeat; a++)
        {
            for (z = 3; z >= 0; z--, start++)
            {
                u2.c[z] = readbuf[start];
                //printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
            }
            //	printf("a:%d\n", a);
            printf("\r\nvalue got %d::%d\r\n", a + 1, u2.big_data_unsigned);

            /* Writing modbus value to modbus shared memory*/
            updateValueToShareMemory(modbusDataShMId, &u2, a, TYPE_SIGN_INT32);

            /* Converting modbus to iec104 value after spanning and writing to iec104 shared memory */
            if (map != 0)
            {
                if (asdu >= 10 && asdu <= 15)
                {
                    u2.f = (float)u2.big_data_unsigned;
                }
                spanConversation(iec104DataShMId, &u2, a, asdu, b_yintercept, slope, dtype);
            }
        }

        break;
    case TYPE_FLOAT: //Float
        printf("\n Float \n");

        repeat = readbuf[2] / 4;
        for (a = 0; a < repeat; a++)
        {
            for (z = 3; z >= 0; z--, start++)
            {
                u2.c[z] = readbuf[start];
                //printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
            }
            //	printf("a:%d\n", a);
            printf("\r\nvalue got %d::%f\r\n", a + 1, u2.f);
            /* Writing modbus value to modbus shared memory*/
            updateValueToShareMemory(modbusDataShMId, &u2, a, TYPE_FLOAT);

            /* Converting modbus to iec104 value after spanning and writing to iec104 shared memory */
            if (map != 0)
            {
                spanConversation(iec104DataShMId, &u2, a, asdu, b_yintercept, slope, dtype);
            }
        }

        break;
    case TYPE_FLOAT_INVERSE: //Float Inverse
        printf("\n Float Inverse\n");

        repeat = readbuf[2] / 4;
        printf("case TYPE_FLOAT_INVERSE\n");
        for (a = 0; a < repeat; a++)
        {
            for (z = 1; z >= 0; z--, start++)
            {
                u2.c[z] = readbuf[start];
            }
            for (z = 3; z >= 2; z--, start++)
            {
                u2.c[z] = readbuf[start];
            }
            //	printf("a:%d\n", a);
            printf("\r\nvalue got %d ::%f\r\n", a + 1, u2.f);
            /* Writing modbus value to modbus shared memory*/
            updateValueToShareMemory(modbusDataShMId, &u2, a, TYPE_FLOAT);

            /* Converting modbus to iec104 value after spanning and writing to iec104 shared memory */
            if (map != 0)
            {
                spanConversation(iec104DataShMId, &u2, a, asdu, b_yintercept, slope, dtype);
            }
        }

        break;
    default:
        printf("No matching data format found!\n");
        break;
    }
    /* Updating nt flag to shared memory */
    if (map != 0)
    {
        printf("\n Updating nt flag to 1.");
        u2.short_data_signed = 0;
        updateValueToShareMemory(ntFlagShMId, &u2, 0, TYPE_BINARY);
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

int createIEC104ShareMemAddress(int addr, int len, int dtype)
{
    char keyName[20] = {0};
    int key, shmid;
    sprintf(keyName, "iec104_%d", addr);

    // key = ftok(keyName, 34);
    key = addr;

    /*For binary required byte is 1 else for other datatypes using 4 bytes*/

    if (dtype == 1)
    {
        shmid = shmget(key, sizeof(unsigned char) * len, 0666 | IPC_CREAT);
    }
    else
    {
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

int updateValueToShareMemory(int shmid, union modbus_dataType_union *val, int position, int dtype)
{
    void *ptr;

    ptr = shmat(shmid, NULL, 0);

    switch (dtype)
    {
    case TYPE_BINARY: //Binary
        *((unsigned char *)ptr + position) = val->uc;
        // return (unsigned char *)shmat(shmid, NULL, 0);
        break;
    case TYPE_SIGN_INT16: //Signed Int16
        *((short int *)ptr + position) = val->short_data_signed;

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_UNSIGN_INT16: //Unsigned Int16
        *((unsigned short int *)ptr + position) = val->short_data_unsigned;

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_SIGN_INT32: //Signed Int32
        *((int *)ptr + position) = val->big_data_signed;

        // return shmat(shmid, NULL, 0);

        break;
    case TYPE_UNSIGN_INT32: //Unsigned Int32
        *((unsigned int *)ptr + position) = val->big_data_unsigned;

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_FLOAT: //Float
        *((float *)ptr + position) = val->f;

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_FLOAT_INVERSE: //Float Inverse
        *((float *)ptr + position) = val->f;

        // return shmat(shmid, NULL, 0);
        break;
    default:
        *((int *)ptr + position) = val->big_data_signed;
        // return (int *)shmat(shmid, NULL, 0);
        break;
    }
    shmdt(ptr);
}

void spanConversation(int iec104DataShMId, union modbus_dataType_union *mdbusData, int position, int asdu, float b_yintercept, float slope, int dtype)
{
    union modbus_dataType_union iec104Data;
    if (asdu >= 1 && asdu <= 3) //SINGLE POINT
    {
        updateValueToShareMemory(iec104DataShMId, mdbusData, position, TYPE_BINARY);
    }
    else if (asdu >= 4 && asdu <= 6) //DOUBLE POINT
    {
        updateValueToShareMemory(iec104DataShMId, mdbusData, position, TYPE_BINARY);
    }
    else if (asdu >= 7 && asdu <= 9) //MEASURED SCALED
    {
        iec104Data.big_data_signed = (slope * mdbusData->big_data_signed) + b_yintercept;
        updateValueToShareMemory(iec104DataShMId, &iec104Data, position, TYPE_SIGN_INT16);
    }
    else if (asdu >= 10 && asdu <= 12) ///FLOAT
    {
        iec104Data.f = (slope * mdbusData->f) + b_yintercept;
        printf("\nIn spanconversation, original : %f , span value : %f , slope : %f , b_yintercept : %f\n", mdbusData->f, iec104Data.f, slope, b_yintercept);
        updateValueToShareMemory(iec104DataShMId, &iec104Data, position, TYPE_FLOAT);
    }
    else if (asdu >= 13 && asdu <= 15) //MEASURED NORMALIZED POINT
    {
        iec104Data.f = (slope * mdbusData->f) + b_yintercept;
        updateValueToShareMemory(iec104DataShMId, &iec104Data, position, TYPE_FLOAT);
    }
}
