#include<stdio.h>   /* Standard input/output definitions */
#include<stdlib.h>
#include<string.h>  /* String function definitions */
#include<unistd.h>  /* UNIX standard function definitions */
#include<fcntl.h>   /* File control definitions */
#include<errno.h>   /* Error number definitions */
#include<termios.h> /* POSIX terminal control definitions */
#include<string.h>
#include<math.h>
#include<unistd.h>
#include <signal.h>
#include <setjmp.h>
#include<time.h>
char buf[300],command[200],ad[200],data[100];
int fd;
int ab;
time_t curtime;
struct tm *loc_time;
char id[10],ip[80],mpdata[200],upload[100];
unsigned char temp[40];
float num[50];
signed short int i2[40];
unsigned short int i3[40];
int chk,srno[20];
int Baud_Rate,BAUD;
int DATABITS,Data_Bits;
int STOPBITS,Stop_Bits;
int PARITYON,PARITY,Parity;
int start,end,repeat,z,a,count,c;
FILE *fp;
int sid,ftype,str1,str2,pt1,pt2,crc1,crc2,frm,rowid;
unsigned char buf2[10],buf3[120],arr1[20],f3[5],f4[5];
union {
        unsigned char c2[2];
        signed short int f2;	
    } u2;
union {
        unsigned char c[4];
        float f;	
    } u;
union {
        unsigned char c3[2];
        signed short int f3;	
    } u3;
