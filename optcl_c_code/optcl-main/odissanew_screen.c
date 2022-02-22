#include<unistd.h>
#include<fcntl.h>
#include<signal.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include<signal.h>
#include<termios.h> 
#include<math.h>
#include <setjmp.h>
#include<netinet/in.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netdb.h>
#include<sys/ioctl.h>
#define SA struct sockaddr
int v;
FILE *fp,*fp1;
int sockfd,connfd,len;
struct sockaddr_in servaddr,cli;

int single[16];
void func(int sockfd)
{
//open_port();
int start=0,repeat=0,a=0,bin_j=0,bin_f=0,bin_i=0,k=0,dio=0;
unsigned char readbuf[250]={0};
unsigned char bin_buf[50]={0},temp[10],temp1[10];
unsigned char writebuf[]={0x01,0x00,0x00,0x00,0x00,0x06,0x01,0x01,0x00,0x00,0x00,0x08};
unsigned char writehold[60]={0},data[60]={0},dataold[60]={0};
char command[150]={0};
int trip;
while(1)
{
	system("echo -n \"1\" > /home/root/screenrun.txt");
	printf("writting started\n");
	write(sockfd,writebuf,12);
	sleep(1);
	v=read(sockfd,readbuf,100);
	printf("readbuf=%x\n",readbuf[0]);
	printf("readbuf=%x\n",readbuf[1]);
	printf("readbuf=%x\n",readbuf[2]);
	printf("readbuf=%x\n",readbuf[3]);
	printf("readbuf=%x\n",readbuf[4]);
	printf("readbuf=%x\n",readbuf[5]);
	printf("readbuf=%x\n",readbuf[6]);
	printf("readbuf=%x\n",readbuf[7]);
	printf("readbuf=%x\n",readbuf[8]);
	printf(	"readbuf=%x\n",readbuf[9]);
	printf("readbuf=%x\n",readbuf[10]);
	repeat = readbuf[8];
	bin_j=0;
	start=9;
	for (a = 0; a < repeat; a++)
	{
		bin_f = readbuf[start];
		for (bin_i = 0, bin_j = bin_j; bin_i <= 7; bin_i++, bin_j++)
		{
			sprintf(&bin_buf[bin_j], "%d", (bin_f >> bin_i) & 1);
		}
		start++;
	}
	for(bin_i=0;bin_i<16;bin_i++){
		if(bin_buf[bin_i]=='1')
		{	dio=bin_i+1;
			printf("fedder no %d  signal off \n",bin_i);
			sprintf(command,"/home/root/do_operate1 %d &",dio);
			system(command);		
		}
		dio=0;
		
	}
	k=0;	
	fp =  popen("sqlite3 /www/pages/iec104/db/iec104 'select distinct map from card where map!=0 order by map'","r");
	while(fgets(temp,sizeof(temp),fp)!=0)	
	{
	temp[strlen(temp)-1]='\0';
	//printf("temp=%s\n",temp);
	sprintf(command,"cat /www/pages/iec104/data_text/di%s.txt",temp);
	fp1=popen(command,"r");
	fscanf(fp1,"%d,",&single[k]);
	pclose(fp1);
	//printf("didata[%d]=%d\n",k,single[k]);
	sprintf(temp1,"%d",single[k]);
	strcat(data,temp1);
	k++;		
	}
	printf("data=%s %d \n",data,k);
	pclose(fp);
	if(k>=9)
	{
	printf("nothing to do \n");
	}
	else
	{	
	single[8]=single[k-1];
	single[k-1]=0;	
	}	
	if(strcmp(data,dataold))
	{	
		printf("change occurs\n");
		bin_f=0;
		writehold[0]=0x00;
		writehold[1]=0x00;
		writehold[2]=0x00;
		writehold[3]=0x00;
		writehold[4]=0x00;
		writehold[5]=0x1b;
		writehold[6]=0x01;
		writehold[7]=0x10;
		writehold[8]=0x00;
		writehold[9]=0x00;
		writehold[10]=0x00;
		writehold[11]=0x0a;
		writehold[12]=0x14;
		for(bin_i=13,bin_j=0;bin_i<33;bin_j++,bin_i++)
		{
		
			writehold[bin_i]=0x00;
			bin_i++;
			writehold[bin_i]=single[bin_j];
		}
		write(sockfd,writehold,33);
		sleep(1);
		v=read(sockfd,readbuf,100);
		printf("readbuf=%x\n",readbuf[0]);
		printf("readbuf=%x\n",readbuf[1]);
		printf("readbuf=%x\n",readbuf[2]);
		printf("readbuf=%x\n",readbuf[3]);
		printf("readbuf=%x\n",readbuf[4]);
		printf("readbuf=%x\n",readbuf[5]);
		printf("readbuf=%x\n",readbuf[6]);
		printf("readbuf=%x\n",readbuf[7]);
		printf("readbuf=%x\n",readbuf[8]);
		printf(	"readbuf=%x\n",readbuf[9]);
		printf("readbuf=%x\n",readbuf[10]);
		printf("readbuf=%x\n",readbuf[11]);
		printf(	"readbuf=%x\n",readbuf[12]);
		printf("readbuf=%x\n",readbuf[14]);
		printf("readbuf=%x\n",readbuf[15]);
		printf(	"readbuf=%x\n",readbuf[16]);
		printf("readbuf=%x\n",readbuf[17]);
		strcpy(dataold,data);
	}
	memset(data,0,sizeof(data));
	memset(readbuf,0,sizeof(readbuf));
	memset(bin_buf,0,sizeof(bin_buf));
	memset(writehold,0,sizeof(writehold));
	sleep(1);
}
}
int main(int argc,char *argv[])
{
//int PORT;
	int port,eth1count=0;
	char ip[40]={0},command[150]={0};
	fp=popen("cat /home/root/ip.txt","r");
	fscanf(fp,"%s",ip);
	pclose(fp);
	fp=popen("cat /home/root/port.txt","r");
	fscanf(fp,"%d",&port);
	pclose(fp);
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
	//int imode=1;
	//ioctl(sockfd, FIONBIO, &imode);
	servaddr.sin_family=AF_INET;
	servaddr.sin_port=htons(port);
	if(inet_pton(AF_INET, ip, &servaddr.sin_addr)<=0)
    {
        printf("\nInvalid address/ Address not supported \n");
        return -1;
    }
	if(connect(sockfd,(SA *)&servaddr,sizeof(servaddr))!=0)
	{
		printf("connection with the server failed...\n");
		fp=popen("cat /home/root/eth1count.txt","r");
		fscanf(fp,"%d",&eth1count);
		pclose(fp);
		printf("eth1count=%d\n",eth1count);
		if(eth1count>10)
		{
		system("ip link set eth1 down");
		sleep(1);
		system("ip link set eth1 up");
		sleep(1);
		printf("enter\n");
		eth1count=-1;
		system("echo -n \"0\" > /home/root/eth1count.txt");
		}
		++eth1count;
		sprintf(command,"echo -n \"%d\" > /home/root/eth1count.txt",eth1count);
		system(command);		
		exit(0);
		//goto abc;
	}
	else
	{
		printf("connection is established...\n");
		system("echo -n \"0\" > /home/root/eth1count.txt");	
	}
func(sockfd);
close(sockfd);
}
