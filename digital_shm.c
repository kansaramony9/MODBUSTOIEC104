/**
 * @file digital_shm.c
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2022-11-16
 *
 * @copyright Copyright (c) 2022
 * Compile this program with user defined header 'modbusIEC104Common.c' . Command : 'arm-linux-gnueabihf-gcc digital_shm.c modbusIEC104Common.c -o digital_shm'
 */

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

union modbus_dataType_union
{
	unsigned char c[4];
	signed short int short_data_signed;
	unsigned short int short_data_unsigned;
	signed int big_data_signed;
	unsigned int big_data_unsigned;
	float f;
	unsigned char uc;
};

int mread(char[], int);
int getDoublePointValue(int, int);
int writeToIEC104ShareMem(int addr, int value);

void main(int argc, char *argv[])
{
	FILE *fp;
	// char data[150]={0};
	char channelName[5] = {0};
	float slope = 0, b_yintercept = 0;
	int mapIdCountArr[100];
	int gpio_no = 0, rowid = 0, mapid = 0, prevmapid = -1, objAdd = 0, asdu = 0, point = 0, mapIdTotal = 0, aidiMappedCount = 0, i = 0, j = 0, count = 0, finalValue = -1, point1 = -1, point2 = -1;
	char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT card.channel,card.rowid,card.gpio_no,map.mapid,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM card INNER JOIN map ON card.map = map.mapid WHERE card.map != 0 AND card.rowid >= 3 ORDER BY map;\';";
	char temp[100] = {0};

	/* Reading count for each mapid */
	fp = popen("sqlite3 /www/pages/iec104/db/iec104 \'SELECT map,COUNT(*) FROM card WHERE map != 0 AND card.rowid >= 3 GROUP BY map ORDER BY map \';", "r"); // returns count mapped device count for DI with asdu less than 6
	while (fgets(temp, sizeof(temp), fp) != 0)
	{
		mapid = -1;
		count = 0;
		printf("\naidi Str=%s", temp);
		sscanf(temp, "%d|%d", &mapid, &count);
		mapIdCountArr[i] = count;
		aidiMappedCount += count;
		mapIdTotal++;
		i++;
		memset(temp, 0, sizeof(temp));
	}
	pclose(fp);

	if (i <= 0)
	{
		printf("\n No mappings found for Digital Input with IEC104 !\n");
		return;
	}

	memset(temp, 0, sizeof(temp));

	i = 0;

	printf("\n Total AIDI Mapped Device Count = %d\n", aidiMappedCount);

	/* Reading and storing all mapped device str */
	char modbusStr[aidiMappedCount][200];

	fp = popen(command, "r");
	while (fgets(modbusStr[j], sizeof(modbusStr[j]), fp) != 0)
	{
		printf("\naidi Str=%s", modbusStr[j]);
		j++;
	}
	pclose(fp);

	// system("cp /www/pages/iec104/data_text/master1.txt /www/pages/iec104/data_text/master.txt");
	// system("/home/root/spamconversatio &");
	//  pclose(fp);
	while (1 && aidiMappedCount != 0)
	{
		prevmapid = -1;
		mapid = 0;
		i = 0;
		j = 0;
		count = 0;

		while (i != mapIdTotal)
		{
			printf("===================\n\n Str %d = %s", i + 1, modbusStr[j]);
			sscanf(modbusStr[j], "%5[^|]|%d|%d|%d|%d|%d|%d|%f|%f", channelName, &rowid, &gpio_no, &mapid, &objAdd, &asdu, &point, &b_yintercept, &slope);
			printf("%s|%d|%d|%d|%d|%d|%f|%f\n", channelName, gpio_no, mapid, objAdd, asdu, point, b_yintercept, slope);
			printf("\n Reading Channel %s", channelName);
			printf("\n Mapid %d has count %d", mapid, mapIdCountArr[i]);

			point1 = mread(channelName, gpio_no);

			/* Writing digital input value to shared memory*/
			writeToIEC104ShareMem(DIGITAL_STATUS_SHEM_START_ADDR + rowid, point1);

			finalValue = point1;
			printf("\n Point 1 = %d", finalValue);
			if (mapIdCountArr[i] == 2 && (asdu >= 4 && asdu <= 6))
			{
				j++;
				sscanf(modbusStr[j], "%5[^|]|%d|%d", channelName, &rowid, &gpio_no);
				point2 = mread(channelName, gpio_no);

				/* Writing digital input value to shared memory*/
				writeToIEC104ShareMem(DIGITAL_STATUS_SHEM_START_ADDR + rowid, point2);

				finalValue = getDoublePointValue(point1, point2);
				printf("\nPoint 2 = %d", point2);
			}

			printf("\n Final Value  = %d\n", finalValue);

			// memset(data, 0, sizeof(data));
			if (mapid)
			{
				/* Writing Digital Input value(Single Point / Double Point) to IEC104 Value */
				writeToIEC104ShareMem(objAdd, finalValue);

				/* Updating nt flag */
				writeToIEC104ShareMem(NT_SHMEM_START_ADDR + mapid, 0);
			}
			// sprintf(temp, "echo  -n \"%d\" > /www/pages/iec104/data_text/%d.txt", finalValue, objAdd);
			// system(temp);

			// memset(temp, 0, sizeof(temp));
			// sprintf(temp, "echo -n \"0\" > /www/pages/iec104/data_text/nt%d.txt", mapid);
			// system(temp);

			i++;
			j++;
			finalValue = -1;

			point1 = -1;
			point2 = -1;
			objAdd = 0;
			asdu = 0;
			point = 0;
			b_yintercept = 0;
			slope = 0;
		}

		usleep(1000000); // in sec
						 //  usleep(300000); //300 millisec
	}
}

