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
#include <pthread.h>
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

struct tcpData
{
	int sid1;
	int fty1;
	int hadd;
	int ladd;
	int poit1;
	int poit2;
	int frm1;
	int rowidd;
	int map;
	char ip[20];
	int port;
	int objAdd;
	int asdu;
	int point;
	float b_yintercept;
	float slope;
};

int getModbusStrCount();

void *mread(void *args)
// int mread(int sid1, int fty1, int hadd, int ladd, int poit1, int poit2,
// 		  int frm1, int rowidd, int map, char ip[], int port, int objAdd, int asdu, int point, float b_yintercept, float slope)
{
	struct tcpData *tcpData;

	tcpData = (struct tcpData *)args;
	unsigned char sqlcommand[300] = {0};
	// char ip[40];
	// int port;
	// FILE *ftcp;
	// printf("Mread Function\n");

	// // sprintf(sqlcommand,"sqlite3 /var/www/html/iec104/db/iec104 'select ip,port from modbusConfig_tcp where `rowid` = 2 '");
	// sprintf(sqlcommand,"sqlite3 /var/www/html/iec104/db/iec104 'select ip,port from modbusConfig_tcp where rowid = %d'",rowidd);
	// printf("Mread Function 1 sqlcommand = %s\n",sqlcommand);

	// ftcp=popen(sqlcommand,"r");
	// fscanf(ftcp,"%21[^|]|%d",ip,&port);
	// pclose(ftcp);
	// printf("ip=%s port= %d \n",ip,port);
	// printf("checking flushing or not..\n");
	printf("\n* MREAD *\n");
	printf("\nConnecting to %s:%d \n", tcpData->ip, tcpData->port);

	if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
	{
		printf("\n Socket creation error \n");
		// return -1;
		pthread_exit(-1)
	}

	serv_addr.sin_family = AF_INET;
	serv_addr.sin_port = htons(tcpData->port);

	// Convert IPv4 and IPv6 addresses from text to binary form
	if (inet_pton(AF_INET, tcpData->ip, &serv_addr.sin_addr) <= 0)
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
			printf("%s:%d is open", tcpData->ip, tcpData->port);
		}
	}

	unsigned char command[300] = {0};
	unsigned char ntcommand[300] = {0};
	unsigned char writebuf[10] = {0};
	unsigned char readbuf[255] = {0};
	unsigned char filedatabuf[300] = {0};
	unsigned char temp[50] = {0};

	unsigned char bin_buf[150] = {0};

	int c = 0;
	int start = 0, repeat = 0, a = 0, z = 0;
	int bin_i, bin_j, bin_f;
	int filedatact = 0;

	// printf("%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d\n",sid1,fty1,hadd,ladd,poit1,poit2,crc11,crc12,frm1,rowidd,llimit,ulimit,map);
	writebuf[0] = 0x01;
	writebuf[1] = 0x00;
	writebuf[2] = 0x00;
	writebuf[3] = 0x00;
	writebuf[4] = 0x00;
	writebuf[5] = 0x06;
	writebuf[6] = tcpData->sid1;
	writebuf[7] = tcpData->fty1;
	writebuf[8] = tcpData->hadd;
	writebuf[9] = tcpData->ladd;
	writebuf[10] = tcpData->poit1;
	writebuf[11] = tcpData->poit2;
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
		printf("frm1=%d\n", tcpData->frm1);
		switch (tcpData->frm1)
		{
		case 1: //Binary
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
				// printf("buf2=%s and total reg %d\n", filedatabuf, writebuf[11]);
			}
			sprintf(command, "echo -n \"%s\" > /var/www/html/iec104/data_text/id%d.txt", filedatabuf, tcpData->rowidd);
			system(command);
			// for (a = 0; a < writebuf[11]; a++)
			// {
			// 	if (a == 0)
			// 	{

			// 		sprintf(command, "echo -n \"%c\" > /var/www/html/iec104/data_text/id%d.txt", bin_buf[a], rowidd);
			// 		system(command);
			// 	}
			// 	else
			// 	{
			// 		sprintf(command, "echo -n \",%c\" >> /var/www/html/iec104/data_text/id%d.txt", bin_buf[a], rowidd);
			// 		system(command);
			// 	}
			// }
			// memset(bin_buf, 0, sizeof(bin_buf));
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
					sprintf(temp, "%d", u2.short_data_signed); //appending first value to string
															   // sprintf(command, "echo -n \"%d\" > /var/www/html/iec104/data_text/id%d.txt", u2.short_data_signed, rowidd);
															   // system(command);
				}
				else
				{
					sprintf(temp, ",%d", u2.short_data_signed); //appending new values to original string
																// sprintf(command, "echo -n \",%d\" >> /var/www/html/iec104/data_text/id%d.txt", u2.short_data_signed, rowidd);
																// system(command);
				}
				strcat(filedatabuf, temp);

				//storing generated value separated by comma value to file
			}
			sprintf(command, "echo -n \"%s\" > /var/www/html/iec104/data_text/id%d.txt", filedatabuf, tcpData->rowidd);
			system(command);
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
				if (a == 0)
				{
					sprintf(temp, "%d", u2.short_data_unsigned); //appending first value to string
																 // sprintf(command, "echo -n \"%d\" > /var/www/html/iec104/data_text/id%d.txt", u2.short_data_unsigned, rowidd);
																 // system(command);
				}
				else
				{
					sprintf(temp, ",%d", u2.short_data_unsigned); //appending new values to original string
																  // sprintf(command, "echo -n \",%d\" >> /var/www/html/iec104/data_text/id%d.txt", u2.short_data_unsigned, rowidd);
																  // system(command);
				}
				strcat(filedatabuf, temp);
			}
			sprintf(command, "echo -n \"%s\" > /var/www/html/iec104/data_text/id%d.txt", filedatabuf, tcpData->rowidd);
			system(command);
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
					sprintf(temp, "%d", u2.big_data_signed); //appending first value to string
															 // sprintf(command, "echo -n \"%d\" > /var/www/html/iec104/data_text/id%d.txt", u2.big_data_signed, rowidd);
															 // system(command);
				}
				else
				{
					sprintf(temp, ",%d", u2.big_data_signed); //appending new values to original string

					// sprintf(command, "echo -n \",%d\" >> /var/www/html/iec104/data_text/id%d.txt", u2.big_data_signed, rowidd);
					// system(command);
				}
				strcat(filedatabuf, temp);
			}
			sprintf(command, "echo -n \"%s\" > /var/www/html/iec104/data_text/id%d.txt", filedatabuf, tcpData->rowidd);
			system(command);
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
				printf("\r\nvalue got::%d\r\n", u2.big_data_unsigned);
				if (a == 0)
				{
					sprintf(temp, "%d", u2.big_data_unsigned); //appending first value to string
															   // sprintf(command, "echo -n \"%d\" > /var/www/html/iec104/data_text/id%d.txt", u2.big_data_unsigned, rowidd);
															   // system(command);
				}
				else
				{
					sprintf(temp, ",%d", u2.big_data_unsigned); //appending new values to original string
																// sprintf(command, "echo -n \",%d\" >> /var/www/html/iec104/data_text/id%d.txt", u2.big_data_unsigned, rowidd);
																// system(command);
				}
				strcat(filedatabuf, temp);
			}
			sprintf(command, "echo -n \"%s\" > /var/www/html/iec104/data_text/id%d.txt", filedatabuf, tcpData->rowidd);
			system(command);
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
					sprintf(temp, "%.3f", u.f); //appending first value to string
												// sprintf(command, "echo -n \"%.3f\" > /var/www/html/iec104/data_text/id%d.txt", u.f, rowidd);
												// system(command);
				}
				else
				{
					sprintf(temp, ",%.3f", u.f); //appending new values to original string
												 // sprintf(command, "echo -n \",%.3f\" >> /var/www/html/iec104/data_text/id%d.txt", u.f, rowidd);
												 // system(command);
				}
				strcat(filedatabuf, temp);
			}
			sprintf(command, "echo -n \"%s\" > /var/www/html/iec104/data_text/id%d.txt", filedatabuf, tcpData->rowidd);
			system(command);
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

					sprintf(temp, "%.3f", u.f); //appending first value to string

					// sprintf(command, "echo -n \"%.3f\" > /var/www/html/iec104/data_text/id%d.txt", u.f, rowidd);
					// system(command);
				}
				else
				{
					sprintf(temp, ",%.3f", u.f); //appending new values to original string

					// sprintf(command, "echo -n \",%.3f\" >> /var/www/html/iec104/data_text/id%d.txt", u.f, rowidd);
					// system(command);
				}
				strcat(filedatabuf, temp);
			}
			sprintf(command, "echo -n \"%s\" > /var/www/html/iec104/data_text/id%d.txt", filedatabuf, tcpData->rowidd);
			system(command);
			// sprintf(command,"/home/root/spamconversatio %d %d %d %d &",rowidd,map,llimit,ulimit);
			// system(command);
			break;
		default:
			printf("dont know what to do\n");
			break;
		}

		//if mapping available then only do spam
		if (tcpData->map != 0)
		// if (map != 0 && frm1 != 1)
		{
			printf("Sending Spanconversation\n ");
			sprintf(command, "/home/root/spamconversatio %d %d %d %d %f %f &", tcpData->rowidd, tcpData->objAdd, tcpData->asdu, tcpData->point, tcpData->b_yintercept, tcpData->slope);
			system(command);

			printf("MREAD if after switch \n ");
			sprintf(ntcommand, "echo -n \"0\" > /var/www/html/iec104/data_text/nt%d.txt", tcpData->map);
			// sprintf(ntcommand,"echo -n \"0\" > /var/www/html/iec104/data_text/nt%d.txt",rowidd);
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

		if ((tcpData->map) != 0)
		{

			sprintf(ntcommand, "echo -n \"1\" > /var/www/html/iec104/data_text/nt%d.txt", tcpData->map);
			// sprintf(ntcommand,"echo -n \"1\" > /var/www/html/iec104/data_text/nt%d.txt",rowidd); //original
			system(ntcommand);
			memset(ntcommand, 0, sizeof(ntcommand));
		}
		return -1;
	}

	memset(filedatabuf, 0, sizeof(filedatabuf));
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
	struct tcpData tcpData;

	// char *command = "sqlite3 /var/www/html/iec104/db/iec104 \'SELECT m_tcp.ip,m_tcp.port,m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.data_format,m_str.map,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str INNER JOIN modbusconfig_tcp as m_tcp ON m_str.rowid = m_tcp.rowid LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 2\';";
	char *command = "sqlite3 /var/www/html/iec104/db/iec104 \'SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.data_format,m_str.map,m_tcp.ip,m_tcp.port,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM modbus_str as m_str INNER JOIN modbusconfig_tcp as m_tcp ON m_str.rowid = m_tcp.rowid LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 2 and (m_str.rowid = 48 or m_str.rowid = 48);\'";

	printf("\ncommand %s ", command);
	modStrCount = getModbusStrCount();
	printf("\nTotalModbus TCP Str = %d\n", modStrCount);
	char modbusStr[modStrCount][100];
	pthread_t thread1[modStrCount];
	int thread1[modStrCount];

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
				// mReadFunStatus = mread(sid, ftype, str1, str2, (int)0, pt1, frm, rowid, map, ip, port, objAdd, asdu, point, b_yintercept, slope);
			}
			else if (rowid != prevRowId)
			{
				tcpData.sid1 = sid;
				tcpData.fty1 = ftype;
				tcpData.hadd = str1;
				tcpData.ladd = str2;
				tcpData.poit1 = 0;
				tcpData.poit2 = pt1;
				tcpData.frm1 = frm;
				tcpData.rowidd = rowid;
				tcpData.map = map;
				strcpy(tcpData.ip, ip);
				tcpData.port = port;
				tcpData.objAdd = objAdd;
				tcpData.asdu = asdu;
				tcpData.point = point;
				tcpData.b_yintercept = b_yintercept;
				tcpData.slope = slope;
				pthread_create(&thread1[i], NULL, mread, &tcpData);

				// mReadFunStatus = mread(sid, ftype, str1, str2, (int)0, pt1, frm, rowid, map, ip, port, objAdd, asdu, point, b_yintercept, slope);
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
	fsql = popen("sqlite3 /var/www/html/iec104/db/iec104 \'select COUNT(*) from modbus_str m_str INNER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.connection_type = 2 and (m_str.rowid = 48 or m_str.rowid = 48)\';", "r");
	fscanf(fsql, "%d", &count);
	fclose(fsql);
	return count;
}
