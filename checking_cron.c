#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

int main()
{
	FILE *fp, *fsql;
	int response, mid, mapDeviceCount = 0, tcpDeviceCount = 0, serialDeviceCount = 0;
	char command[100];

	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 'SELECT COUNT(*) as map_count from map'", "r");
	fscanf(fsql, "%d", &mapDeviceCount);
	printf(" Total mapped devices = %d \n", mapDeviceCount);
	pclose(fsql);

	fp = popen("pidof multi_server", "r");
	fscanf(fp, "%d", &response);
	pclose(fp);
	printf("pid=%d\n", response);
	if (response > 2)
	{
		printf("its running..\n");
		fp = popen("cat /home/root/runnning.txt", "r");
		fscanf(fp, "%d", &mid);
		pclose(fp);
		printf("mid=%d\n", mid);
		if (mid == 0 || mapDeviceCount == 0)
		{
			sprintf(command, "kill -9 %d", response);
			system(command);
			system("killall multi_server");
			sleep(2);
			if (mapDeviceCount > 0)
			{
				system("echo `date` : \"Killed and starting program multi_server\" >> /home/root/log.txt ");
				system("/home/root/multi_server &");
			}
		}
		else
		{
			system("echo \"0\" > /home/root/runnning.txt");
		}
	}
	else if (mapDeviceCount > 0)
	{
		system("echo `date` : \"Program already stopped so starting multi_server\" >> /home/root/log.txt ");

		system("/home/root/multi_server &");
	}
	response = 0;
	/////////////////////////////////////////////////
	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 'SELECT COUNT(*) as serial_device from modbus_str'", "r");
	fscanf(fsql, "%d", &serialDeviceCount);
	printf(" Total serial devices = %d \n", serialDeviceCount);
	pclose(fsql);

	fp = popen("pidof sqlite_file_read", "r");
	fscanf(fp, "%d", &response);
	pclose(fp);
	printf("pid=%d\n", response);
	if (response > 2)
	{
		if (serialDeviceCount == 0)
		{
			system("echo `date` : \"No device found. Killing sqlite_file_read program\" >> /home/root/log.txt ");
			system("killall sqlite_file_read");
		}
		else
		{
			printf("its running..\n");
		}
	}
	else if (serialDeviceCount > 0) //if modbus_tcp is not running and devices are present then run again
	{
		system("echo `date` : \"Program already stopped so starting sqlite_file_read program\" >> /home/root/log.txt ");
		system("/home/root/sqlite_file_read &");
	}
	response = 0;
	////////////////////////////////////////////////
}