int mread(char channelName[], int gpio_no)
{

	char command[300] = {0};
	FILE *fp;
	int gpio_value = -1;

	printf("\n * MREAD %s* \n", channelName);

	sprintf(command, "cat /sys/class/gpio/gpio%d/value", gpio_no);
	printf("\ncommand = %s", command);

	fp = popen(command, "r");
	fscanf(fp, "%d", &gpio_value);
	pclose(fp);

	printf("\ngpiovalue = %d", gpio_value);
	return !gpio_value;

	// 	sprintf(command,"echo -n \"0\" > /www/pages/iec104/data_text/nt%d.txt",rowidd);
	// 	system(command);

	// }
	// else
	// {
	// 	sprintf(command,"echo -n \"1\" > /www/pages/iec104/data_text/nt%d.txt",rowidd);
	// 	system(command);
	// }
	// return 0;
}

int getDoublePointValue(int gpiovalue1, int gpiovalue2)
{

	// here value received is inverse of actual value. i.e. if led ON then gpio value is 0 and if led OFF then gpio value is 1
	if (gpiovalue1 == 0 && gpiovalue2 == 0) // 0 INTERMEDIATE
	{
		return 0;
	}
	else if (gpiovalue1 == 0 && gpiovalue2 == 1) // 1 OFF
	{
		return 1;
	}
	else if (gpiovalue1 == 1 && gpiovalue2 == 0) // 2 ON
	{
		return 2;
	}
	else if (gpiovalue1 == 1 && gpiovalue2 == 1) // 3 INTERMEDIATE
	{
		return 3;
	}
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
// int getMappedDeviceCountArr(){
// 	FILE *fsql;
// 	int totalMappedDevice = 0,i=0,mapid=-1,count=0;
// 	int mapIdCountArr[10];
// 	char temp[100];
// 	fp = popen("sqlite3 /www/pages/iec104/db/iec104 \'SELECT map,COUNT(*) FROM card WHERE map != 0 GROUP BY map ORDER BY map \';", "r"); //returns count mapped device count for DI with asdu less than 6
// 	while (fgets(temp, sizeof(temp), fp) != 0)
// 	{
// 		mapid=-1;
// 		count=0;
// 		printf("\naidi Str=%s", temp);
// 		sscanf(temp, "%d|%d",&mapid,&count);
// 		mapIdCountArr[i] = count;
// 		i++;
// 	}
// 	pclose(fp);

// 	return count;
// }