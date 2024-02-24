#include <stdio.h> /* Standard input/output definitions */
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>	 /* String function definitions */
#include <unistd.h>	 /* UNIX standard function definitions */
#include <fcntl.h>	 /* File control definitions */
#include <errno.h>	 /* Error number definitions */
#include <termios.h> /* POSIX terminal control definitions */
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "modbusIEC104Common.h"

union
{
	unsigned char c[4];
	signed short int short_data_signed;
	unsigned short int short_data_unsigned;
	signed int big_data_signed;
	unsigned int big_data_unsigned;
} u2;
union
{
	unsigned char c[4];
	float f;
} u;

int fd;
int mread(char[], int, int, int, int, int, float, float);
int getMappedDeviceCount();
int writeToIEC104ShareMem(int addr, int value);

void main(int argc, char *argv[])
{
	FILE *fp;
	// char data[150]={0};
	char channelName[5] = {0};
	float slope = 0, b_yintercept = 0;
	int rowid = 0, map = 0, objAdd = 0, asdu = 0, point = 0, aidiMappedCount = 0, i = 0;
	char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT card.channel,card.rowid,map.mapid,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM card LEFT OUTER JOIN map ON card.map = map.mapid WHERE card.map != 0 AND card.rowid <= 2;\';";

	aidiMappedCount = getMappedDeviceCount();
	printf("\n Total AIDI Mapped Device Count = %d\n", aidiMappedCount);
	char modbusStr[aidiMappedCount][200];
	// char modbusStr[aidiMappedCount][200];

	fp = popen(command, "r");
	while (fgets(modbusStr[i], sizeof(modbusStr[i]), fp) != 0)
	{
		printf("\naidi Str=%s", modbusStr[i]);
		i++;
	}
	pclose(fp);

	// system("cp /www/pages/iec104/data_text/master1.txt /www/pages/iec104/data_text/master.txt");
	// system("/home/root/spamconversatio &");
	//  pclose(fp);
	while (1)
	{
		i = 0;
		while (i != aidiMappedCount)
		{
			printf("===================\n\n Str %d = ", i + 1);
			sscanf(modbusStr[i], "%5[^|]|%d|%d|%d|%d|%f|%f", channelName, &rowid, &map, &objAdd, &asdu, &point, &b_yintercept, &slope);
			printf("\n Reading Channel %s", channelName);
			printf("%s|%d|%d|%d|%d|%d|%f|%f\n", channelName, rowid, map, objAdd, asdu, point, b_yintercept, slope);
			mread(channelName, rowid, map, objAdd, asdu, point, b_yintercept, slope);
			// memset(data, 0, sizeof(data));
			i++;
			objAdd = 0;
			asdu = 0;
			point = 0;
			b_yintercept = 0;
			slope = 0;
		}

		usleep(300000);
	}
}

