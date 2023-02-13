#include <stdio.h> /* Standard input/output definitions */
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>	 /* String function definitions */
#include <unistd.h>	 /* UNIX standard function definitions */
#include <fcntl.h>	 /* File control definitions */
#include <errno.h>	 /* Error number definitions */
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
int open_port(char port[])
{
	unsigned char portPath[200] = {0};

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
void main(int argc, char *argv[])
{
	FILE *fp;
	// char data[150]={0};
	char port[100] = {0};
	float slope = 0, b_yintercept = 0;
	int sid = 0, ftype = 0, str1 = 0, str2 = 0, pt1 = 0, pt2 = 0, crc1 = 0, crc2 = 0, frm = 0, rowid = 0, map = 0, objAdd = 0, asdu = 0, point = 0, modStrCount = 0, i = 0;
	char *command = "sqlite3 /var/www/html/iec104/db/iec104 \'SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.crc_H,m_str.crc_L,m_str.data_format,m_str.map,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 1 \';";
	// char *command = "sqlite3 /var/www/html/iec104/db/iec104 \'select rowid,sid,fun,sadd_H,sadd_L,len,crc_H,crc_L,data_format,lower_limit,upper_limit,map from modbus_str where connection_type = 1 \';";
	fp = popen("sqlite3 /var/www/html/iec104/db/iec104 \' select baudrate,databits,stopbits,parity,serial_port from modbusconfig_rtu\';", "r");
	fscanf(fp, "%d|%d|%d|%d|%s", &Baud_Rate, &Data_Bits, &Stop_Bits, &Parity, port);
	fclose(fp);
	printf("%d %d %d %d %s\n", Baud_Rate, Data_Bits, Stop_Bits, Parity, port);
	open_port(port);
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
	//system("cp /var/www/html/iec104/data_text/master1.txt /var/www/html/iec104/data_text/master.txt");
	//system("/home/root/spamconversatio &");
	// pclose(fp);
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

		usleep(300000);
	}
}
int mread(int sid1, int fty1, int hadd, int ladd, int poit1, int poit2,
		  int crc11, int crc12, int frm1, int rowidd, int map, int objAdd, int asdu, int point, float b_yintercept, float slope)
{
	unsigned char writebuf[10] = {0};
	unsigned char readbuf[255] = {0};
	unsigned char bin_buf[150] = {0};
	unsigned char command[100] = {0};
	int c = 0;
	int start = 0, repeat = 0, a = 0, z = 0;
	int bin_i, bin_j, bin_f;
	printf("\n MREAD = %d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d\n", sid1, fty1, hadd, ladd, poit1, poit2, crc11, crc12, frm1, rowidd, map);
	writebuf[0] = sid1;
	writebuf[1] = fty1;
	writebuf[2] = hadd;
	writebuf[3] = ladd;
	writebuf[4] = poit1;
	writebuf[5] = poit2;
	writebuf[6] = crc11;
	writebuf[7] = crc12;
	printf("arr=%x\n", writebuf[0]);
	printf("arr=%x\n", writebuf[1]);
	printf("arr=%x\n", writebuf[2]);
	printf("arr=%x\n", writebuf[3]);
	printf("arr=%x\n", writebuf[4]);
	printf("arr=%x\n", writebuf[5]);
	printf("arr=%x\n", writebuf[6]);
	printf("arr=%x\n", writebuf[7]);
	write(fd, writebuf, 8);
	sleep(1);
	c = read(fd, readbuf, 200);
	printf("buf=%x\n", readbuf[0]);
	printf("buf=%x\n", readbuf[1]);
	printf("buf=%x\n", readbuf[2]);
	printf("buf=%x\n", readbuf[3]);
	printf("buf=%x\n", readbuf[4]);
	printf("buf=%x\n", readbuf[5]);
	printf("buf=%x\n", readbuf[6]);
	printf("buf=%x\n", readbuf[7]);
	printf("buf=%x\n", readbuf[8]);
	printf("buf=%x\n", readbuf[9]);
	printf("buf=%x\n", readbuf[10]);
	printf("buf=%x\n", readbuf[11]);
	printf("buf=%x\n", readbuf[12]);
	printf("buf=%x\n", readbuf[13]);
	printf("buf=%x\n", readbuf[14]);
	printf("buf=%x\n", readbuf[15]);
	printf("buf=%x\n", readbuf[16]);
	printf("buf=%x\n", readbuf[17]);
	printf("buf=%x\n", readbuf[18]);

	if (readbuf[0] == writebuf[0] && readbuf[1] == writebuf[1])
	{
		start = 3;
		printf("frm1=%d\n", frm1);
		switch (frm1)
		{
		case 1: //Binary
			repeat = readbuf[2];
			bin_j = 0;
			for (a = 0; a < repeat; a++)
			{
				bin_f = readbuf[start];
				for (bin_i = 0, bin_j = bin_j; bin_i <= 7; bin_i++, bin_j++)
				{
					sprintf(&bin_buf[bin_j], "%d", (bin_f >> bin_i) & 1);
				}
				start++;
				printf("buf21=%s\n", bin_buf);
			}
			for (a = 0; a < writebuf[5]; a++)
			{
				if (a == 0)
				{
					sprintf(command, "echo -n \"%c\" > /var/www/html/iec104/data_text/id%d.txt", bin_buf[a], rowidd);
					system(command);
				}
				else
				{
					sprintf(command, "echo -n \",%c\" >> /var/www/html/iec104/data_text/id%d.txt", bin_buf[a], rowidd);
					system(command);
				}
			}
			memset(bin_buf, 0, sizeof(bin_buf));
			// sprintf(command,"/home/root/spamconversatio %d %d %d %d %f %f &",rowidd,objAdd,asdu,point,b_yintercept,slope);
			// system(command);
			break;
		case 2: //Signed Int16
			repeat = readbuf[2] / 2;
			for (a = 0; a < repeat; a++)
			{
				for (z = 1; z >= 0; z--, start++)
				{
					u2.c[z] = readbuf[start];
					//printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
				}
				printf("\r\nvalue got for Case 2::%d\r\n", u2.short_data_signed);
				if (a == 0)
				{
					sprintf(command, "echo -n \"%d\" > /var/www/html/iec104/data_text/id%d.txt", u2.short_data_signed, rowidd);
					system(command);
				}
				else
				{
					sprintf(command, "echo -n \",%d\" >> /var/www/html/iec104/data_text/id%d.txt", u2.short_data_signed, rowidd);
					system(command);
				}
			}
			// sprintf(command,"/home/root/spamconversatio %d %d %d %d %f %f &",rowidd,objAdd,asdu,point,b_yintercept,slope);
			// system(command);
			break;
		case 3: //Unsigned Int16
			repeat = readbuf[2] / 2;
			for (a = 0; a < repeat; a++)
			{
				for (z = 1; z >= 0; z--, start++)
				{
					u2.c[z] = readbuf[start];
					//printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
				}
				printf("\r\nvalue got for Case 3::%d\r\n", u2.short_data_unsigned);
				if (a == 0)
				{
					sprintf(command, "echo -n \"%d\" > /var/www/html/iec104/data_text/id%d.txt", u2.short_data_unsigned, rowidd);
					system(command);
				}
				else
				{
					sprintf(command, "echo -n \",%d\" >> /var/www/html/iec104/data_text/id%d.txt", u2.short_data_unsigned, rowidd);
					system(command);
				}
			}

			// sprintf(command,"/home/root/spamconversatio %d %d %d %d %f %f &",rowidd,objAdd,asdu,point,b_yintercept,slope);
			// system(command);
			break;
		case 4: //Signed Int32
			repeat = readbuf[2] / 4;
			for (a = 0; a < repeat; a++)
			{
				for (z = 3; z >= 0; z--, start++)
				{
					u2.c[z] = readbuf[start];
					//printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
				}
				//	printf("a:%d\n", a);
				printf("\r\nvalue got for Case 4::%d\r\n", u2.big_data_signed);
				if (a == 0)
				{
					sprintf(command, "echo -n \"%d\" > /var/www/html/iec104/data_text/id%d.txt", u2.big_data_signed, rowidd);
					system(command);
				}
				else
				{
					sprintf(command, "echo -n \",%d\" >> /var/www/html/iec104/data_text/id%d.txt", u2.big_data_signed, rowidd);
					system(command);
				}
			}

			// sprintf(command,"/home/root/spamconversatio %d %d %d %d %f %f &",rowidd,objAdd,asdu,point,b_yintercept,slope);
			// system(command);
			break;
		case 5: //Unsigned Int32
			repeat = readbuf[2] / 4;
			for (a = 0; a < repeat; a++)
			{
				for (z = 3; z >= 0; z--, start++)
				{
					u.c[z] = readbuf[start];
					//printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
				}
				//	printf("a:%d\n", a);
				printf("\r\nvalue got for Case 5::%d\r\n", u2.big_data_unsigned);
				if (a == 0)
				{
					sprintf(command, "echo -n \"%d\" > /var/www/html/iec104/data_text/id%d.txt", u2.big_data_unsigned, rowidd);
					system(command);
				}
				else
				{
					sprintf(command, "echo -n \",%d\" >> /var/www/html/iec104/data_text/id%d.txt", u2.big_data_unsigned, rowidd);
					system(command);
				}
			}

			// sprintf(command,"/home/root/spamconversatio %d %d %d %d %f %f &",rowidd,objAdd,asdu,point,b_yintercept,slope);
			// system(command);
			break;
		case 6: //Float
			repeat = readbuf[2] / 4;
			for (a = 0; a < repeat; a++)
			{
				for (z = 3; z >= 0; z--, start++)
				{
					u.c[z] = readbuf[start];
					//printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
				}
				//	printf("a:%d\n", a);
				printf("\r\nvalue got for Case 6::%f\r\n", u.f);
				if (a == 0)
				{
					sprintf(command, "echo -n \"%f\" > /var/www/html/iec104/data_text/id%d.txt", u.f, rowidd);
					system(command);
				}
				else
				{
					sprintf(command, "echo -n \",%f\" >> /var/www/html/iec104/data_text/id%d.txt", u.f, rowidd);
					system(command);
				}
			}

			// sprintf(command,"/home/root/spamconversatio %d %d %d %d %f %f &",rowidd,objAdd,asdu,point,b_yintercept,slope);
			// system(command);
			break;
		case 7: //Float Inverse
			repeat = readbuf[2] / 4;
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
				printf("\r\nvalue got for Case 7::%f\r\n", u.f);
				if (a == 0)
				{
					sprintf(command, "echo -n \"%f\" > /var/www/html/iec104/data_text/id%d.txt", u.f, rowidd);
					system(command);
				}
				else
				{
					sprintf(command, "echo -n \",%f\" >> /var/www/html/iec104/data_text/id%d.txt", u.f, rowidd);
					system(command);
				}
			}

			// sprintf(command,"/home/root/spamconversatio %d %d %d %d %f %f &",rowidd,objAdd,asdu,point,b_yintercept,slope);
			// system(command);
			break;
		default:
			printf("dont know what to do\n");
			break;
		}

		printf("\n MREAD map %d", map);
		if (map != 0)
		{
			printf("\n Entering spamconversatio");
			sprintf(command, "/home/root/spamconversatio %d %d %d %d %f %f &", rowidd, objAdd, asdu, point, b_yintercept, slope);
			system(command);

			sprintf(command, "echo -n \"0\" > /var/www/html/iec104/data_text/nt%d.txt", map);
			// sprintf(command,"echo -n \"0\" > /var/www/html/iec104/data_text/nt%d.txt",rowidd); //original
			system(command);
		}
	}
	else
	{
		if (map != 0)
		{
			sprintf(command, "echo -n \"1\" > /var/www/html/iec104/data_text/nt%d.txt", map);
			// sprintf(command,"echo -n \"1\" > /var/www/html/iec104/data_text/nt%d.txt",rowidd); //original
			system(command);
		}
	}
	tcflush(fd, TCIOFLUSH);
	return 0;
}

int getModbusStrCount()
{
	FILE *fsql;
	int count = 0;
	fsql = popen("sqlite3 /var/www/html/iec104/db/iec104 \'select COUNT(*) from modbus_str where connection_type = 1 \';", "r");
	fscanf(fsql, "%d", &count);
	fclose(fsql);
	return count;
}
