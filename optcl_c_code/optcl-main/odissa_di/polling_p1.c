#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <poll.h>
#include<time.h>
    
int main(int argc, char *argv[])
{
	int fd,fd1;
	char value[2],command[250]={0},wrcommad[150]={0};
   	struct pollfd poll_gpio,poll_gpio1;
	struct timespec  tp;
	int gpiovalue=0;
	time_t curtime;
	struct tm *t;
	short int  f1=0,f2=0;
	f1=atoi(argv[2]);
	f2=atoi(argv[4]);
	// open value file
   	poll_gpio.events = POLLPRI;
	sprintf(wrcommand,"/sys/class/gpio/gpio%s/value",argv[1]);
   	fd = open(wrcommand, O_RDONLY);
   	poll_gpio.fd = fd;	
	// open value file
   	poll_gpio1.events = POLLPRI;
	sprintf(wrcommand,"/sys/class/gpio/gpio%s/value",argv[3]);
   	fd1 = open("/sys/class/gpio/gpio/value", O_RDONLY);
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
	else if(value[0]=='1' && value[1]=='0')
	{
		gpiovalue=2;
	}
	else if(value[0]=='0' && value[1]=='1')
	{
		gpiovalue=1;
	}
	else if(value[0] == 0 && value[1] ==0)
	{
		gpiovalue=3;
	}	
	printf("value=%d %d:%d:%d:%0d:%d:%d%ld\n",gpiovalue,t->tm_year+1900,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec,tp.tv_nsec/1000000);
	sprintf(command,"echo -n \"%d,%d:%d:%d:%0d:%d:%d%ld\" > /home/root/%s.txt",gpiovalue,t->tm_year+1900,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec,tp.tv_nsec/1000000,agrv[5]);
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
   	      read (fd, &value, 1);
	      lseek(fd1, 0, SEEK_SET);
   	      read (fd1, &value1, 1);	
   	      usleep(50);
	      if(value[0] =='1' && value[1] =='1')
		{
			gpiovalue=0;
		}
		else if(value[0]=='1' && value[1]=='0')
		{
			gpiovalue=2;
		}
		else if(value[0]=='0' && value[1]=='1')
		{
			gpiovalue=1;
		}
		else if(value[0] == 0 && value[1] ==0)
		{
			gpiovalue=3;
		}		
   	      printf("value=%d %d:%d:%d:%0d:%d:%d%ld\n",gpiovalue,t->tm_year+1900,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec,tp.tv_nsec/1000000);
	      sprintf(command,"echo -n \"%d,%d:%d:%d:%0d:%d:%d%ld\" > /home/root/di0.txt",gpiovalue,t->tm_year+1900,t->tm_mon+1,t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec,tp.tv_nsec/1000000);
	      system(command);	
   	   }
   	 }
    close(fd);
//close value file
    return EXIT_SUCCESS;
}
