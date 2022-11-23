#include <stdio.h> /* Standard input/output definitions */
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>  /* String function definitions */
#include <unistd.h>  /* UNIX standard function definitions */
#include <fcntl.h>   /* File control definitions */
#include <errno.h>   /* Error number definitions */
#include <termios.h> /* POSIX terminal control definitions */
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
union
{
    unsigned char c[4];
    signed short int short_data_signed;
    unsigned short int short_data_unsigned;
    signed int big_data_signed;
    unsigned int big_data_unsigned;
} u2;
union
{
    unsigned char c[4];
    float f;
} u;
int Baud_Rate, BAUD;
int DATABITS, Data_Bits;
int STOPBITS, Stop_Bits;
int PARITYON, PARITY, Parity;
int fd;
int mread(int, int, int, int, int, int, int, int, int, int, int, int, int, int, float, float);
int getModbusStrCount();

void main(int argc, char *argv[])
{
    FILE *fp;
    // char data[150]={0};
    char port[100] = {0};
    float slope = 0, b_yintercept = 0;
    int sid = 0, ftype = 0, str1 = 0, str2 = 0, pt1 = 0, pt2 = 0, crc1 = 0, crc2 = 0, frm = 0, rowid = 0, map = 0, objAdd = 0, asdu = 0, point = 0, modStrCount = 0, i = 0;
    char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.crc_H,m_str.crc_L,m_str.data_format,m_str.map,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 1 \';";
    // char *command = "sqlite3 /www/pages/iec104/db/iec104 \'select rowid,sid,fun,sadd_H,sadd_L,len,crc_H,crc_L,data_format,lower_limit,upper_limit,map from modbus_str where connection_type = 1 \';";
    // fp = popen("sqlite3 /www/pages/iec104/db/iec104 \' select baudrate,databits,stopbits,parity,serial_port from modbusconfig_rtu\';" ,"r");
    // fscanf(fp, "%d|%d|%d|%d|%s", &Baud_Rate, &Data_Bits, &Stop_Bits, &Parity, port);
    // fclose(fp);
    // printf("%d %d %d %d %s\n", Baud_Rate, Data_Bits, Stop_Bits, Parity, port);
    // open_port(port);
    modStrCount = getModbusStrCount();
    printf("\nTotalModbus Serial Str = %d\n", modStrCount);
    char modbusStr[modStrCount][50];

    fp = popen(command, "r");
    while (fgets(modbusStr[i], sizeof(modbusStr[i]), fp) != 0)
    {
        printf("modbusStr=%s", modbusStr[i]);
        i++;
    }
    pclose(fp);
    // system("cp /www/pages/iec104/data_text/master1.txt /www/pages/iec104/data_text/master.txt");
    // system("/home/root/spamconversatio &");
    //  pclose(fp);
    while (1)
    {
        i = 0;
        while (i != modStrCount)
        {
            printf("===================\n\n Str %d = ", i + 1);
            sscanf(modbusStr[i], "%d|%x|%x|%x|%x|%d|%x|%x|%d|%d|%d|%d|%d|%f|%f", &rowid, &sid, &ftype, &str1, &str2, &pt1, &crc1, &crc2, &frm, &map, &objAdd, &asdu, &point, &b_yintercept, &slope);
            printf("%x|%x|%x|%x|%x|%x|%x|%x|%x|%d|%d|%d|%d|%f|%f\n", sid, ftype, str1, str2, pt1, crc1, crc2, frm, rowid, map, objAdd, asdu, point, b_yintercept, slope);
            mread(sid, ftype, str1, str2, (int)0, pt1, crc1, crc2, frm, rowid, map, objAdd, asdu, point, b_yintercept, slope);
            // memset(data, 0, sizeof(data));
            i++;
            objAdd = 0;
            asdu = 0;
            point = 0;
            b_yintercept = 0;
            slope = 0;
        }

        usleep(5000000); // 1 second
                         // usleep(300000);// 300 milliseconds
    }
}
int mread(int sid1, int fty1, int hadd, int ladd, int poit1, int poit2,
          int crc11, int crc12, int frm1, int rowidd, int map, int objAdd, int asdu, int point, float b_yintercept, float slope)
{

    int c = 0;
    int start = 0, repeat = 0, a = 0, z = 0;
    int bin_i, bin_j, bin_f;
    unsigned char command[100] = {0};
    if (true)
    {

        printf("\n MREAD map =  %d", map);
        if (map != 0)
        {
            printf("\n Entering spamconversatio");
            sprintf(command, "/home/root/spamconversatio %d %d %d %d %f %f &", rowidd, objAdd, asdu, point, b_yintercept, slope);
            system(command);
        }

        if (map != 0)
        {
            // sprintf(command, "echo -n \"0\" > /www/pages/iec104/data_text/nt%d.txt", map);
            // system(command);
        }
    }
    else
    {
        if (map != 0)
        {
            // sprintf(command, "echo -n \"1\" > /www/pages/iec104/data_text/nt%d.txt", map);
            // system(command);
        }
    }
    tcflush(fd, TCIOFLUSH);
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