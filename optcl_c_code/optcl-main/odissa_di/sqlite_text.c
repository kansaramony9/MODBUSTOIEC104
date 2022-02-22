#include<stdio.h>
#include<string.h>
#include<stdlib.h>
int main()
{
char buffer[200],command[500],temp[20];
FILE *fp,*fp1;
int i=0,add,point;
int mapid,stype,objadd,groupid,plevel;
fp=popen("sqlite3 /www/pages/iec104/db/iec104 'select mapid,slave_type,object_address,points,group_id,periodic_level from map'","r");
while(fgets(buffer,sizeof(buffer),fp)!= 0)
{	
	buffer[strlen(buffer)-1]='\0';
	sscanf(buffer,"%d|%d",&mapid,&stype);
	printf("mapid=%d\n",mapid);
	sprintf(command,"sqlite3 /www/pages/iec104/db/iec104 'select gpio from card where map=%d order by rowid asc limit 1'",mapid);
	fp1=popen(command,"r");
	fscanf(fp1,"%s",temp);
	pclose(fp1);
	strcat(buffer,"|");
	strcat(buffer,temp);
	memset(temp,0,sizeof(memset));	
	sprintf(command,"sqlite3 /www/pages/iec104/db/iec104 'select gpio from card where map=%d order by rowid desc limit 1'",mapid);
	fp1=popen(command,"r");
	fscanf(fp1,"%s",temp);
	pclose(fp1);
	strcat(buffer,"|");
	strcat(buffer,temp);
	printf("buffer=%s\n",buffer);	
	if(i==0)	
	{	//buffer[strlen(buffer)]='\0';
		sprintf(command,"echo \"%s\" > /www/pages/iec104/data_text/iec104string.txt",buffer);	
		system(command);
	}
	else
	{
		sprintf(command,"echo \"%s\" >> /www/pages/iec104/data_text/iec104string.txt",buffer);
		system(command);
	}
	i++;
}
pclose(fp);
i=0;
fp=popen("sqlite3 /www/pages/iec104/db/iec104 'select mapid,percentage,slave_type,object_address,points from map'","r");
while(fgets(buffer,sizeof(buffer),fp)!= 0)
{	
	buffer[strlen(buffer)-1]='\0';
	if(i==0)	
	{	//buffer[strlen(buffer)]='\0';
		sprintf(command,"echo \"%s\" > /www/pages/iec104/data_text/perofchange.txt",buffer);	
		system(command);
	}
	else
	{
		sprintf(command,"echo \"%s\" >> /www/pages/iec104/data_text/perofchange.txt",buffer);
		system(command);
	}
	i++;
}
fp=popen("sqlite3 /www/pages/iec104/db/iec104 'select object_address,points from map'","r");
while(fgets(buffer,sizeof(buffer),fp)!= 0)
{	
	buffer[strlen(buffer)-1]='\0';
	//printf("buffer=%s\n",buffer);
	sscanf(buffer,"%d|%d",&add,&point);
	printf("%d|%d\n",add,point);
	while(point>0)
	{
	sprintf(command,"echo -n \"0\" > /www/pages/iec104/data_text/%d.txt",add);
	system(command);
	add++;
	point--;		
	}

}
pclose(fp);
}