int mread(char channelName[], int rowid, int map, int objAdd, int asdu, int point, float b_yintercept, float slope)
{

	int c = 0, i = 0;
	int start = 0, repeat = 0, a = 0, z = 0, rowidd = -1, sampleRate = 1;
	float x1[160];
	float x = 0.0, result;
	char command[300] = {0};
	FILE *fp;

	printf("\n * MREAD %s* \n", channelName);

	// sprintf(command,"cat /sys/bus/iio/devices/iio\\:device0/in_voltage0_raw");
	if (strcmp(channelName, "AI-1") == 0)
	{
		sprintf(command, "cat /sys/bus/iio/devices/iio\\:device0/in_voltage9_raw");
	}
	else if (strcmp(channelName, "AI-2") == 0)
	{
		sprintf(command, "cat /sys/bus/iio/devices/iio\\:device0/in_voltage0_raw");
	}

	printf("\n Command = %s", command);

	for (i = 0; i < sampleRate; i++)
	{
		fp = popen(command, "r");
		fscanf(fp, "%f", &x1[i]);
		pclose(fp);
		x = x + x1[i];
	}

	x = (x / sampleRate);

	printf("\n %s Average X = %f\n", channelName, x);

	writeToIEC104ShareMem(ANALOG_STATUS_SHEM_START_ADDR + rowid, x);

	/* NEW CODE FOR READING ANALOG VALUE AND CONVERTING TO DIGITAL ON IEC104 */
	if (x >= 3900)
	{
		/* When Analog is connected at 3.2 V */
		result = 1;
	}
	else
	{
		/* When  Analog is open channel */
		result = 0;
	}

	if (map)
	{
		/* Writing Digital Input value(Single Point / Double Point) to IEC104 Value */
		writeToIEC104ShareMem(objAdd, result);

		/* Updating nt flag */
		writeToIEC104ShareMem(NT_SHMEM_START_ADDR + map, 0);
	}
	/* ./ NEW CODE FOR READING ANALOG VALUE AND CONVERTING TO DIGITAL ON IEC104 */
	/* OLD CODE FOR CALCULATING ANALOG VALUE*/
	// result = x * slope + b_yintercept;

	// printf("Channel %s value = %f \n", channelName, result);

	// memset(command, 0, sizeof(command));

	// sprintf(command, "echo -n \"%f\" > /www/pages/iec104/data_text/%s.txt", x, channelName);
	// // sprintf(command,"echo -n \"%f,\" > /www/pages/iec104/data_text/%s.txt",result,channelName);
	// printf("\ncommand after %s", command);
	// system(command);

	// memset(command, 0, sizeof(command));
	// if (map != 0)
	// {
	// printf("\n Entering spamconversatio");
	// sprintf(command, "/home/root/spamconversatio %d %d %d %d %f %f %s &", rowidd, objAdd, asdu, point, b_yintercept, slope, channelName);
	// system(command);
	// sprintf(command, "echo -n \"0\" > /www/pages/iec104/data_text/nt%d.txt", map);
	// // sprintf(command,"echo -n \"0\" > /www/pages/iec104/data_text/nt%d.txt",rowidd); //original
	// system(command);
	// }

	// }
	// else
	// {
	// 	sprintf(command,"echo -n \"1\" > /www/pages/iec104/data_text/nt%d.txt",rowidd);
	// 	system(command);
	// }
	return 0;
}

int getMappedDeviceCount()
{
	FILE *fsql;
	int count = 0;
	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'SELECT COUNT(*) FROM card INNER JOIN map ON card.map = map.mapid WHERE card.map != 0 AND card.rowid <= 2; \';", "r");

	fscanf(fsql, "%d", &count);
	fclose(fsql);
	return count;
}

int writeToAnalogShareMem(int addr, int value)
{
	int key, shmid;
	unsigned int *ptr;
	key = addr;

	/*For */
	shmid = shmget(addr, sizeof(unsigned int), 0666 | IPC_CREAT);

	if (shmid < 0)
	{
		perror("\nError creating shared memory for key ");
		printf(" %d\n", addr);
		return -1;
	}

	ptr = shmat(shmid, NULL, 0);

	*ptr = value;
	printf("Addr : %d , Value : %d\n", addr, value);

	shmdt((void *)ptr);

	return 1;
}

int writeToIEC104ShareMem(int addr, int value)
{
	int key, shmid;
	unsigned char *ptr;
	key = addr;

	/*For ASDU 1 to 3 (Single Point) and 4 to 6 (Double Point) required byte is 1 */
	shmid = shmget(addr, sizeof(unsigned char), 0666 | IPC_CREAT);

	if (shmid < 0)
	{
		perror("\nError creating shared memory for key ");
		printf(" %d\n", addr);
		return -1;
	}

	ptr = shmat(shmid, NULL, 0);

	*ptr = value;
	printf("Addr : %d , Value : %d\n", addr, value);

	shmdt((void *)ptr);

	return 1;
}
