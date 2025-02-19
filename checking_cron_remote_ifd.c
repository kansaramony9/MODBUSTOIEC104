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
		sprintf(command, "echo `date`' : %s' >> modbus_serial_log.txt", text);
		break;

	case 2: // sqlite modbus tcp
		sprintf(command, "echo `date`' : %s' >> modbus_tcp_thread_log.txt", text);
		break;

	case 3: // sqlite digital input
		sprintf(command, "echo `date`' : %s' >> digital_shm_log.txt", text);
		break;

	case 4: // sqlite analog input
		sprintf(command, "echo `date`' : %s' >> analog_shm_log.txt", text);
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
	int response = 0, mid, mapDeviceCount = 0, tcpDeviceCount = 0, diCardCount = 0, remoteIfdCount = 0, serialDeviceCount = 0, analogInMappedCount = 0, digitalInMappedCount = 0;
	char command[100];

	response = 0;
	////////////////////////////////////////////////
	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 'SELECT COUNT(*) as remote_ifd_count from modbus_str where connection_type = 4'", "r");
	fscanf(fsql, "%d", &remoteIfdCount);
	printf(" Total Remote IFD Mappings = %d \n", remoteIfdCount);
	pclose(fsql);

	fp = popen("pidof remote_ifd_iec104_conversion", "r");
	fscanf(fp, "%d", &response);
	pclose(fp);
	printf("pid=%d\n", response);
	if (response > 2)
	{
		if (remoteIfdCount == 0)
		{
			system("killall remote_ifd_iec104_conversion");
		}
		else
		{
			printf("its running..\n");
		}
	}
	else if (remoteIfdCount > 0) // if remote_ifd_iec104_conversion is not running and di card are present then run again
	{
		system("/home/root/remote_ifd_iec104_conversion &");
	}

	//////////////////////////////////////////
}
