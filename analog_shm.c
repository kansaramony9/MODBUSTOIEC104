/**
 * @file analog_shm.c
 * @author digireach.com
 * @brief
 * @version 0.1
 * @date 2024-06-13
 *
 * Compile this program with '-lm' flag for linking math library and user defined header 'modbusCommon.c' . Command : 'arm-linux-gnueabihf-gcc analog_shm.c modbusCommon.c -o analog_shm -lm'
 *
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
#include <math.h>
#include "modbusCommon.h"

// union
// {
// 	unsigned char c[4];
//  	signed short int short_data_signed;
//  	unsigned short int short_data_unsigned;
//  	signed int big_data_signed;
// 	unsigned int big_data_unsigned;
// } u2;
// union
// {
// 	unsigned char c[4];
// 	float f;
// } u;

int fd;
int mread(char[], int, int, int, int, int, float, float);
int getMappedDeviceCount();

void main(int argc, char *argv[])
{
	FILE *fp;
	// char data[150]={0};
	char channelName[5] = {0};
	float slope = 0, b_yintercept = 0;
	int rowid = 0, map = 0, objAdd = 0, asdu = 0, point = 0, aidiMappedCount = 0, i = 0;
	char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT card.channel,card.rowid,map.mapid,map.object_address,map.slave_type,map.points,map.b_yintercept,map.slope FROM card LEFT OUTER JOIN map ON card.map = map.mapid WHERE card.map != 0 AND card.rowid <= 2;\';";

	aidiMappedCount = getMappedDeviceCount();
	printf("\n Total Analog Mapped Device Count = %d\n", aidiMappedCount);
	char modbusStr[aidiMappedCount][200];
	// char modbusStr[aidiMappedCount][200];

	fp = popen(command, "r");
	while (fgets(modbusStr[i], sizeof(modbusStr[i]), fp) != 0)
	{
		printf("\nai Str=%s", modbusStr[i]);

		sscanf(modbusStr[i], "%5[^|]|%d|%d|%d|%d|%d|%f|%f", channelName, &rowid, &map, &objAdd, &asdu, &point, &b_yintercept, &slope);

		printf("\r\n Slope  : %f", slope);
		// createModbusShareMemAddress(ANALOG_STATUS_SHEM_START_ADDR + rowid, 1, TYPE_FLOAT);

		createNTFlagShareMemAddress(map);

		createIEC104ShareMemAddress((int)objAdd, 1, asdu);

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
			sscanf(modbusStr[i], "%5[^|]|%d|%d|%d|%d|%d|%f|%f", channelName, &rowid, &map, &objAdd, &asdu, &point, &b_yintercept, &slope);
			printf("\n Reading Channel %s", channelName);
			printf("%s|%d|%d|%d|%d|%f|%f\n", channelName, map, objAdd, asdu, point, b_yintercept, slope);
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
	int start = 0, repeat = 0, a = 0, z = 0, rowidd = -1;
	float x1[160];
	float x = 0.0, result;
	char command[300] = {0};
	datatypeUnion analogInputData, iec104Data, ntData;

	memset(analogInputData.c, 0, sizeof(analogInputData.c));
	memset(iec104Data.c, 0, sizeof(iec104Data.c));

	FILE *fp;

	printf("\n * MREAD %s* \n", channelName);

	// sprintf(command,"cat /sys/bus/iio/devices/iio\\:device0/in_voltage0_raw");
	if (strcmp(channelName, "AI-1") == 0)
	{
		sprintf(command, "cat /sys/bus/iio/devices/iio\\:device0/in_voltage0_raw");
	}
	else if (strcmp(channelName, "AI-2") == 0)
	{
		sprintf(command, "cat /sys/bus/iio/devices/iio\\:device0/in_voltage1_raw");
	}

	for (i = 0; i < 150; i++)
	{
		fp = popen(command, "r");
		fscanf(fp, "%f", &x1[i]);
		pclose(fp);
		x = x + x1[i];
	}

	analogInputData.f = (x / 150);

	printf("\n Channel %s, Average Raw Analog Value=%f\n", channelName, analogInputData.f);

	// updateValueToShareMemory(ANALOG_STATUS_SHEM_START_ADDR + rowid, &analogInputData, 0, TYPE_FLOAT, 1);

	// iec104Data.f = analogInputData.f * slope + b_yintercept;

	// printf("Channel %s value = %f \n", channelName, analogInputData.f);

	// memset(command, 0, sizeof(command));
	// sprintf(command, "echo -n \"%f\" > /www/pages/iec104/data_text/%s.txt", x, channelName);

	// sprintf(command,"echo -n \"%f,\" > /www/pages/iec104/data_text/%s.txt",result,channelName);
	// printf("\ncommand after %s", command);
	// system(command);

	// memset(command, 0, sizeof(command));

	if (map != 0)
	{

		if (asdu >= 7 && asdu <= 9) // MEASURED SCALED
		{
			iec104Data.big_data_signed = (slope * roundf(analogInputData.f)) + b_yintercept;

			printf("\nASDU 7 - 9, addr = %d, original : %f, span value : %d , SPAN HEX : %x %x %x %x , slope : %f , b_yintercept : %f\n", objAdd, analogInputData.f, iec104Data.big_data_signed, iec104Data.c[0], iec104Data.c[1], iec104Data.c[2], iec104Data.c[3], slope, b_yintercept);

			updateValueToShareMemory(objAdd, &iec104Data, 0, TYPE_SIGN_INT16, 1);
		}
		else if (asdu >= 10 && asdu <= 12) /// FLOAT
		{

			iec104Data.f = (slope * analogInputData.f) + b_yintercept;
			printf("\n ASDU 10 - 12, IEC104 Value Without Round Off : %f , With Round Off : %f", iec104Data.f, round(iec104Data.f));
			iec104Data.f = round(iec104Data.f);
			printf("\nASDU 10 - 12, addr = %d, original : %f, span value : %f , SPAN HEX : %x %x %x %x , slope : %f , b_yintercept : %f\n", objAdd, analogInputData.f, iec104Data.f, iec104Data.c[0], iec104Data.c[1], iec104Data.c[2], iec104Data.c[3], slope, b_yintercept);

			updateValueToShareMemory(objAdd, &iec104Data, 0, TYPE_FLOAT, 1);
		}
		else if (asdu >= 13 && asdu <= 15) // MEASURED NORMALIZED POINT
		{
			iec104Data.f = (slope * roundf(analogInputData.f)) + b_yintercept;

			printf("\nASDU 13 - 15, addr = %d, original : %f, span value : %f , SPAN HEX : %x %x %x %x , slope : %f , b_yintercept : %f\n", objAdd, analogInputData.f, iec104Data.f, iec104Data.c[0], iec104Data.c[1], iec104Data.c[2], iec104Data.c[3], slope, b_yintercept);

			updateValueToShareMemory(objAdd, &iec104Data, 0, TYPE_FLOAT, 1);
		}

		ntData.uc = 0;
		updateValueToShareMemory(NT_SHMEM_START_ADDR + map, &ntData, 0, TYPE_BINARY, 1);
	}
	// if (map != 0)
	// {
	// 	printf("\n Entering spamconversatio");
	// 	sprintf(command, "/home/root/spamconversatio %d %d %d %d %f %f %s &", rowidd, objAdd, asdu, point, b_yintercept, slope, channelName);
	// 	system(command);
	// 	sprintf(command, "echo -n \"0\" > /www/pages/iec104/data_text/nt%d.txt", map);
	// 	// sprintf(command,"echo -n \"0\" > /www/pages/iec104/data_text/nt%d.txt",rowidd); //original
	// 	system(command);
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
