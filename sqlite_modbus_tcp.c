#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <signal.h>
#include <termios.h>
#include <math.h>
#include <setjmp.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <sys/ioctl.h>
#include <arpa/inet.h>
#define MAX 80
#define PORT 502
#define SA struct sockaddr

int fd; /* File descriptor for the port */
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
int sockfd, connfd, len, v;
struct sockaddr_in serv_addr, cli;
struct timeval tv;
fd_set fdset;

int getModbusStrCount();

int mread(int sid1, int fty1, int hadd, int ladd, int poit1, int poit2,
		  int frm1, int rowidd, int map, char ip[], int port, int objAdd, int asdu, int point, float b_yintercept, float slope)
{
	unsigned char sqlcommand[300] = {0};
	// char ip[40];
	// int port;
	// FILE *ftcp;
	// printf("Mread Function\n");

	// // sprintf(sqlcommand,"sqlite3 /www/pages/iec104/db/iec104 'select ip,port from modbusConfig_tcp where `rowid` = 2 '");
	// sprintf(sqlcommand,"sqlite3 /www/pages/iec104/db/iec104 'select ip,port from modbusConfig_tcp where rowid = %d'",rowidd);
	// printf("Mread Function 1 sqlcommand = %s\n",sqlcommand);

	// ftcp=popen(sqlcommand,"r");
	// fscanf(ftcp,"%21[^|]|%d",ip,&port);
	// pclose(ftcp);
	// printf("ip=%s port= %d \n",ip,port);
	// printf("checking flushing or not..\n");
	printf("\n* MREAD *\n");
	printf("\nConnecting to %s:%d \n", ip, port);

	if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
	{
		printf("\n Socket creation error \n");
		return -1;
	}

	serv_addr.sin_family = AF_INET;
	serv_addr.sin_port = htons(port);

	// Convert IPv4 and IPv6 addresses from text to binary form
	if (inet_pton(AF_INET, ip, &serv_addr.sin_addr) <= 0)
	{
		printf("\nInvalid address/ Address not supported \n");
		return -1;
	}

	fcntl(sockfd, F_SETFL, O_NONBLOCK);

	connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
	// if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
	// {
	//     printf("\nConnection Failed \n");
	//     return -1;
	// }
	// else
	// {
	//    printf("\nConnection esatblished \n");
	// }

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

	unsigned char command[300] = {0};
	unsigned char ntcommand[300] = {0};
	unsigned char writebuf[10] = {0};
	unsigned char readbuf[255] = {0};
	unsigned char bin_buf[150] = {0};

	int c = 0;
	int start = 0, repeat = 0, a = 0, z = 0;
	int bin_i, bin_j, bin_f;
	// printf("%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d\n",sid1,fty1,hadd,ladd,poit1,poit2,crc11,crc12,frm1,rowidd,llimit,ulimit,map);
	writebuf[0] = 0x01;
	writebuf[1] = 0x00;
	writebuf[2] = 0x00;
	writebuf[3] = 0x00;
	writebuf[4] = 0x00;
	writebuf[5] = 0x06;
	writebuf[6] = sid1;
	writebuf[7] = fty1;
	writebuf[8] = hadd;
	writebuf[9] = ladd;
	writebuf[10] = poit1;
	writebuf[11] = poit2;
	printf("arr=%x\n", writebuf[0]);
	printf("arr=%x\n", writebuf[1]);
	printf("arr=%x\n", writebuf[2]);
	printf("arr=%x\n", writebuf[3]);
	printf("arr=%x\n", writebuf[4]);
	printf("arr=%x\n", writebuf[5]);
	printf("arr=%x\n", writebuf[6]);
	printf("arr=%x\n", writebuf[7]);
	printf("arr=%x\n", writebuf[8]);
	printf("arr=%x\n", writebuf[9]);
	printf("arr=%x\n", writebuf[10]);
	printf("arr=%x\n", writebuf[11]);
	write(sockfd, writebuf, 12);
	sleep(1);
	v = read(sockfd, readbuf, 249);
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

	printf("\nv = %d", v);

	close(sockfd);

	if (readbuf[6] == writebuf[6] && readbuf[7] == writebuf[7])
	{
		start = 9;
		printf("frm1=%d\n", frm1);
		switch (frm1)
		{
		case 1: //Binary
			repeat = readbuf[8];
			bin_j = 0;
			for (a = 0; a < repeat; a++)
			{
				bin_f = readbuf[start];
				for (bin_i = 0, bin_j = bin_j; bin_i <= 7; bin_i++, bin_j++)
				{
					sprintf(&bin_buf[bin_j], "%d", (bin_f >> bin_i) & 1);
				}
				start++;
				printf("buf2=%s\n", bin_buf);
			}
			for (a = 0; a < writebuf[5]; a++)
			{
				if (a == 0)
				{
					sprintf(command, "echo -n \"%c\" > /www/pages/iec104/data_text/id%d.txt", bin_buf[a], rowidd);
					system(command);
				}
				else
				{
					sprintf(command, "echo -n \",%c\" >> /www/pages/iec104/data_text/id%d.txt", bin_buf[a], rowidd);
					system(command);
				}
			}
			memset(bin_buf, 0, sizeof(bin_buf));

			break;
		case 2: //Signed Int16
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
					sprintf(command, "echo -n \"%d\" > /www/pages/iec104/data_text/id%d.txt", u2.short_data_signed, rowidd);
					system(command);
				}
				else
				{
					sprintf(command, "echo -n \",%d\" >> /www/pages/iec104/data_text/id%d.txt", u2.short_data_signed, rowidd);
					system(command);
				}
			}
			// sprintf(command,"/home/root/spamconversatio %d %d %d %d &",rowidd,map,llimit,ulimit);
			// system(command);
			break;
		case 3: //Unsigned Int16
			repeat = readbuf[8] / 2;
			for (a = 0; a < repeat; a++)
			{
				for (z = 1; z >= 0; z--, start++)
				{
					u2.c[z] = readbuf[start];
					//printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
				}
				printf("\r\nvalue got::%d\r\n", u2.short_data_unsigned);
				//for converting unsigned int 16 to double point status
				if (asdu >= 4 && asdu <= 6)
				{
					//if unsigned int 16 value is 2 means Double point status is OFF
					if (u2.short_data_unsigned == 2)
					{
						if (a == 0)
						{
							sprintf(command, "echo -n \"0,1\" > /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
						else
						{
							sprintf(command, "echo -n \",0,1\" >> /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
					}
					else if (u2.short_data_unsigned == 4) //if unsigned int16 value is 4 means Double point status is ON
					{
						if (a == 0)
						{
							sprintf(command, "echo -n \"1,0\" > /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
						else
						{
							sprintf(command, "echo -n \",1,0\" >> /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
					}
					else //if unsigned int16 value is other than 4 or 2 then considering Double point status is fault (i.e. 0 0)
					{
						if (a == 0)
						{
							sprintf(command, "echo -n \"0,0\" > /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
						else
						{
							sprintf(command, "echo -n \",0,0\" >> /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
					}
				}
				else
				{
					if (a == 0)
					{
						sprintf(command, "echo -n \"%d\" > /www/pages/iec104/data_text/id%d.txt", u2.short_data_unsigned, rowidd);
						system(command);
					}
					else
					{
						sprintf(command, "echo -n \",%d\" >> /www/pages/iec104/data_text/id%d.txt", u2.short_data_unsigned, rowidd);
						system(command);
					}
				}
			}

			break;
		case 4: //Signed Int32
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
					sprintf(command, "echo -n \"%d\" > /www/pages/iec104/data_text/id%d.txt", u2.big_data_signed, rowidd);
					system(command);
				}
				else
				{
					sprintf(command, "echo -n \",%d\" >> /www/pages/iec104/data_text/id%d.txt", u2.big_data_signed, rowidd);
					system(command);
				}
			}

			break;
		case 5: //Unsigned Int32
			repeat = readbuf[8] / 4;
			for (a = 0; a < repeat; a++)
			{
				for (z = 3; z >= 0; z--, start++)
				{
					u2.c[z] = readbuf[start];
					//printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);
				}
				//	printf("a:%d\n", a);
				printf("\r\nunsigned int32 value got::%d , start::%d , readbuf[start] :: %d, readbuf[start - 1] %d \r\n", u2.big_data_unsigned, start, readbuf[start], readbuf[start - 1]);

				//for converting unsigned int 32 to double point status
				if (asdu >= 4 && asdu <= 6)
				{
					//if unsigned int32 value is 2 means Double point status is OFF
					if (u2.big_data_unsigned == 2)
					{
						if (a == 0)
						{
							sprintf(command, "echo -n \"0,1\" > /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
						else
						{
							sprintf(command, "echo -n \",0,1\" >> /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
					}
					else if (u2.big_data_unsigned == 4) //if unsigned int32 value is 4 means Double point status is ON
					{
						if (a == 0)
						{
							sprintf(command, "echo -n \"1,0\" > /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
						else
						{
							sprintf(command, "echo -n \",1,0\" >> /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
					}
					else //if unsigned int32 value is other than 4 or 2 then considering Double point status is fault (i.e. 0 0)
					{
						if (a == 0)
						{
							sprintf(command, "echo -n \"0,0\" > /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
						else
						{
							sprintf(command, "echo -n \",0,0\" >> /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
					}
				}
				//for converting unsigned int 32 to single point status
				else if (asdu >= 1 && asdu <= 3)
				{
					//if unsigned int32 value is 0 means single point status is OFF
					if (u2.big_data_unsigned == 0)
					{
						if (a == 0)
						{
							sprintf(command, "echo -n \"0\" > /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
						else
						{
							sprintf(command, "echo -n \",0\" >> /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
					}
					else if (u2.big_data_unsigned == 1) //if unsigned int32 value is 1 means single  point status is ON
					{
						if (a == 0)
						{
							sprintf(command, "echo -n \"1\" > /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
						else
						{
							sprintf(command, "echo -n \",1\" >> /www/pages/iec104/data_text/id%d.txt", rowidd);
							printf(" Command : %s \n", command);
							system(command);
						}
					}
				}
				else //for normal unsigned value
				{
					if (a == 0)
					{
						sprintf(command, "echo -n \"%d\" > /www/pages/iec104/data_text/id%d.txt", u2.big_data_unsigned, rowidd);
						system(command);
					}
					else
					{
						sprintf(command, "echo -n \",%d\" >> /www/pages/iec104/data_text/id%d.txt", u2.big_data_unsigned, rowidd);
						system(command);
					}
				}
			}

			break;
		case 6: //Float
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
					sprintf(command, "echo -n \"%.3f\" > /www/pages/iec104/data_text/id%d.txt", u.f, rowidd);
					system(command);
				}
				else
				{
					sprintf(command, "echo -n \",%.3f\" >> /www/pages/iec104/data_text/id%d.txt", u.f, rowidd);
					system(command);
				}
			}

			break;
		case 7: //Float Inverse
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
					sprintf(command, "echo -n \"%.3f\" > /www/pages/iec104/data_text/id%d.txt", u.f, rowidd);
					system(command);
				}
				else
				{
					sprintf(command, "echo -n \",%.3f\" >> /www/pages/iec104/data_text/id%d.txt", u.f, rowidd);
					system(command);
				}
			}

			// sprintf(command,"/home/root/spamconversatio %d %d %d %d &",rowidd,map,llimit,ulimit);
			// system(command);
			break;
		default:
			printf("dont know what to do\n");
			break;
		}

		//if mapping available then only do spam
		if (map != 0 && frm1 != 1)
		{
			printf("Sending Spanconversation\n ");
			sprintf(command, "/home/root/spamconversatio %d %d %d %d %f %f &", rowidd, objAdd, asdu, point, b_yintercept, slope);
			system(command);

			printf("MREAD if after switch \n ");
			sprintf(ntcommand, "echo -n \"0\" > /www/pages/iec104/data_text/nt%d.txt", map);
			// sprintf(ntcommand,"echo -n \"0\" > /www/pages/iec104/data_text/nt%d.txt",rowidd);
			system(ntcommand);
		}

		// sprintf(command,"echo -n \"1,\" > /home/root/alldip.txt");
		// system(command);
	}
	else
	{
		// sprintf(command,"echo -n \"0,\" > /home/root/alldip.txt");
		// system(command);
		printf("\nMREAD else\n ");

		if (map != 0)
		{

			sprintf(ntcommand, "echo -n \"1\" > /www/pages/iec104/data_text/nt%d.txt", map);
			// sprintf(ntcommand,"echo -n \"1\" > /www/pages/iec104/data_text/nt%d.txt",rowidd); //original
			system(ntcommand);
			memset(ntcommand, 0, sizeof(ntcommand));
		}
		return -1;
	}

	memset(ntcommand, 0, sizeof(ntcommand));
	return 0;
}
int main(int argc, char *argv[])
{
	float slope, b_yintercept;
	int sid = 0, ftype = 0, str1 = 0, str2 = 0, pt1 = 0, pt2 = 0, frm = 0, rowid = -1, map = 0, ab = 0, count = 0, port = 0, objAdd = 0, asdu = 0, point = 0, modStrCount = 0, i = 0, mReadFunStatus, prevRowId = -1;
	char data[150] = {0};
	char ip[20] = {0}, logg[100];
	FILE *fp;
	// char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_tcp.ip,m_tcp.port,m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.data_format,m_str.map,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str INNER JOIN modbusconfig_tcp as m_tcp ON m_str.rowid = m_tcp.rowid LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 2\';";
	char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.data_format,m_str.map,m_tcp.ip,m_tcp.port,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str INNER JOIN modbusconfig_tcp as m_tcp ON m_str.rowid = m_tcp.rowid LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 2\';";

	printf("\ncommand %s ", command);
	modStrCount = getModbusStrCount();
	printf("\nTotalModbus TCP Str = %d\n", modStrCount);
	char modbusStr[modStrCount][100];
	fp = popen(command, "r");

	while (fgets(modbusStr[i], sizeof(modbusStr[i]), fp) != 0)
	{

		printf("\nmodbusStr=%s", modbusStr[i]);
		i++;
	}
	pclose(fp);
	ab = 0, count = 0;

	while (1)
	{
		prevRowId = -1;
		rowid = 0;
		i = 0;
		while (i != modStrCount)
		{

			printf("===================\n\n Str %d = %s ", i + 1, modbusStr[i]);
			// _str.rowid,m_str.sid,m_str.fun,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.crc_H,m_str.crc_L,m_str.data_format,m_str.map,m_tcp.ip,m_tcp.port,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope
			// sscanf(modbusStr[i], "%s|%d|%d|%x|%x|%x|%x|%d|%d|%d|%d|%d|%d|%f|%f",ip,&port, &rowid , &sid, &ftype, &str1,&str2, &pt1, &frm,&map,&objAdd,&asdu,&point,&b_yintercept,&slope);
			// printf("%s|%d|%d|%x|%x|%x|%x|%d|%d|%d|%d|%d|%d|%f|%f",ip, port,rowid , sid, ftype, str1,str2, pt1, frm,map,objAdd,asdu,point,b_yintercept,slope);
			sscanf(modbusStr[i], "%d|%x|%x|%x|%x|%d|%d|%d|%20[^|]|%d|%d|%d|%d|%f|%f", &rowid, &sid, &ftype, &str1, &str2, &pt1, &frm, &map, ip, &port, &objAdd, &asdu, &point, &b_yintercept, &slope);
			// printf("%d|%x|%x|%x|%x|%d|%d|%d|%d|%d|%d|%f|%f|%d|%s", rowid , sid, ftype, str1,str2, pt1, frm,map,objAdd,asdu,point,b_yintercept,slope,port,ip);

			if (rowid == prevRowId && mReadFunStatus == -1)
			{
				mReadFunStatus = mread(sid, ftype, str1, str2, (int)0, pt1, frm, rowid, map, ip, port, objAdd, asdu, point, b_yintercept, slope);
			}
			else if (rowid != prevRowId)
			{
				mReadFunStatus = mread(sid, ftype, str1, str2, (int)0, pt1, frm, rowid, map, ip, port, objAdd, asdu, point, b_yintercept, slope);
			}

			prevRowId = rowid;

			if (mReadFunStatus == -1)
			{
				close(sockfd);
				//exit(0);
			}
			printf("\nmReadFunStatus : %d", mReadFunStatus);

			ab++;
			i++;
			objAdd = 0;
			asdu = 0;
			point = 0;
			b_yintercept = 0;
			slope = 0;
			// ip={0};
			// memset(ip,0,sizeof(ip));
		}

		printf("Main while loop\n");
		sleep(1);
	}
	if (v == -1 || v == 0)
		//goto abc;
		close(sockfd);
	//close(fd);
}

int getModbusStrCount()
{
	FILE *fsql;
	int count = 0;
	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from modbus_str m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.connection_type = 2 \';", "r");
	fscanf(fsql, "%d", &count);
	fclose(fsql);
	return count;
}
