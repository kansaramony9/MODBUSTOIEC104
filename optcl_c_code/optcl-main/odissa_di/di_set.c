#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
int main()
{
FILE *fp,*fp1;
int i=0,j=0;;
char buffer[200],temp[50],command[200];
char data[200]={0},check[50]={0};
int rowid[2],mapid=0,response=0,count=0;;
int gpiovalue=0,gpiovalue1=0;
fp= popen("sqlite3 /www/pages/iec104/db/iec104 'select map from card where map!=0 and type=1'","r");
while(fgets(temp,sizeof(temp),fp)!=0)	
{
	printf("temp=%s\n",temp);
	strcat(data,temp);
}
pclose(fp);
for(i=0;data[i]!='\0';i++,j++)
{	
	temp[j] = data[i];
	printf("data[i]=%d\n",data[i]);
	if(temp[j]== '\n')
	{	
		temp[j]='\0';
		sscanf(temp,"%d",&mapid);
		printf("mapid=%d\n",mapid);
		sprintf(buffer,"sqlite3 /www/pages/iec104/db/iec104 \'select count(*) from card where map=%d\'",mapid);
		fp1= popen(buffer,"r");
		fscanf(fp1,"%d",&count);
		pclose(fp1);
		printf("count=%d\n",count);
		if(count==1)
		{
			sprintf(buffer,"sqlite3 /www/pages/iec104/db/iec104 \'select rowid,gpio from card where map=%d order by rowid asc limit 1\'",mapid);
			fp1= popen(buffer,"r");
			fscanf(fp1,"%d|%d",&rowid[0],&gpiovalue);
			pclose(fp1);
			sprintf(command,"/home/root/di%d 1 %d %d %d &",rowid[0],gpiovalue,mapid,rowid[0]);
			printf("exe2=%s\n",command);			
			system(command);	
		}
		else if(count==2)
		{	
			sprintf(buffer,"sqlite3 /www/pages/iec104/db/iec104 \'select rowid,gpio from card where map=%d order by rowid asc limit 1\'",mapid);
			printf("buffer=%s\n",buffer);
			fp1=popen(buffer,"r");
			fscanf(fp1,"%d|%d",&rowid[0],&gpiovalue);
			pclose(fp1);
			sprintf(buffer,"sqlite3 /www/pages/iec104/db/iec104 \'select rowid,gpio from card where map=%d order by rowid desc limit 1\'",mapid);
			fp1= popen(buffer,"r");
			fscanf(fp1,"%d|%d",&rowid[1],&gpiovalue1);
			pclose(fp1);
			response=0;
//////////////////////////////////////////////////////////////////////	
			sprintf(check,"pidof di%d",rowid[0]);
			fp= popen(check,"r");
			fscanf(fp,"%d",&response);
			pclose(fp);
			printf("pid=%d\n",response);
			if(response > 2)
			{
				printf("its running..\n");	
			} 
			else
			{
				sprintf(command,"/home/root/di%d 2  %d 0 %d 1 %d %d &",rowid[0],gpiovalue,gpiovalue1,mapid,rowid[0]);
				printf("exe2=%s\n",command);			
				system(command);
			}
//////////////////////////////////////////////////////////////////////	
			response=0;			
			sprintf(check,"pidof di%d",rowid[1]);
			fp= popen(check,"r");
			fscanf(fp,"%d",&response);
			pclose(fp);
			printf("pid=%d\n",response);
			if(response > 2)
			{
					printf("its running..\n");	
			} 
			else
			{
				sprintf(command,"/home/root/di%d 2 %d 1 %d 0 %d %d &",rowid[1],gpiovalue1,gpiovalue,mapid,rowid[1]);
				printf("exe2=%s\n",command);
				system(command);
			}
		}
		j=-1;
		sleep(1);
		memset(temp,0,sizeof(temp));
	}
}	
}
