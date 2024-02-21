#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>
/**
 * @brief inserts text to log file for given program no:-
 *	1: sqlite modbus serial
 *	2: sqlite modbus tcp
 *	3: sqlite digital input
 *	4: sqlite analog input
 *	5: iec104 multi server
 * -1: log.txt
 * @param text string to be logged
 * @param no program no to which string to be stored
 * @return function
 */
void insertToLog(char *text, int no)
{

	char command[500] = {0};

	switch (no)
	{
	case 1: // sqlite modbus serial
		sprintf(command, "echo `date`' : %s' >> modbus_serial1_log.txt", text);
		break;

	case 2: // sqlite modbus tcp
		sprintf(command, "echo `date`' : %s' >> modbus_tcp_thread_log.txt", text);
		break;

	case 3: // sqlite digital input
		sprintf(command, "echo `date`' : %s' >> digital_shm_log.txt", text);
		break;

	case 4: // sqlite analog input
		sprintf(command, "echo `date`' : %s' >> sqlite_analog_log.txt", text);
		break;

	case 5: // iec104 multi server
		sprintf(command, "echo `date`' : %s' >> multi_server_log.txt", text);
		break;

	default:
		sprintf(command, "echo `date`' : %s' >> log.txt", text);
		break;
	}
	system(command);
}
int main()
{
	FILE *fp, *fsql;
	int response = 0, mid, mapDeviceCount = 0, tcpDeviceCount = 0, serialDeviceCount = 0, analogInMappedCount = 0, digitalInMappedCount = 0;
	char command[100];

	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 'SELECT COUNT(*) as map_count from map'", "r");
	fscanf(fsql, "%d", &mapDeviceCount);
	printf(" Total mapped devices = %d \n", mapDeviceCount);
	pclose(fsql);

	fp = popen("pidof multi_server_shm", "r");
	fscanf(fp, "%d", &response);
	pclose(fp);
	printf("pid=%d\n", response);
	if (response > 2)
	{
		printf("its running..\n");
		// fp = popen("cat /home/root/runnning.txt", "r");
		// fscanf(fp, "%d", &mid);
		// pclose(fp);
		// printf("mid=%d\n", mid);
		// if (mid == 0 || mapDeviceCount == 0)
		// {
		// 	insertToLog("Killing process since no device is available or running.txt is 0.", 5);
		// 	sprintf(command, "kill -9 %d", response);
		// 	system(command);
		// 	system("killall multi_server_shm");
		// 	sleep(2);
		// 	if (mapDeviceCount > 0)
		// 	{
		// 		system("echo `date`''");
		// 		system("/home/root/multi_server_shm &");
		// 		insertToLog("Process is killed.So starting again.", 5);
		// 	}
		// }
		// else /* Set running status to 0 every minute for multi_server_shm iec104 */
		// {
		// 	system("echo \"0\" > /home/root/runnning.txt");
		// }
	}
	else if (mapDeviceCount > 0)
	{
		insertToLog("Program is stopped ! So starting again.", 5);
		system("/home/root/multi_server_shm &");
	}
	response = 0;
	/////////////////////////////////////////////////
	/* Modbus Serial 1 */
	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 'SELECT COUNT(*) as serial_device from modbus_str where connection_type = 1'", "r");
	fscanf(fsql, "%d", &serialDeviceCount);
	printf(" Total serial devices = %d \n", serialDeviceCount);
	pclose(fsql);

	fp = popen("pidof modbus_serial1", "r");
	fscanf(fp, "%d", &response);
	pclose(fp);
	printf("pid=%d\n", response);
	if (response > 2)
	{
		if (serialDeviceCount == 0)
		{
			system("killall modbus_serial1");
		}
		else
		{
			printf("its running..\n");
		}
	}
	else if (serialDeviceCount > 0) // if modbus_serial1 is not running and devices are present then run again
	{
		system("/home/root/modbus_serial1 &");
	}
	response = 0;
	/////////////////////////////////////////////////
	/* Modbus Serial 2 */
	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 'SELECT COUNT(*) as serial_device from modbus_str where connection_type = 2'", "r");
	fscanf(fsql, "%d", &serialDeviceCount);
	printf(" Total serial devices = %d \n", serialDeviceCount);
	pclose(fsql);

	fp = popen("pidof modbus_serial2", "r");
	fscanf(fp, "%d", &response);
	pclose(fp);
	printf("pid=%d\n", response);
	if (response > 2)
	{
		if (serialDeviceCount == 0)
		{
			system("killall modbus_serial2");
		}
		else
		{
			printf("its running..\n");
		}
	}
	else if (serialDeviceCount > 0) // if modbus_serial2 is not running and devices are present then run again
	{
		system("/home/root/modbus_serial2 &");
	}
	response = 0;
	/////////////////////////////////////////////////
	/* Modbus Serial 3 */
	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 'SELECT COUNT(*) as serial_device from modbus_str where connection_type = 3'", "r");
	fscanf(fsql, "%d", &serialDeviceCount);
	printf(" Total serial devices = %d \n", serialDeviceCount);
	pclose(fsql);

	fp = popen("pidof modbus_serial3", "r");
	fscanf(fp, "%d", &response);
	pclose(fp);
	printf("pid=%d\n", response);
	if (response > 2)
	{
		if (serialDeviceCount == 0)
		{
			system("killall modbus_serial3");
		}
		else
		{
			printf("its running..\n");
		}
	}
	else if (serialDeviceCount > 0) // if modbus_serial3 is not running and devices are present then run again
	{
		system("/home/root/modbus_serial3 &");
	}
	response = 0;
	/////////////////////////////////////////////////
	/* Modbus Serial 4 */
	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 'SELECT COUNT(*) as serial_device from modbus_str where connection_type = 4'", "r");
	fscanf(fsql, "%d", &serialDeviceCount);
	printf(" Total serial devices = %d \n", serialDeviceCount);
	pclose(fsql);

	fp = popen("pidof modbus_serial4", "r");
	fscanf(fp, "%d", &response);
	pclose(fp);
	printf("pid=%d\n", response);
	if (response > 2)
	{
		if (serialDeviceCount == 0)
		{
			system("killall modbus_serial4");
		}
		else
		{
			printf("its running..\n");
		}
	}
	else if (serialDeviceCount > 0) // if modbus_serial4 is not running and devices are present then run again
	{
		system("/home/root/modbus_serial4 &");
	}
	response = 0;
	////////////////////////////////////////////////
	/* Modbus TCP */
	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 'SELECT COUNT(*) as tcp_device from modbus_str where connection_type = 5'", "r");
	fscanf(fsql, "%d", &tcpDeviceCount);
	printf(" Total tcp devices = %d \n", tcpDeviceCount);
	pclose(fsql);

	fp = popen("pidof modbus_tcp_thread", "r");
	fscanf(fp, "%d", &response);
	pclose(fp);
	printf("pid=%d\n", response);
	if (response > 2)
	{
		if (tcpDeviceCount == 0)
		{
			system("killall modbus_tcp_thread");
		}
		else
		{
			printf("its running..\n");
		}
	}
	else if (tcpDeviceCount > 0) // if modbus_tcp is not running and devices are present then run again
	{
		system("/home/root/modbus_tcp_thread &");
	}
	response = 0;
	//////////////////////////////////////////
	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 'SELECT COUNT(*) FROM card WHERE map!=0 AND rowid <= 2;'", "r");
	fscanf(fsql, "%d", &analogInMappedCount);
	printf(" \n Total analog input mapped devices = %d \n", analogInMappedCount);
	pclose(fsql);

	fp = popen("pidof sqlite_analog", "r");
	fscanf(fp, "%d", &response);
	pclose(fp);
	printf("pid=%d\n", response);
	if (response > 2)
	{
		if (analogInMappedCount == 0)
		{
			system("killall sqlite_analog");
		}
		else
		{
			printf("its running..\n");
		}
	}
	else if (analogInMappedCount > 0) // if modbus_tcp is not running and devices are present then run again
	{
		system("/home/root/sqlite_analog &");
	}
	response = 0;
	//////////////////////////////////////////
	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 'SELECT COUNT(*) FROM card WHERE map!=0 AND rowid >= 3;'", "r");
	fscanf(fsql, "%d", &digitalInMappedCount);
	printf(" \n Total digital input mapped devices = %d \n", digitalInMappedCount);
	pclose(fsql);

	fp = popen("pidof digital_shm", "r");
	fscanf(fp, "%d", &response);
	pclose(fp);
	printf("pid=%d\n", response);
	if (response > 2)
	{
		if (digitalInMappedCount == 0)
		{
			system("killall digital_shm");
		}
		else
		{
			printf("its running..\n");
		}
	}
	else if (digitalInMappedCount > 0) // if modbus_tcp is not running and devices are present then run again
	{
		system("/home/root/digital_shm &");
	}
	response = 0;
}
