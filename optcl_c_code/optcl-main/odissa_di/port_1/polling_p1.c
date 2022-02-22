#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <poll.h>
#include<time.h>
#include<string.h>    
int main(int argc, char *argv[])
{
	int fd,fd1;
	char value[2],command[250]={0},wrcommand[150]={0},temp[20],temp1[10];
   	struct pollfd poll_gpio,poll_gpio1;
	struct timespec  tp;
	int gpiovalue=0,secall=0;
	time_t curtime;
	struct tm *t;
	short int  f1=0,f2=0;
	int check = 0;
	check=atoi(argv[1]);
	printf("check =%d\n",check);
	if(check==1)
	{
		// open value file
		poll_gpio.events = POLLPRI;
		sprintf(wrcommand,"/sys/class/gpio/gpio%s/value",argv[2]);
   		fd = open(wrcommand, O_RDONLY);
   		poll_gpio.fd = fd;	
		poll (&poll_gpio, 1, -1);
   		read (fd, &value[0], 1);
		clock_gettime(CLOCK_REALTIME,&tp);
 		curtime = tp.tv_sec;
 		t = localtime(&curtime);
		if(value[0] =='1' )
		{
			gpiovalue=0;			
		}
		else
		{
			gpiovalue=1;			
		}
		sprintf(temp,"%d%ld",t->tm_sec,tp.tv_nsec/1000000);
		printf("temp=%s\n",temp);
		sscanf(temp,"%d",&secall);
		sprintf(temp1,"%x",secall);
		if(strlen(temp1)==4)
		{
			sprintf(command,"echo -n \"%d,%d:%d:%d:%0d:%d:%c%c:%c%c\" > /www/pages/iec104/data_text/di%s.txt",gpiovalue,(t->tm_year+1900)-2000,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min,temp1[0],temp1[1],temp1[2],temp1[3],argv[3]);
		}
		else if(strlen(temp1)==3)
		{
			sprintf(command,"echo -n \"%d,%d:%d:%d:%0d:%d:%c:%c%c\" > /www/pages/iec104/data_text/di%s.txt",gpiovalue,(t->tm_year+1900)-2000,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min,temp1[0],temp1[1],temp1[2],argv[3]);
		}
		else if(strlen(temp1)==2)
		{
			sprintf(command,"echo -n \"%d,%d:%d:%d:%0d:%d:0:%c%c\" > /www/pages/iec104/data_text/di%s.txt",gpiovalue,(t->tm_year+1900)-2000,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min,temp1[0],temp1[1],argv[3]);
		}
		system(command);
		sprintf(command,"echo -n \"%c\" > /www/pages/iec104/data_text/%s.txt",value[0],argv[4]);
  		printf("command=%s\n",command);	
		system(command);	
		while (1)
   		{
   			poll (&poll_gpio, 1, -1);
   			if ((poll_gpio.revents & POLLPRI) == POLLPRI)
   	   		{
	      			clock_gettime(CLOCK_REALTIME,&tp);
 	      			curtime = tp.tv_sec;
 	      			t = localtime(&curtime);	
   	      			lseek(fd, 0, SEEK_SET);
   	      			read (fd, &value[0], 1);
	 			usleep(100);
	      			if(value[0] =='1' )
				{
					gpiovalue=0;			
				}
				else if(value[0]== '0')
				{
					gpiovalue=1;			
				}
				sprintf(temp,"%d%ld",t->tm_sec,tp.tv_nsec/1000000);
				printf("temp=%s\n",temp);
				sscanf(temp,"%d",&secall);
				sprintf(temp1,"%x",secall);
				if(strlen(temp1)==4)
				{
					sprintf(command,"echo -n \"%d,%d:%d:%d:%0d:%d:%c%c:%c%c\" > /www/pages/iec104/data_text/di%s.txt",gpiovalue,(t->tm_year+1900)-2000,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min,temp1[0],temp1[1],temp1[2],temp1[3],argv[3]);
				}
				else if(strlen(temp1)==3)
				{
					sprintf(command,"echo -n \"%d,%d:%d:%d:%0d:%d:%c:%c%c\" > /www/pages/iec104/data_text/di%s.txt",gpiovalue,(t->tm_year+1900)-2000,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min,temp1[0],temp1[1],temp1[2],argv[3]);
				}
				else if(strlen(temp1)==2)
				{
					sprintf(command,"echo -n \"%d,%d:%d:%d:%0d:%d:0:%c%c\" > /www/pages/iec104/data_text/di%s.txt",gpiovalue,(t->tm_year+1900)-2000,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min,temp1[0],temp1[1],argv[3]);
				}
				printf("command=%s\n",command);
				system(command);
				sprintf(command,"echo -n \"%c\" > /www/pages/iec104/data_text/%s.txt",value[0],argv[4]);
  				printf("command=%s\n",command);	
				system(command);	
	  		}
		memset(command,0,sizeof(command));	
   	 	}
   	 	close(fd);
	}
	else if(check==2)
	{
	f1=atoi(argv[3]);
	f2=atoi(argv[5]);
	// open value file
   	poll_gpio.events = POLLPRI;
	sprintf(wrcommand,"/sys/class/gpio/gpio%s/value",argv[2]);
   	fd = open(wrcommand, O_RDONLY);
   	poll_gpio.fd = fd;	
	// open value file
   	poll_gpio1.events = POLLPRI;
	sprintf(wrcommand,"/sys/class/gpio/gpio%s/value",argv[4]);
   	fd1 = open(wrcommand, O_RDONLY);
   	poll_gpio1.fd = fd1;
   	/////////////////////////
	poll (&poll_gpio, 1, -1);
   	read (fd, &value[f1], 1);
	poll (&poll_gpio1, 1, -1);
   	read (fd1, &value[f2], 1);
   	// wait for interrupt
	clock_gettime(CLOCK_REALTIME,&tp);
 	curtime = tp.tv_sec;
 	t = localtime(&curtime);
	if(value[0] =='1' && value[1] =='1')
	{
		gpiovalue=0;
	}
	else if(value[0]=='0' && value[1]=='1')
	{
		gpiovalue=2;
	}
	else if(value[0]=='1' && value[1]=='0')
	{
		gpiovalue=1;
	}
	else if(value[0] == '0' && value[1] =='0')
	{
		gpiovalue=3;
	}	
	printf("value=%d %d:%d:%d:%0d:%d:%d%ld\n",gpiovalue,t->tm_year+1900,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec,tp.tv_nsec/1000000);
	sprintf(temp,"%d%ld",t->tm_sec,tp.tv_nsec/1000000);
	printf("temp=%s\n",temp);
	sscanf(temp,"%d",&secall);
	sprintf(temp1,"%x",secall);

	if(strlen(temp1)==4)
	{
	sprintf(command,"echo -n \"%d,%d:%d:%d:%0d:%d:%c%c:%c%c\" > /www/pages/iec104/data_text/di%s.txt",gpiovalue,(t->tm_year+1900)-2000,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min,temp1[0],temp1[1],temp1[2],temp1[3],argv[6]);
	}
	else if(strlen(temp1)==3)
	{
	sprintf(command,"echo -n \"%d,%d:%d:%d:%0d:%d:%c:%c%c\" > /www/pages/iec104/data_text/di%s.txt",gpiovalue,(t->tm_year+1900)-2000,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min,temp1[0],temp1[1],temp1[2],argv[6]);
	}
	else if(strlen(temp1)==2)
	{
	sprintf(command,"echo -n \"%d,%d:%d:%d:%0d:%d:0:%c%c\" > /www/pages/iec104/data_text/di%s.txt",gpiovalue,(t->tm_year+1900)-2000,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min,temp1[0],temp1[1],argv[6]);
	}
		
	system(command);
	sprintf(command,"echo -n \"%c\" > /www/pages/iec104/data_text/%s.txt",value[f1],argv[7]);
  	printf("command=%s\n",command);	
	system(command);	
   	while (1)
   	{
   	   poll (&poll_gpio, 1, -1);
   	   if ((poll_gpio.revents & POLLPRI) == POLLPRI)
   	   {
	      clock_gettime(CLOCK_REALTIME,&tp);
 	      curtime = tp.tv_sec;
 	      t = localtime(&curtime);	
   	      lseek(fd, 0, SEEK_SET);
   	      read (fd, &value[f1], 1);
	      lseek(fd1, 0, SEEK_SET);
   	      read (fd1, &value[f2], 1);	
   	      usleep(100);
	      if(value[0] =='1' && value[1] =='1')
		{
			gpiovalue=0;
		}
		else if(value[0]=='0' && value[1]=='1')
		{
			gpiovalue=2;
		}
		else if(value[0]=='1' && value[1]=='0')
		{
			gpiovalue=1;
		}
		else if(value[0] == '0' && value[1] =='0')
		{
			gpiovalue=3;
		}		
   	      //printf("value=%d %d:%d:%d:%0d:%d:%d%ld\n",gpiovalue,t->tm_year+1900,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec,tp.tv_nsec/1000000);
		sprintf(temp,"%d%ld",t->tm_sec,tp.tv_nsec/1000000);
		printf("temp=%s\n",temp);
	     	sscanf(temp,"%d",&secall);
		printf("secall=%d\n",secall);
		sprintf(temp1,"%x",secall);
		if(strlen(temp1)==4)
		{
		sprintf(command,"echo -n \"%d,%d:%d:%d:%0d:%d:%c%c:%c%c\" > /www/pages/iec104/data_text/di%s.txt",gpiovalue,(t->tm_year+1900)-2000,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min,temp1[0],temp1[1],temp1[2],temp1[3],argv[6]);
		}
		else if(strlen(temp1)==3)
		{
		sprintf(command,"echo -n \"%d,%d:%d:%d:%0d:%d:0%c:%c%c\" > /www/pages/iec104/data_text/di%s.txt",gpiovalue,(t->tm_year+1900)-2000,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min,temp1[0],temp1[1],temp1[2],argv[6]);
		}
		else if(strlen(temp1)==2)
		{
		sprintf(command,"echo -n \"%d,%d:%d:%d:%0d:%d:00:%c%c\" > /www/pages/iec104/data_text/di%s.txt",gpiovalue,(t->tm_year+1900)-2000,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min,temp1[0],temp1[1],argv[6]);
		}
	      printf("command=%s\n",command);	
	      system(command);	
	      sprintf(command,"echo -n \"%c\" > /www/pages/iec104/data_text/%s.txt",value[f1],argv[7]);
	      printf("command=%s\n",command);	 
	      system(command);		
		     //memset(command,0,sizeof(command));	
	  }
		memset(command,0,sizeof(command));	
   	 }
    close(fd);
   }
//close value file
    return EXIT_SUCCESS;
}
