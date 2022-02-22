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
#define MAX 80
#define port 502
#define SA struct sockaddr
long Baud_Rate,BAUD;
int DATABITS,Data_Bits;
int STOPBITS,Stop_Bits;
int PARITYON,PARITY,Parity;
int v;
FILE *fp;
int on,of;
int fd; /* File descriptor for the port */
char logg[150];
int sockfd,connfd,len;
struct sockaddr_in servaddr,cli;
void func(int sockfd)
{
	int v=0,ersv;
	int i=0,j=0,var=0,x=0,w=0;
	unsigned char readbuff[50],temp[10];
	unsigned char Writebuf[100],valhigh[10],vallow[10];
	unsigned char data[50];
	int trip,hexadecimalval,remainder;
	long binaryval;
	memset(readbuff,0,sizeof(readbuff));
	memset(Writebuf,0,sizeof(Writebuf));
	memset(data,0,sizeof(data));
	for(;;)
	{

		printf("starting...\n");
		fp=popen("cat /home/root/di_data.txt","r");
		fscanf(fp,"%s",data);
		pclose(fp);
		fp=fopen("/home/root/trip.txt","r");
		fscanf(fp,"%d",&trip);
		pclose(fp);
		fp=fopen("/home/root/binaryval.txt","r");
		fscanf(fp,"%ld",&binaryval);
		pclose(fp);
		while (binaryval != 0)
		{
			remainder = binaryval % 10;
			hexadecimalval = hexadecimalval + remainder * i;
			i = i * 2;
			binaryval = binaryval / 10;
		}
		i=0;
		printf("data =%s\n",data);
		v=read(sockfd,readbuff,20);
		//sleep(1);
		printf("v=%d\n",v);
		if(v<=0)
		{	
			if(v==-1)
			{
				ersv=errno;
				printf("errno=%d\n",ersv);
			}
			sprintf(logg,"echo \"read fails..\" >>/www/pages/server.txt");
			system(logg);
			break;
		}
		printf("buff=%x\n",readbuff[0]);
		printf("buff=%x\n",readbuff[1]);
		printf("buff=%x\n",readbuff[2]);
		printf("buff=%x\n",readbuff[3]);
		printf("buff=%x\n",readbuff[4]);
		printf("buff=%x\n",readbuff[5]);
		printf("buff=%x\n",readbuff[6]);
		printf("buff=%x\n",readbuff[7]);
		printf("buff=%x\n",readbuff[8]);
		printf("buff=%x\n",readbuff[9]);
		printf("buff=%x\n",readbuff[10]);
		printf("buff=%x\n",readbuff[11]);
		printf("buff=%x\n",readbuff[12]);
		printf("buff=%x\n",readbuff[13]);
		printf("buff=%x\n",readbuff[14]);
		printf("buff=%x\n",readbuff[15]);
		printf("buff=%x\n",readbuff[16]);
		if(readbuff[6]==0x01 && (readbuff[7]==0x03 || readbuff[7]==0x04) && readbuff[9]==0x01)
		{
			Writebuf[0]=readbuff[0];
			Writebuf[1]=readbuff[1];
			Writebuf[2]=readbuff[2];
			Writebuf[3]=readbuff[3];
			Writebuf[4]=readbuff[4];
			Writebuf[5]=0x1b;
			Writebuf[6]=0x01;
			Writebuf[7]=readbuff[7];
			Writebuf[8]=0x18;
			for(i=9,j=2;i<33;j++,i++)
			{
				sprintf(temp,"%c",data[j]);
				sscanf(temp,"%d",&var);
				Writebuf[i]=0x00;
				i++;
				Writebuf[i]=var;
			}
			write(sockfd,Writebuf,33);
			printf("writecomplete\n");
		}
		else if(readbuff[6]==0x01 && (readbuff[7]==0x03 || readbuff[7]==0x04) && readbuff[9]==0x64)
		{
			Writebuf[0]=readbuff[0];
			Writebuf[1]=readbuff[1];
			Writebuf[2]=readbuff[2];
			Writebuf[3]=readbuff[3];
			Writebuf[4]=readbuff[4];
			Writebuf[5]=0x05;
			Writebuf[6]=0x01;
			Writebuf[7]=readbuff[7];
			Writebuf[8]=0x02;
			Writebuf[9]=0x00;
			Writebuf[10]=trip;
			write(sockfd,Writebuf,11);
			printf("writecomplete\n");
		}
		else if(readbuff[6]==0x01 && (readbuff[7]==0x01 || readbuff[7]==0x02) && readbuff[9]==0x21)
		{
			Writebuf[0]=readbuff[0];
			Writebuf[1]=readbuff[1];
			Writebuf[2]=readbuff[2];
			Writebuf[3]=readbuff[3];
			Writebuf[4]=readbuff[4];
			Writebuf[5]=0x05;
			Writebuf[6]=0x01;
			Writebuf[7]=readbuff[7];
			Writebuf[8]=0x02;
			sprintf(temp,"%x",hexadecimalval);
			printf("data=%s\n",temp);
			if(len==4)
			{
				sprintf(valhigh,"%c%c",temp[2],temp[3]);
				sscanf(valhigh,"%x",&x);
				printf("crc=%x\n",x);
				sprintf(vallow,"%c%c",temp[0],temp[1]);
				sscanf(vallow,"%x",&w);
				Writebuf[9]=x;
				Writebuf[10]=w;
			}
			else if(len==3)
			{
				printf("databinary=%c %c %c",temp[0],temp[1],temp[2]);
				sprintf(valhigh,"%c%c",temp[1],temp[2]);
				sscanf(valhigh,"%x",&x);
				sprintf(vallow,"%c",temp[0]);
				sscanf(vallow,"%x",&w);
				Writebuf[9]=x;
				Writebuf[10]=w;
			}
			else if(len==2)
			{
				printf("databinary=%c %c ",temp[0],temp[1]);
				sprintf(valhigh,"%c%c",temp[0],temp[1]);
				sscanf(valhigh,"%x",&x);
				temp[2]=0x00;
				sprintf(vallow,"%c",temp[0]);
				sscanf(vallow,"%x",&w);
				Writebuf[9]=x;
				Writebuf[10]=w;
			}
			write(sockfd,Writebuf,11);
			printf("writecomplete\n");
		}
		memset(readbuff,0,sizeof(readbuff));
		memset(Writebuf,0,sizeof(Writebuf));
		memset(data,0,sizeof(data));
	}
}
int main(int argc,char *argv[])
{
printf("checking flushing or not..\n");
sockfd=socket(AF_INET,SOCK_STREAM,0);
if(sockfd==-1)
{
	printf("socket creation failed...\n");
	//sprintf(logg,"echo \"socket creation failed...\" >> /www/pages/server.txt");
	//system(logg);
	exit(0);
}
else
{
	printf("Socket successfully created..\n");
	//sprintf(logg,"echo \"Socket successfully created..\" >> /www/pages/server.txt");
	//system(logg);
}
bzero(&servaddr,sizeof(servaddr));
servaddr.sin_family=AF_INET; 
servaddr.sin_addr.s_addr=htonl(INADDR_ANY);
servaddr.sin_port=htons(port);
if((bind(sockfd,(SA*)&servaddr, sizeof(servaddr)))!=0)
{
	printf("socket bind failed...\n");
	//sprintf(logg,"echo \"socket bind failed...\" >> /www/pages/server.txt");
	//system(logg);
	exit(0);
}
else
{
	printf("Socket successfully binded..\n");
	//sprintf(logg,"echo \"socket bind successfully...\" >> /www/pages/server.txt");
	//system(logg);
}
if((listen(sockfd,1))!=0)
{
	printf("Listen failed...\n");
	//sprintf(logg,"echo \"Listen failed\" >> /www/pages/server.txt");
	//system(logg);
	exit(0);
}
else
{
	printf("Server listening..\n");
	//sprintf(logg,"echo \"Server Listening\" >> /www/pages/server.txt");
	//system(logg);
}
len=sizeof(cli);
abc:
	printf("checking...tcp port.\n");
	connfd=accept(sockfd,(SA *)&cli,&len);
	if(connfd<0)
	{
		printf("server acccept failed...\n");
		//sprintf(logg,"echo \"Server Accept failed\" >> /www/pages/server.txt");
		//system(logg);
		exit(0);
	}
	else
	{
		printf("server acccept the client...\n");
		//sprintf(logg,"echo \"Server Accept the client\" >> /www/pages/server.txt");
		//system(logg);
	}
	func(connfd);
	close(connfd);
	sleep(2);
	if(v==-1||v==0)
		goto abc;
//close(sockfd);
//close(fd);
}