int i,j,k=0,m,l,row,f;
int mread(int,int,int,int,int,int,int,int,int,int,int);
int open_port(void)
{
     fd = open("/dev/ttyLP3", O_RDWR | O_NOCTTY | O_EXCL);
printf("port opened\n\n");
if (fd == -1)     {
    perror("cannot open");
}

else
printf("done.\n");
fcntl(fd, F_SETFL, 0);
struct termios options;
//tcgetattr(fd, &options);
memset(&options, 0, sizeof(struct termios));

switch (Baud_Rate)
      {
	 case 57600:
	    BAUD = B57600;	
         case 38400:
            BAUD = B38400;
            break;
         case 19200:
            BAUD  = B19200;
            break;
         case 115200:
            BAUD= B115200;
	    break;	
	case 9600:
            BAUD  = B9600;
            break;
         case 4800:
            BAUD  = B4800;
            break;
         case 2400:
            BAUD  = B2400;
            break;
         case 1800:
            BAUD  = B1800;
            break;
         case 1200:
            BAUD  = B1200;
            break;
         case 600:
            BAUD  = B600;
            break;
         case 300:
            BAUD  = B300;
            break;
         case 200:
            BAUD  = B200;
            break;
         case 150:
            BAUD  = B150;
            break;
         case 134:
            BAUD  = B134;
            break;
         case 110:
            BAUD  = B110;
            break;
         case 75:
            BAUD  = B75;
            break;
         case 50:
            BAUD  = B50;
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

switch (Parity)
      {
         case 0:
         default:                       //none
            PARITYON = 0;
            PARITY = 0;
            break;
         case 1:                        //odd
            PARITYON = PARENB;
            PARITY = PARODD;
            break;
         case 2:                        //even
            PARITYON = PARENB;
            PARITY = 0;
            break;
      } 

	cfsetispeed(&options, BAUD);
	cfsetospeed(&options, BAUD);
	options.c_cflag |= (CLOCAL | CREAD);
	options.c_cflag &= ~CSIZE;
	options.c_cflag |= CS8;
	options.c_cflag &= ~CSTOPB;
	options.c_cflag &= ~PARENB;
	options.c_iflag &= ICANON | ECHO | ECHOE | ISIG; /* Non Cannonical mode */
	options.c_iflag &= ~INPCK;
	options.c_iflag &= ~(IXON | IXOFF | IXANY);
	options.c_cc[VMIN]  =0;
	options.c_cc[VTIME]  = 10;  
	options.c_cflag |= BAUD | DATABITS | STOPBITS | PARITYON | PARITY | CLOCAL | CREAD;
	options.c_iflag |=IGNBRK ; /* Disable XON/XOFF flow control both i/p and o/p */
if (tcsetattr(fd, TCSANOW, &options) < 0) {
        return -1;
    }

return fd;
}
void main(int argc,char *argv[])
{
FILE *fp1;
fp=popen("curl http://localhost/iec104/controller/modbusconfigcall.py","r");
fscanf(fp,"%d|%d|%d|%d",&Baud_Rate,&Data_Bits,&Stop_Bits,&Parity);
pclose(fp);
printf("%d %d %d %d\n",Baud_Rate,Data_Bits,Stop_Bits,Parity);
open_port();
while(1)
{
ab=0;
fp=popen("cat /var/www/html/iec104/model/masterstring.txt","r");
while(fgets(data,sizeof(data),fp)!=0)
{
printf("data=%s\n",data);
sscanf(data,"%x|%x|%x|%x|%x|%x|%x|%x|%x|%d",&sid,&ftype,&str1,&str2,&pt1,&pt2,&crc1,&crc2,&frm,&rowid);
printf("%x|%x|%x|%x|%x|%x|%x|%x|%x|%d\n",sid,ftype,str1,str2,pt1,pt2,crc1,crc2,frm,rowid);
sprintf(ad,"curl http://localhost/iec104/controller/mapcount.py?id=%d",rowid);
fp1=popen(ad,"r");
fscanf(fp1,"%d",&count);
pclose(fp1);
printf("count=%d\n",count);
mread(sid,ftype,str1,str2,pt1,pt2,crc1,crc2,frm,ab,rowid);
ab++;
memset(data,0,sizeof(data));
}
ab=0;
system("cp /var/www/html/iec104/controller/master1.txt /var/www/html/iec104/controller/master.txt");	
pclose(fp);
sleep(1);
}

}
int mread(int sid1,int fty1,int hadd,int ladd,int poit1,int poit2,int crc11,int crc12,int frm1,int no,int rowidd)
{	
	printf("%d|%d|%d|%d|%d|%d|%d|%d|%d|%d\n",sid1,fty1,hadd,ladd,poit1,poit2,crc11,crc12,frm1,no);	
	//printf("meterid=%d\n",id);	
	//strt1=strt1-1;	
	arr1[0]=sid1;
	arr1[1]=fty1;
	arr1[2]=hadd;
	arr1[3]=ladd;
	arr1[4]=poit1;
	arr1[5]=poit2;
	arr1[6]=crc11;
	arr1[7]=crc12;
	printf("arr=%x\n",arr1[0]);
	printf("arr=%x\n",arr1[1]);	
	printf("arr=%x\n",arr1[2]);
	printf("arr=%x\n",arr1[3]);
	printf("arr=%x\n",arr1[4]);
	printf("arr=%x\n",arr1[5]);
	printf("arr=%x\n",arr1[6]);
	printf("arr=%x\n",arr1[7]);			
	write(fd,arr1,8);
	sleep(1);		
	c=read(fd,buf,200);
	printf("buf=%x\n",buf[0]);
	printf("buf=%x\n",buf[1]);
	printf("buf=%x\n",buf[2]);
	printf("buf=%x\n",buf[3]);
	printf("buf=%x\n",buf[4]);
	printf("buf=%x\n",buf[5]);
	printf("buf=%x\n",buf[6]);
	printf("buf=%x\n",buf[7]);
	printf("buf=%x\n",buf[8]);
	printf("buf=%x\n",buf[9]);
	printf("buf=%x\n",buf[10]);
	
	if(buf[0]==arr1[0] && buf[1]==arr1[1])
	{	start=3;
		 
		printf("frm1=%d\n",frm1);
		switch(frm1)
		{
		case 1:
			repeat=buf[2];
			for(a=0;a<repeat;a++)
			{
				f=buf[start];
				for(a=7,j=j;a>=0;a--,j++)
				{
				sprintf(&buf2[j],"%d",(f>>a)&1);
				}
				strcat(buf3,buf2);
				start++;
			}
			break;
		case 2:
			repeat=buf[2]/2;
			for(a=0;a<repeat;a++)
 		 	{
 	  		for(z=1;z>=0;z--,start++)
    			{
    			u2.c2[z]=buf[start];
    			//printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);	
    			}
    			printf("a:%d\n",a);
   			printf("\r\nvalue got::%d\r\n", u2.f2);
    			i2[a]=u2.f2;
			if(no==0 && a==0)
				{
				sprintf(command,"echo -n \"%d\" > /var/www/html/iec104/controller/master1.txt",i2[a]);
				system(command); 
				}
				else
				{
				sprintf(command,"echo -n \",%d\" >> /var/www/html/iec104/controller/master1.txt",i2[a]);
				system(command);	
				}	
			}
			break;
		case 3:
			repeat=buf[2]/2;
			for(a=0;a<repeat;a++)
 	 		{
 	  		for(z=1;z>=0;z--,start++)
    			{
    			u3.c3[z]=buf[start];
    			//printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);	
    			}
    			printf("a:%d\n",a);
   			printf("\r\nvalue got::%d\r\n", u3.f3);
    			i3[a]=u3.f3;
				if(no==0 && a==0)
				{
				sprintf(command,"echo -n \"%d\" > /var/www/html/iec104/controller/master1.txt",i3[a]);
				system(command); 
				}
				else
				{
				sprintf(command,"echo -n \",%d\" >> /var/www/html/iec104/controller/master1.txt",i3[a]);
				system(command);	
				}	
			}
			break;
		case 4:
			repeat=buf[2]/4;
			for(a=0;a<repeat;a++)
 	 		{
 	  		for(z=3;z>=0;z--,start++)
    			{
    			u.c[z]=buf[start];
    			//printf("start%x\tz:%d\tu.c:%x\n",start,z,u.c);	
    			}
    			printf("a:%d\n",a);
   			printf("\r\nvalue got::%f\r\n", u.f);
    			num[a]=u.f;
				if(no==0 && a==0)
				{
				sprintf(command,"echo -n \"%f,0\" > /var/www/html/iec104/controller/master1.txt",num[a]);
				system(command); 
				}
				else
				{
				sprintf(command,"echo -n \",%f,0\" >> /var/www/html/iec104/controller/master1.txt",num[a]);
				system(command);	
				}	
			}
			for(a=0;a<count;a++)
			{
				if(a==0)
				{
				sprintf(command,"echo -n \"%f\" > /var/www/html/iec104/controller/%d.txt",num[a],rowid);
				system(command); 
				}
				else
				{
				sprintf(command,"echo -n \",%f\" >> /var/www/html/iec104/controller/%d.txt",num[a],rowid);
				system(command);	
				}		
			}
			break;
		case 5:
			repeat=buf[2]/4;
			printf("case 5\n");
   			for(a=0;a<repeat;a++)
   			{
    				for(z=1;z>=0;z--,start++) 
    				{
    				u.c[z]=buf[start];
    				}
    				for(z=3;z>=2;z--,start++)
    				{
    				u.c[z]=buf[start];
    				}
				printf("a:%d\n",a);
   				printf("\r\nvalue got::%f\r\n", u.f);
    				num[a]=u.f;
				if(no==0 && a==0)
				{
				sprintf(command,"echo -n \"%f,0\" > /var/www/html/iec104/controller/master1.txt",num[a]);
				system(command); 
				}
				else
				{
				sprintf(command,"echo -n \",%f,0\" >> /var/www/html/iec104/controller/master1.txt",num[a]);
				system(command);	
				}
				//sleep(5);	
			}
			for(a=0;a<count;a++)
			{
				if(a==0)
				{
				sprintf(command,"echo -n \"%f\" > /var/www/html/iec104/controller/%d.txt",num[a],rowid);
				system(command); 
				}
				else
				{
				sprintf(command,"echo -n \",%f\" >> /var/www/html/iec104/controller/%d.txt",num[a],rowid);
				system(command);	
				}		
			}
			break;
		default:
			printf("dont know what to do\n");
			break;
		}
		/*switch (frm1)
		{
		case 1:
			
			break;
		case 2:
			
			break;
		case 3:
			
			break;
		case 4:
			
			break;
		case 5:
			b=strt1+1;
			for(i=0;i<repeat;i++)
			{
			//sprintf(command,"sqlite3 /home/modbus_master \"update master_value set value='%f' where sadd=%d and rowid=%d\"",num[i],b,rid1);
			//printf("command=%s\n",command);
			//b=b+2;
			}

			break;
		default:
			printf("dont know what to do\n");
			break;	
		}*/	
	}   
memset(buf3,0,sizeof(buf3));
memset(buf,0,sizeof(buf));
tcflush(fd,TCIOFLUSH);
return c;
}

