#include<stdio.h>
#include<stdlib.h>
#include<sys/ioctl.h>
#include<unistd.h>
int main()
{
	FILE *fp, *fsql;
	int response,mid,mapDeviceCount = 0,tcpDeviceCount = 0,serialDeviceCount = 0;
	char command[100];

	fsql=popen("sqlite3 /www/pages/iec104/db/iec104 'SELECT COUNT(*) as map_count from map'","r");
	fscanf(fsql,"%d",&mapDeviceCount);
	printf(" Total mapped devices = %d \n",mapDeviceCount);
	pclose(fsql);

	fp= popen("pidof multi_server","r");
	fscanf(fp,"%d",&response);
	pclose(fp);
	printf("pid=%d\n",response);
	if(response > 2)
	{
		printf("its running..\n");
		fp=popen("cat /home/root/runnning.txt","r");
		fscanf(fp,"%d",&mid);
		pclose(fp);
		printf("mid=%d\n",mid);
		if(mid == 0 || mapDeviceCount == 0)
		{
			sprintf(command,"kill -9 %d",response);
			system(command);
			system("killall multi_server");
			sleep(2);
			if(mapDeviceCount > 0){
				system("/home/root/multi_server &");
			}
		}
		else
		{
			system("echo \"0\" > /home/root/runnning.txt");
		}
	} 
	else if(mapDeviceCount > 0)
	{
		system("/home/root/multi_server &");
	}
	response=0;
	/////////////////////////////////////////////////
	fsql=popen("sqlite3 /www/pages/iec104/db/iec104 'SELECT COUNT(*) as serial_device from modbus_str where connection_type = 1'","r");
	fscanf(fsql,"%d",&serialDeviceCount);
	printf(" Total serial devices = %d \n",serialDeviceCount);
	pclose(fsql);

	fp= popen("pidof sqlite_modbus_serial","r");
	fscanf(fp,"%d",&response);
	pclose(fp);
	printf("pid=%d\n",response);
	if(response > 2)
	{
		if(serialDeviceCount == 0){
			system("killall sqlite_modbus_serial");
		}else{
			printf("its running..\n");	
		}
	} 
	else if(serialDeviceCount > 0) //if modbus_tcp is not running and devices are present then run again
	{
		system("/home/root/sqlite_modbus_serial &");
	}
	response=0;
	////////////////////////////////////////////////
	fsql=popen("sqlite3 /www/pages/iec104/db/iec104 'SELECT COUNT(*) as tcp_device from modbus_str where connection_type = 2'","r");
	fscanf(fsql,"%d",&tcpDeviceCount);
	printf(" Total tcp devices = %d \n",tcpDeviceCount);
	pclose(fsql);

	fp= popen("pidof sqlite_modbus_tcp","r");
	fscanf(fp,"%d",&response);
	pclose(fp);
	printf("pid=%d\n",response);
	if(response > 2)
	{
		if(tcpDeviceCount == 0){
			system("killall sqlite_modbus_tcp");
		}else{
			printf("its running..\n");	
		}
	} 
	else if(tcpDeviceCount > 0) //if modbus_tcp is not running and devices are present then run again
	{
		system("/home/root/sqlite_modbus_tcp &");
	}
	response=0;
	//////////////////////////////////////////
}
