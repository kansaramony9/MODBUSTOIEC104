#include<stdio.h>
#include<string.h>
#include<stdlib.h>
int main()
{
char buffer[200],command[500];
FILE *fp;
int i=0,add,point;
fp=popen("sqlite3 /var/www/html/iec104/db/iec104 'select mapid,slave_type,object_address,points,group_id,periodic_level,device from map'","r");
while(fgets(buffer,sizeof(buffer),fp)!= 0)
{	
	buffer[strlen(buffer)-1]='\0';
	if(i==0)	
	{	//buffer[strlen(buffer)]='\0';
		sprintf(command,"echo \"%s\" > /var/www/html/iec104/data_text/iec104string.txt",buffer);	
		system(command);
	}
	else
	{
		sprintf(command,"echo \"%s\" >> /var/www/html/iec104/data_text/iec104string.txt",buffer);
		system(command);
	}
	i++;
}
pclose(fp);
i=0;
fp=popen("sqlite3 /var/www/html/iec104/db/iec104 'select mapid,percentage,slave_type,object_address,points,event_log from map'","r");
while(fgets(buffer,sizeof(buffer),fp)!= 0)
{	
	buffer[strlen(buffer)-1]='\0';
	if(i==0)	
	{	//buffer[strlen(buffer)]='\0';
		sprintf(command,"echo \"%s\" > /var/www/html/iec104/data_text/perofchange.txt",buffer);	
		system(command);
	}
	else
	{
		sprintf(command,"echo \"%s\" >> /var/www/html/iec104/data_text/perofchange.txt",buffer);
		system(command);
	}
	i++;
}
fp=popen("sqlite3 /var/www/html/iec104/db/iec104 'select object_address,points from map'","r");
while(fgets(buffer,sizeof(buffer),fp)!= 0)
{	
	buffer[strlen(buffer)-1]='\0';
	//printf("buffer=%s\n",buffer);
	sscanf(buffer,"%d|%d",&add,&point);
	printf("%d|%d\n",add,point);
	// while(point>0)
	// {
	sprintf(command,"echo -n \"0\" > /var/www/html/iec104/data_text/%d.txt",add);
	system(command);
	// add++;
	// point--;		
	// }

}
pclose(fp);
}
