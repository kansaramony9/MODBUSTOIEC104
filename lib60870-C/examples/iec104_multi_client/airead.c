#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int main()
{
FILE *fp;
int an1=0,j=0;
char newbuf[200];
int rowid,mapid,count=0,dble,dble1,mapidold;
fp= popen("sqlite3 /www/pages/iec104/db/iec104 'select rowid,map from card where map>0 and rowid<=5'","r");
fscanf(fp,"%d|%d",&rowid,&mapid);
pclose(fp);
//data[strlen(data)-1]='\0';
printf("rowid=%d mapid=%d\n",rowid,mapid);
while(1)
{
	fp=popen("cat /sys/bus/iio/devices/iio:device0/in_voltage6_raw","r");
	//usleep(100000);	
	fscanf(fp,"%d",&an1);
	pclose(fp);
	printf("an1=%d\n",an1);
	if(an1 > 3200)
	{
	sprintf(newbuf,"echo  -n \"1\" > /home/root/data_text/%d.txt",mapid);
	system(newbuf);
	}
	else
	{
	sprintf(newbuf,"echo  -n \"0\" > /home/root/data_text/%d.txt",mapid);
	system(newbuf);
	}
	sleep(2);
}

}
