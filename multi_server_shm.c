#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "iec60870_slave.h"
#include "cs104_slave.h"
#include "hal_thread.h"
#include "hal_time.h"
static bool running = true;
//unsigned short	int dinew[5],diold[5];
uint16_t periodicAlert, periodicData, Activeconnection;
static CS101_AppLayerParameters appLayerParameters;
static CS104_APCIParameters conParameters;
static CS104_Slave slave;
int SHM_IDLIST[100];
int NT_FLAG_SHM_IDLIST[100];

typedef struct sMasterConnection *MasterConnection;

union dataType_union
{
	unsigned char c[4];
	signed short int short_data_signed;
	unsigned short int short_data_unsigned;
	signed int big_data_signed;
	unsigned int big_data_unsigned;
	float f;
	unsigned char uc;
};

#define NT_SHMEM_START_ADDR 80000

void setSHMIdList()
{
	FILE *fp;
	char dataBuf[150] = {0};

	int mapid, masdu, objadd, points, grp, period, rowid, i = 0;
	int key;

	fp = fopen("/www/pages/iec104/data_text/iec104string.txt", "r");
	if (fp == NULL)
	{
		printf("data fetching is not done..\n");
		fclose(fp);
		//pclose(fintero1);
	}
	else
	{
		while (fgets(dataBuf, sizeof(dataBuf), fp) != 0)
		{
			sscanf(dataBuf, "%d|%d|%d|%d|%d|%d", &mapid, &masdu, &objadd, &points, &grp, &period);
			key = objadd;
			if (masdu >= 1 && masdu <= 6)
			{
				SHM_IDLIST[i] = shmget(key, sizeof(unsigned char) * points, 0666 | IPC_EXCL);
			}
			else
			{
				SHM_IDLIST[i] = shmget(key, 4 * points, 0666 | IPC_EXCL);
			}

			NT_FLAG_SHM_IDLIST[i] = shmget(NT_SHMEM_START_ADDR + mapid, sizeof(signed short int) * 5, 0666 | IPC_EXCL);
		}
	}
}

int readNTFlag(int map)
{
	int *ptr;
	int val = -1;

	int shmid = shmget(NT_SHMEM_START_ADDR + map, sizeof(unsigned char), 0666 | IPC_EXCL);

	ptr = shmat(shmid, NULL, 0);
	if (ptr == (void *)-1)
	{
		perror("Error physical memory not available in readNTFlag() ");
		printf("for key '%d'", NT_SHMEM_START_ADDR + map);
		return -1;
	}
	val = *ptr;
	shmdt((void *)ptr);
	return val;
}

CS101_ASDU readValueFromSharedMemory(int asdu, int objAddr, int points, int map, int cot)
{
	int i = 0, tmpAddr = -1, ntValue = -1;

	/* SHM Declaration */
	void *ptr;
	int shmid;

	/* IEC104 Declaration */
	CS101_ASDU newAsdu;
	InformationObject io;
	struct sCP56Time2a newTime;
	struct sCP24Time2a newTime1;
	QualityDescriptor qualityDesc;
	CP56Time2a_createFromMsTimestamp(&newTime, Hal_getTimeInMs());

	/* CP56 Time tag calculation */
	newTime.encodedValue[2] = newTime.encodedValue[2] + 30;
	if (newTime.encodedValue[2] >= 60)
	{
		newTime.encodedValue[2] = newTime.encodedValue[2] - 60;
		newTime.encodedValue[3] = newTime.encodedValue[3] + 1;
	}
	newTime.encodedValue[3] = newTime.encodedValue[3] + 5;
	if (newTime.encodedValue[3] >= 24)
	{
		newTime.encodedValue[3] = newTime.encodedValue[3] - 24;
		newTime.encodedValue[4] = newTime.encodedValue[4] + 1;
	}

	/* CP24 Time tag calculation */
	newTime1.encodedValue[0] = newTime.encodedValue[0];
	newTime1.encodedValue[1] = newTime.encodedValue[1];
	newTime1.encodedValue[2] = newTime.encodedValue[2];

	// shmid = shmget(objAddr, sizeof(signed short int) , 0666 | IPC_EXCL);
	if (asdu >= 1 && asdu <= 6)
	{
		shmid = shmget(objAddr, sizeof(unsigned char) * points, 0666 | IPC_EXCL);
	}
	else
	{
		shmid = shmget(objAddr, 4 * points, 0666 | IPC_EXCL);
	}

	ptr = shmat(shmid, NULL, 0);
	if (ptr == (void *)-1)
	{
		perror("Error physical memory not available in readValueFromSharedMemory() ");
		printf("for object address '%d'", objAddr);
	}

	ntValue = readNTFlag(map);

	tmpAddr = objAddr;

	/**
		 * @brief  For periodic, cot value will be 1 which is equivalent to using enum  CS101_COT_PERIODIC flag
		 * For interrogation, cot will be from 20 (CS101_COT_INTERROGATED_BY_STATION) to 36 (CS101_COT_INTERROGATED_BY_GROUP_16)
		 * 2nd argument is 'isSequence' boolean flag ASDU contains a sequence of consecutive information object address (if true) or one or more independent information object address(if false) 
		 */
	newAsdu = CS101_ASDU_create(appLayerParameters, false, cot, 0, 1, false, false);

	if (ntValue == 0)
	{
		qualityDesc = IEC60870_QUALITY_GOOD;
	}
	else
	{
		qualityDesc = IEC60870_QUALITY_NON_TOPICAL;
	}

	for (i = 0; i < points; i++)
	{
		switch (asdu)
		{
		case 1: //single point with out time tag
			io = (InformationObject)SinglePointInformation_create(NULL, tmpAddr, *((unsigned char *)ptr + i), qualityDesc);
			break;

		case 2: //single point with cp56time time tag
			io = (InformationObject)SinglePointWithCP56Time2a_create(NULL, tmpAddr, *((unsigned char *)ptr + i), qualityDesc, &newTime);
			break;

		case 3: //single point with cp24time time tag
			io = (InformationObject)SinglePointWithCP24Time2a_create(NULL, tmpAddr, *((unsigned char *)ptr + i), qualityDesc, &newTime1);
			break;

		case 4: //double point with out time tag
			printf("\n In interrogation, double point with out time tag addr = %d , value = %d", tmpAddr, *((unsigned char *)ptr + i));
			io = (InformationObject)DoublePointInformation_create(NULL, tmpAddr, *((unsigned char *)ptr + i), qualityDesc);
			break;

		case 5: //double point with cp56time time tag
			io = (InformationObject)DoublePointWithCP56Time2a_create(NULL, tmpAddr, *((unsigned char *)ptr + i), qualityDesc, &newTime);
			break;

		case 6: //double point with cp24time time tag
			io = (InformationObject)DoublePointWithCP24Time2a_create(NULL, tmpAddr, *((unsigned char *)ptr + i), qualityDesc, &newTime1);
			break;

		case 7: //Mesasurd scaled point with out time tag
			io = (InformationObject)MeasuredValueScaled_create(NULL, tmpAddr, *((signed int *)ptr + i), qualityDesc);
			break;

		case 8: //Mesasurd scaled point with cp56time time tag
			io = (InformationObject)MeasuredValueScaledWithCP56Time2a_create(NULL, tmpAddr, *((signed int *)ptr + i), qualityDesc, &newTime);
			break;

		case 9: //Mesasurd scaled point with cp24time time tag
			io = (InformationObject)MeasuredValueScaledWithCP24Time2a_create(NULL, tmpAddr, *((signed int *)ptr + i), qualityDesc, &newTime1);
			break;

		case 10: //Mesasurd short (float) point with out time tag
			io = (InformationObject)MeasuredValueShort_create(NULL, tmpAddr, *((float *)ptr + i), qualityDesc);
			break;

		case 11: //Mesasurd short (float) point with cp56time time tag
			io = (InformationObject)MeasuredValueShortWithCP56Time2a_create(NULL, tmpAddr, *((float *)ptr + i), qualityDesc, &newTime);
			break;

		case 12: //Mesasurd short (float) point with cp24time time tag
			io = (InformationObject)MeasuredValueShortWithCP24Time2a_create(NULL, tmpAddr, *((float *)ptr + i), qualityDesc, &newTime1);
			break;

		case 13: //Mesasurd normalized point with out time tag
			io = (InformationObject)MeasuredValueNormalized_create(NULL, tmpAddr, *((float *)ptr + i), qualityDesc);
			break;

		case 14: //Mesasurd normalized point with cp56time time tag
			io = (InformationObject)MeasuredValueNormalizedWithCP56Time2a_create(NULL, tmpAddr, *((float *)ptr + i), qualityDesc, &newTime);
			break;

		case 15: //Mesasurd normalized point with cp24time time tag
			io = (InformationObject)MeasuredValueNormalizedWithCP24Time2a_create(NULL, tmpAddr, *((float *)ptr + i), qualityDesc, &newTime1);

		default:
			break;
		}
		CS101_ASDU_addInformationObject(newAsdu, io);
		tmpAddr++;
	}
	shmdt(ptr);

	InformationObject_destroy(io);
	return newAsdu;
}

void sigint_handler(int signalId)
{
	running = false;
}

void sigalarm_handler(int sig)
{

	printf("\n * Periodic * ");
	FILE *fperiodic, *fperiodic1;
	float value;
	signed short int svalue;
	char buf[600], temp[50], command2[150], data[250], rowid[15] = {0};
	short unsigned int i = 0, j = 0, k = 0, modStrCount = 0;
	unsigned int bitStringVal;
	int mapid = 0, masdu = 0, objadd = 0, points = 0, grp = 0, period = 0, dvalue = 0, msvalue = 0;
	CS101_ASDU newAsdu;
	InformationObject io;
	struct sCP56Time2a newTime;
	struct sCP24Time2a newTime1;
	CP56Time2a_createFromMsTimestamp(&newTime, Hal_getTimeInMs());

	/* CP56 Time tag calculation */
	newTime.encodedValue[2] = newTime.encodedValue[2] + 30;
	if (newTime.encodedValue[2] >= 60)
	{
		newTime.encodedValue[2] = newTime.encodedValue[2] - 60;
		newTime.encodedValue[3] = newTime.encodedValue[3] + 1;
	}
	newTime.encodedValue[3] = newTime.encodedValue[3] + 5;
	if (newTime.encodedValue[3] >= 24)
	{
		newTime.encodedValue[3] = newTime.encodedValue[3] - 24;
		newTime.encodedValue[4] = newTime.encodedValue[4] + 1;
	}
	printf("%02i %02i %02i %02i %02i %02i %02i \n", newTime.encodedValue[0], newTime.encodedValue[1], newTime.encodedValue[2], newTime.encodedValue[3], newTime.encodedValue[4], newTime.encodedValue[5], newTime.encodedValue[6]);

	/* CP24 Time tag calculation */
	newTime1.encodedValue[0] = newTime.encodedValue[0];
	newTime1.encodedValue[1] = newTime.encodedValue[1];
	newTime1.encodedValue[2] = newTime.encodedValue[2];

	fperiodic1 = fopen("/www/pages/iec104/data_text/iec104string.txt", "r");
	if (fperiodic1 == NULL)
	{
		printf("In periodic, no data available in 'iec104string.txt' or doesn't exists. \n");
	}
	else
	{

		while (fgets(data, sizeof(data), fperiodic1) != 0)
		{
			io = 0;
			printf("data_periodic %d = ", ++modStrCount);

			sscanf(data, "%d|%d|%d|%d|%d|%d|%s", &mapid, &masdu, &objadd, &points, &grp, &period, rowid);
			printf("%d|%d|%d|%d|%d|%d|%s\n", mapid, masdu, objadd, points, grp, period, rowid);

			if (period == 1)
			{
				newAsdu = readValueFromSharedMemory(masdu, objadd, points, mapid, grp);
				CS104_Slave_enqueueASDU(slave, newAsdu);
				CS101_ASDU_destroy(newAsdu);
			}
			memset(buf, 0, sizeof(buf));
		}
	}
	fclose(fperiodic1);
	signal(SIGALRM, sigalarm_handler);
	alarm(periodicData);
}

void printCP56Time2a(CP56Time2a time)
{
	printf("%02i:%02i:%02i %02i/%02i/%04i", CP56Time2a_getHour(time),
		   CP56Time2a_getMinute(time),
		   CP56Time2a_getSecond(time),
		   CP56Time2a_getDayOfMonth(time),
		   CP56Time2a_getMonth(time) + 1,
		   CP56Time2a_getYear(time) + 2000);
}

static bool clockSyncHandler(void *parameter, IMasterConnection connection, CS101_ASDU asdu, CP56Time2a newTime)
{
	char command[120] = {0};
	printf("Process time sync command with time ");
	printCP56Time2a(newTime);
	printf("\n");

	/* "$date MMDDhhmmYYYY" */
	sprintf(command, "date %02i%02i%02i%02i20%02i", newTime->encodedValue[5], newTime->encodedValue[4], newTime->encodedValue[3], newTime->encodedValue[2], newTime->encodedValue[6]);
	// sprintf(command,"timedatectl set-time \"20%02i-%02i-%02i %02i:%02i:%02i\"",newTime->encodedValue[6],newTime->encodedValue[5],newTime->encodedValue[4],newTime->encodedValue[3],newTime->encodedValue[2],  CP56Time2a_getSecond(newTime));
	printf("command=%s\n", command);
	system(command);
	return true;
}

static bool interrogationHandler(void *parameter, IMasterConnection connection, CS101_ASDU asdu, uint8_t qoi)
{
	printf("\n * INTERROGATION HANDLER * \n");
	float value;
	signed short int svalue;
	unsigned int bitStringVal = 0, bitStringOldVal = 0;

	short unsigned int i = 0, j = 0, k = 0, modStrCount = 0;
	int mapid = 0, masdu = 0, objadd = 0, points = 0, grp = 0, dvalue = 0, period, msvalue, msOldValue, rowid = 0;
	InformationObject io;
	CS101_ASDU newAsdu;
	struct sCP56Time2a newTime;
	struct sCP24Time2a newTime1;

	printf("In interrogation, received interrogation for group %i\n", qoi);
	if (qoi >= 20 && qoi <= 36)
	{
		// printf("\n Inside if (qoi>=20 && qoi <=36) \n");

		//only handle station interrogation
		CS101_AppLayerParameters alParams = IMasterConnection_getApplicationLayerParameters(connection);
		IMasterConnection_sendACT_CON(connection, asdu, false);
		CP56Time2a_createFromMsTimestamp(&newTime, Hal_getTimeInMs());

		/* CP56 time tag calculation */
		newTime.encodedValue[2] = newTime.encodedValue[2] + 30;
		if (newTime.encodedValue[2] >= 60)
		{
			newTime.encodedValue[2] = newTime.encodedValue[2] - 60;
			newTime.encodedValue[3] = newTime.encodedValue[3] + 1;
		}

		newTime.encodedValue[3] = newTime.encodedValue[3] + 5;
		if (newTime.encodedValue[3] >= 24)
		{
			newTime.encodedValue[3] = newTime.encodedValue[3] - 24;
			newTime.encodedValue[4] = newTime.encodedValue[4] + 1;
		}

		/* CP24 time tag calculation */
		newTime1.encodedValue[0] = newTime.encodedValue[0];
		newTime1.encodedValue[1] = newTime.encodedValue[1];
		newTime1.encodedValue[2] = newTime.encodedValue[2];

		// fintero1 = fopen("/www/pages/iec104/data_text/iec104string.txt", "r");
		// if (fintero1 == NULL)
		// {
		// 	printf("data fetching is not done..\n");
		// 	fclose(fintero1);
		// 	//pclose(fintero1);
		// }
		// else
		// {
		i = 0;
		while (*((char *)parameter + (i * 50)) != '\0')
		{

			io = 0;
			// printf("data_interrogationHandler %d = ", ++modStrCount);
			printf("i = %d , interrogation str = %s", i, (char *)parameter + (i * 50));
			sscanf((char *)parameter + (i * 50), "%d|%d|%d|%d|%d|%d|%d", &mapid, &masdu, &objadd, &points, &grp, &period, &rowid);
			printf("%d|%d|%d|%d|%d|%d|%d\n", mapid, masdu, objadd, points, grp, period, rowid);

			grp = grp + 20;
			k = 0;

			if (qoi == 20)
			{
				grp = 20;
			}
			printf("\nGroup Interrogation :: %d, Interrogation Request :: %d", grp, qoi);

			if (qoi == grp || qoi == 20)
			{
				newAsdu = readValueFromSharedMemory(masdu, objadd, points, mapid, grp);
				IMasterConnection_sendASDU(connection, newAsdu);
				CS101_ASDU_destroy(newAsdu);
			}

			i++;
		}
		// }
		// fclose(fintero1);
		IMasterConnection_sendACT_TERM(connection, asdu);
	}
	else
	{
		IMasterConnection_sendACT_CON(connection, asdu, true);
	}
	return true;
}

static bool asduHandler(void *parameter, IMasterConnection connection, CS101_ASDU asdu)
{
	if (CS101_ASDU_getTypeID(asdu) == C_SC_NA_1 || CS101_ASDU_getTypeID(asdu) == C_SC_TA_1)
	{
		printf("received single command\n");
		if (CS101_ASDU_getCOT(asdu) == CS101_COT_ACTIVATION)
		{
			InformationObject io = CS101_ASDU_getElement(asdu, 0);
			if (InformationObject_getObjectAddress(io) == 5000)
			{
				SingleCommand sc = (SingleCommand)io;
				if (CS101_ASDU_getTypeID(asdu) == C_SC_NA_1)
				{
					printf("IOA=%i state=%i qualifier=%i state=%i\n", InformationObject_getObjectAddress(io), SingleCommand_getState(sc), SingleCommand_getQU(sc), SingleCommand_isSelect(sc));
				}
				else
				{ //timecommand
				}
				//printf("IOA: %i switch to %i\n", InformationObject_getObjectAddress(io),SingleCommand_getState(sc));
				CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
			}
			else
			{
				CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_IOA);
			}
			InformationObject_destroy(io);
		}
		else
		{
			CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_COT);
		}
		IMasterConnection_sendASDU(connection, asdu);
		return true;
	}
	else if (CS101_ASDU_getTypeID(asdu) == C_SE_NA_1 || CS101_ASDU_getTypeID(asdu) == C_SE_TA_1)
	{
		printf("received Normalized command\n");
		if (CS101_ASDU_getCOT(asdu) == CS101_COT_ACTIVATION)
		{
			InformationObject io = CS101_ASDU_getElement(asdu, 0);
			if (InformationObject_getObjectAddress(io) == 5000)
			{
				SetpointCommandNormalized sc = (SetpointCommandNormalized)io;
				if (CS101_ASDU_getTypeID(asdu) == C_SE_NA_1)
				{
					printf("IOA: %i value=%f to quality=%i state=%i\n", InformationObject_getObjectAddress(io), SetpointCommandNormalized_getValue(sc), SetpointCommandNormalized_getQL(sc), SetpointCommandNormalized_isSelect(sc));
				}
				else
				{ //timecommand
				}
				CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
			}
			else
			{
				CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_IOA);
			}
			InformationObject_destroy(io);
		}
		else
		{
			CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_COT);
		}
		IMasterConnection_sendASDU(connection, asdu);
		return true;
	}
	else if (CS101_ASDU_getTypeID(asdu) == C_SE_NB_1 || CS101_ASDU_getTypeID(asdu) == C_SE_TB_1)
	{
		printf("received scaled command\n");
		if (CS101_ASDU_getCOT(asdu) == CS101_COT_ACTIVATION)
		{
			InformationObject io = CS101_ASDU_getElement(asdu, 0);
			if (InformationObject_getObjectAddress(io) == 5000)
			{
				SetpointCommandScaled sc = (SetpointCommandScaled)io;
				if (CS101_ASDU_getTypeID(asdu) == C_SE_NB_1)
				{
					printf("IOA: %i value=%d to quality=%i state=%i\n", InformationObject_getObjectAddress(io), SetpointCommandScaled_getValue(sc), SetpointCommandScaled_getQL(sc), SetpointCommandScaled_isSelect(sc));
				}
				else
				{
				}
				CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
			}
			else
			{
				CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_IOA);
			}
			InformationObject_destroy(io);
		}
		else
		{
			CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_COT);
		}
		IMasterConnection_sendASDU(connection, asdu);
		return true;
	}
	else if (CS101_ASDU_getTypeID(asdu) == C_SE_NC_1 || CS101_ASDU_getTypeID(asdu) == C_SE_TC_1)
	{
		printf("received scaled command\n");
		if (CS101_ASDU_getCOT(asdu) == CS101_COT_ACTIVATION)
		{
			InformationObject io = CS101_ASDU_getElement(asdu, 0);
			if (InformationObject_getObjectAddress(io) == 5000)
			{
				SetpointCommandShort sc = (SetpointCommandShort)io;
				if (CS101_ASDU_getTypeID(asdu) == C_SE_NB_1)
				{
					printf("IOA: %i value=%f to quality=%i state=%i\n", InformationObject_getObjectAddress(io), SetpointCommandShort_getValue(sc), SetpointCommandShort_getQL(sc), SetpointCommandShort_isSelect(sc));
				}
				else
				{
				}
				CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
			}
			else
			{
				CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_IOA);
			}
			InformationObject_destroy(io);
		}
		else
		{
			CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_COT);
		}
		IMasterConnection_sendASDU(connection, asdu);
		return true;
	}
	return false;
}

static bool connectionRequestHandler(void *parameter, const char *ipAddress)
{
	char ip1[20], ip2[20], ip3[20], ip4[20], p1[5], p2[5], p3[5], p4[5], peanble[5];
	printf("New connection from %s\n", ipAddress);
	FILE *fip;
	fip = popen("sqlite3 /www/pages/iec104/db/iec104 \'select ip1,ip2,ip3,ip4,p1,p2,p3,p4,penable from iecConfig\'", "r");
	fscanf(fip, "%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]", ip1, ip2, ip3, ip4, p1, p2, p3, p4, peanble);
	pclose(fip);
	printf("%s %s %s %s %s %s %s %s %s ", ip1, ip2, ip3, ip4, p1, p2, p3, p4, peanble);
	if ((!strcmp(ipAddress, ip1) || !strcmp(ipAddress, ip2) || !strcmp(ipAddress, ip3) || !strcmp(ipAddress, ip4)) || !strcmp(ip1, "127.0.0.1"))
	{
		if (peanble[0] == '0')
		{
			if (periodicAlert == 0)
			{
				periodicData = atoi(p1);
				signal(SIGALRM, sigalarm_handler);
				alarm(periodicData);
				printf("periodic on..\n");
			}
			else
			{
				periodicAlert = 1;
			}
		}
		return true;
	}
	else
	{
		return false;
	}
	/*if (periodicAlert==0)
	{
	periodicData=30;
	signal(SIGALRM, sigalarm_handler);
	alarm(periodicData);
	}
	else
	{
	periodicAlert=1;
	}*/
	/*
	#if 0
		if (strcmp(ipAddress, "127.0.0.1") == 0) {
			printf("Accept connection\n");
			return true;
		}
		else {
			printf("Deny connection\n");
			return false;
		}
	#else
		return true;*/
	//#endi
}

static void connectionEventHandler(void *parameter, IMasterConnection con, CS104_PeerConnectionEvent event)
{

	char ip[50] = {0};
	// MasterConnection mc = (MasterConnection)con->object;
	IMasterConnection_getPeerAddress(con, ip, 50);
	// printf("addr=%s \n",addr);

	if (event == CS104_CON_EVENT_CONNECTION_OPENED)
	{
		printf("Connection opened (%s)\n", ip);
	}
	else if (event == CS104_CON_EVENT_CONNECTION_CLOSED)
	{
		printf("Connection closed (%s)\n", ip);
	}
	else if (event == CS104_CON_EVENT_ACTIVATED)
	{
		printf("Connection activated (%s)\n", ip);
	}
	else if (event == CS104_CON_EVENT_DEACTIVATED)
	{
		printf("Connection deactivated (%s)\n", ip);
	}
	/*IMasterConnection_getPeerAddress(con,addr,iplenght);
   printf("addr=%s \n",addr);*/
}

int spontaneousData(int ret, union dataType_union *oldDataPtr, bool firstTime, char iec104StrList[][50], int totalStr)
{
	printf("\n * SPONTANEOUS * \n");
	FILE *fmain, *flocal;
	uint8_t mapid, event_log;
	int newadd, objAddr, modStrCount = 0, tempAddr = 0, oldDataPtrCtr = 0;
	uint16_t single, single1;
	uint16_t i = 0, j = 0;
	int16_t svalue, dvalue, svalue1, cvalue, tvalue, tvalue1, soldvalue, doldValue;
	uint16_t nvalue, nvalue1;
	float value, fvalue, fcvalue, ftvalue, ftvalue1, foldvalue;
	uint16_t points, asduadd;
	float pr;
	// char buf[200], command[200], data1[2000], olddata[2000];
	// char temp[80], oldValTemp[80];
	struct sCP56Time2a newTime;
	InformationObject io;
	CS101_ASDU newAsdu;
	newadd = 0;
	CP56Time2a_createFromMsTimestamp(&newTime, Hal_getTimeInMs());

	/* SHM Declaration */
	void *shmPtr;
	int shmid;

	/* CP56 Time tag calculation */
	newTime.encodedValue[2] = newTime.encodedValue[2] + 30;
	if (newTime.encodedValue[2] >= 60)
	{
		newTime.encodedValue[2] = newTime.encodedValue[2] - 60;
		newTime.encodedValue[3] = newTime.encodedValue[3] + 1;
	}
	newTime.encodedValue[3] = newTime.encodedValue[3] + 5;
	if (newTime.encodedValue[3] >= 24)
	{
		newTime.encodedValue[3] = newTime.encodedValue[3] - 24;
		newTime.encodedValue[4] = newTime.encodedValue[4] + 1;
	}

	printf("spontaneous time : %02i %02i %02i %02i %02i %02i %02i \n", newTime.encodedValue[0], newTime.encodedValue[1], newTime.encodedValue[2], newTime.encodedValue[3], newTime.encodedValue[4], newTime.encodedValue[5], newTime.encodedValue[6]);
	// system("echo \"1\" > /home/root/runnning.txt");

	// fmain = fopen("/www/pages/iec104/data_text/perofchange.txt", "r");
	// if (fmain == NULL)
	// {
	// 	printf("In spontaneous, no data available in 'perofchange.txt' \n");
	// }
	// else
	// {

	// 	while (fgets(buf, sizeof(buf), fmain) != 0)
	j = 0;
	printf("\n In spontaneous total strings : %d", totalStr);
	while (j < totalStr)
	{
		printf("In spontaneous, Str %d = %s\n", ++modStrCount, iec104StrList[j]);
		// usleep(750);
		sscanf(iec104StrList[j], "%hhu|%f|%hu|%d|%hu|%hhu", &mapid, &pr, &asduadd, &objAddr, &points, &event_log);
		tempAddr = objAddr;

		// printf("newadd=%d\n",newadd);
		if (asduadd == 1 || asduadd == 2 || asduadd == 3) /* Single Point */
		{
			printf("\n In spontaneous, ASDU - 1/2/3 \n");

			if (firstTime || event_log == 1 || Activeconnection >= 1)
			{
				shmid = shmget(objAddr, sizeof(unsigned char) * points, 0666 | IPC_EXCL);
				shmPtr = shmat(shmid, NULL, 0);

				for (i = 0; i < points; i++)
				{
					if (!firstTime)
					{
						if ((oldDataPtr + oldDataPtrCtr)->uc != *((unsigned char *)shmPtr + i))
						{
							printf("In spontaneous, single point VALUE CHANGED. Old Value = %d , new value = %d\n", (oldDataPtr + oldDataPtrCtr)->uc, *((unsigned char *)shmPtr + i));
							newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
							io = (InformationObject)SinglePointWithCP56Time2a_create(NULL, tempAddr, *((unsigned char *)shmPtr + i), IEC60870_QUALITY_GOOD, &newTime);
							CS101_ASDU_addInformationObject(newAsdu, io);
							InformationObject_destroy(io);
							CS104_Slave_enqueueASDU(slave, newAsdu);
							CS101_ASDU_destroy(newAsdu);
						}
						else
						{
						}
					}
					(oldDataPtr + oldDataPtrCtr)->uc = *((unsigned char *)shmPtr + i);
					printf("addr = %d ,old data = %d, new data %d\n", tempAddr, (oldDataPtr + oldDataPtrCtr)->uc, *((unsigned char *)shmPtr + i));

					tempAddr++;
					oldDataPtrCtr++; //incrementing olddataptr;
				}
			}
			shmdt(shmPtr);
		}
		else if (asduadd == 4 || asduadd == 5 || asduadd == 6)
		{
			if (firstTime || event_log == 1 || Activeconnection >= 1)
			{
				shmid = shmget(objAddr, sizeof(unsigned char) * points, 0666 | IPC_EXCL);
				shmPtr = shmat(shmid, NULL, 0);

				for (i = 0; i < points; i++)
				{
					if (!firstTime)
					{
						if ((oldDataPtr + oldDataPtrCtr)->uc != *((unsigned char *)shmPtr + i))
						{
							printf("In spontaneous, single point VALUE CHANGED. Old Value = %d , new value = %d\n", (oldDataPtr + oldDataPtrCtr)->uc, *((unsigned char *)shmPtr + i));
							newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
							io = (InformationObject)DoublePointWithCP56Time2a_create(NULL, tempAddr, *((unsigned char *)shmPtr + i), IEC60870_QUALITY_GOOD, &newTime);
							CS101_ASDU_addInformationObject(newAsdu, io);
							InformationObject_destroy(io);
							CS104_Slave_enqueueASDU(slave, newAsdu);
							CS101_ASDU_destroy(newAsdu);
						}
						else
						{
						}
					}
					(oldDataPtr + oldDataPtrCtr)->uc = *((unsigned char *)shmPtr + i);
					printf("addr = %d, old data = %d, new data %d\n", tempAddr, (oldDataPtr + oldDataPtrCtr)->uc, *((signed short int *)shmPtr + i));

					tempAddr++;
					oldDataPtrCtr++;
				}
				shmdt(shmPtr);
			}
		}
		else if (asduadd == 7 || asduadd == 8 || asduadd == 9)
		{
			if (firstTime || event_log == 1 || Activeconnection >= 1)
			{
				if (event_log == 1 || Activeconnection >= 1)
				{
					shmid = shmget(objAddr, sizeof(signed short int) * points, 0666 | IPC_EXCL);
					shmPtr = shmat(shmid, NULL, 0);

					for (i = 0; i < points; i++)
					{
						if (!firstTime)
						{
							soldvalue = (oldDataPtr + oldDataPtrCtr)->short_data_signed;
							svalue = *((signed short int *)shmPtr + i);

							tvalue1 = soldvalue + ((soldvalue * pr) / 100); //high
							tvalue = soldvalue - ((soldvalue * pr) / 100);	//low

							if (svalue > 0)
							{
								if ((svalue > tvalue1) || (svalue < tvalue)) ///stripping down the queue
								{
									printf("In spontaneous, measured value scaled VALUE CHANGED where value <= 0.0f. old value = %d, new value = %d ,spam oldvalue low=%d spam oldvalue high= %d\n", soldvalue, svalue, tvalue, tvalue1);

									newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
									io = (InformationObject)MeasuredValueScaledWithCP56Time2a_create(NULL, tempAddr, svalue, IEC60870_QUALITY_GOOD, &newTime);
									CS101_ASDU_addInformationObject(newAsdu, io);
									InformationObject_destroy(io);
									CS104_Slave_enqueueASDU(slave, newAsdu);
									CS101_ASDU_destroy(newAsdu);
								}
								else
								{
								}
							}
							else if (value <= 0)
							{

								if ((svalue < tvalue1) || (svalue > tvalue)) ///stripping down the queue
								{
									printf("In spontaneous, measured value scaled VALUE CHANGED where value <= 0.0f. old value = %d, new value = %d ,spam oldvalue low=%d spam oldvalue high= %d\n", soldvalue, svalue, tvalue, tvalue1);

									newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
									io = (InformationObject)MeasuredValueScaledWithCP56Time2a_create(NULL, tempAddr, svalue, IEC60870_QUALITY_GOOD, &newTime);
									CS101_ASDU_addInformationObject(newAsdu, io);
									InformationObject_destroy(io);
									CS104_Slave_enqueueASDU(slave, newAsdu);
									CS101_ASDU_destroy(newAsdu);
								}
								else
								{
								}
							}
						}
						(oldDataPtr + oldDataPtrCtr)->short_data_signed = *((signed short int *)shmPtr + i);
						// printf("old data = %d, new data %d", (oldDataPtr + oldDataPtrCtr)->short_data_signed, *((signed short int *)shmPtr + i));

						tempAddr++;
						oldDataPtrCtr++;
					}
					shmdt(shmPtr);
				}
			}
		}
		else if (asduadd == 10 || asduadd == 11 || asduadd == 12)
		{
			printf("\n In spontaneous, ASDU - 10/11/12 \n");
			if (firstTime || event_log == 1 || Activeconnection >= 1)
			{

				shmid = shmget(objAddr, sizeof(signed short int) * points, 0666 | IPC_EXCL);
				shmPtr = shmat(shmid, NULL, 0);

				for (i = 0; i < points; i++)
				{

					if (!firstTime)
					{
						foldvalue = (oldDataPtr + oldDataPtrCtr)->f;
						value = *((float *)shmPtr + i);
						ftvalue1 = foldvalue + ((foldvalue * pr) / 100); //high
						ftvalue = foldvalue - ((foldvalue * pr) / 100);	 //low
						if (value > 0.0f)
						{

							if ((value > ftvalue1) || (value < ftvalue))
							{
								printf("In spontaneous, measured value float VALUE CHANGED where value > 0.0f. old value = %f, new value = %f ,spam oldvalue low=%f spam oldvalue high= %f\n", foldvalue, value, ftvalue, ftvalue1);

								newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
								io = (InformationObject)MeasuredValueShortWithCP56Time2a_create(NULL, tempAddr, value, IEC60870_QUALITY_GOOD, &newTime);
								CS101_ASDU_addInformationObject(newAsdu, io);
								InformationObject_destroy(io);
								CS104_Slave_enqueueASDU(slave, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
							else
							{
							}
						}
						else if (value <= 0.0f)
						{

							if ((value < ftvalue1) || (value > ftvalue))
							{
								printf("In spontaneous, measured value float VALUE CHANGED where value <= 0.0f. old value = %f, new value = %f ,spam oldvalue low=%f spam oldvalue high= %f\n", foldvalue, value, ftvalue, ftvalue1);

								newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
								io = (InformationObject)MeasuredValueShortWithCP56Time2a_create(NULL, tempAddr, value, IEC60870_QUALITY_GOOD, &newTime);
								CS101_ASDU_addInformationObject(newAsdu, io);
								InformationObject_destroy(io);
								CS104_Slave_enqueueASDU(slave, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
							else
							{
							}
						}
					}
					(oldDataPtr + oldDataPtrCtr)->f = *((float *)shmPtr + i);
					printf("\n addr = %d, old data = %f, new data %f\n", tempAddr, (oldDataPtr + oldDataPtrCtr)->f, *((float *)shmPtr + i));

					tempAddr++;
					oldDataPtrCtr++;
				}
				shmdt(shmPtr);
			}
		}
		else if (asduadd == 13 || asduadd == 14 || asduadd == 15)
		{

			if (firstTime || event_log == 1 || Activeconnection >= 1)
			{
				shmid = shmget(objAddr, sizeof(signed short int) * points, 0666 | IPC_EXCL);
				shmPtr = shmat(shmid, NULL, 0);

				for (i = 0; i < points; i++)
				{
					if (!firstTime)
					{
						foldvalue = (oldDataPtr + oldDataPtrCtr)->f;
						value = *((float *)shmPtr + i);
						ftvalue1 = foldvalue + ((foldvalue * pr) / 100); //high
						ftvalue = foldvalue - ((foldvalue * pr) / 100);	 //low

						if (value > 0.0f)
						{

							if ((value > ftvalue1) || (value < ftvalue))
							{
								printf("In spontaneous, measured value float VALUE CHANGED where value > 0.0f. old value = %f, new value = %f ,spam oldvalue low=%f spam oldvalue high= %f\n", foldvalue, value, ftvalue, ftvalue1);

								newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
								io = (InformationObject)MeasuredValueNormalizedWithCP56Time2a_create(NULL, tempAddr, value, IEC60870_QUALITY_GOOD, &newTime);
								CS101_ASDU_addInformationObject(newAsdu, io);
								InformationObject_destroy(io);
								CS104_Slave_enqueueASDU(slave, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
							else
							{
							}
						}
						else if (value <= 0.0f)
						{

							if ((value < ftvalue1) || (value > ftvalue))
							{
								printf("In spontaneous, measured value float VALUE CHANGED where value <= 0.0f. old value = %f, new value = %f ,spam oldvalue low=%f spam oldvalue high= %f\n", foldvalue, value, ftvalue, ftvalue1);

								newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
								io = (InformationObject)MeasuredValueNormalizedWithCP56Time2a_create(NULL, tempAddr, value, IEC60870_QUALITY_GOOD, &newTime);
								CS101_ASDU_addInformationObject(newAsdu, io);
								InformationObject_destroy(io);
								CS104_Slave_enqueueASDU(slave, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
							else
							{
							}
						}
					}
					(oldDataPtr + oldDataPtrCtr)->f = *((float *)shmPtr + i);
					// printf("old data = %f, new data %f", (oldDataPtr + oldDataPtrCtr)->f, *((float *)shmPtr + i));
					tempAddr++;
					oldDataPtrCtr++;
				}
				shmdt(shmPtr);
			}
		}
		else if (asduadd == 16 || asduadd == 17 || asduadd == 18)
		{
		}
		j++;
	}
	// }

	// fclose(fmain);
	return (0);
}
int getTotalIEC104Str()
{

	FILE *fsql;
	int count = 0;
	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) FROM map\';", "r");
	fscanf(fsql, "%d", &count);
	fclose(fsql);
	printf("Total 104 string : %d \n", count);
	return count;
}

int getTotal104Tags()
{
	FILE *fsql;
	int count = 0;
	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select SUM(points) FROM map\';", "r");
	fscanf(fsql, "%d", &count);
	fclose(fsql);
	printf("Total 104 tags : %d \n", count);
	return count;
}

void print1(void *ptr)
{
	printf("\nInside print1\n");
	// printf("%s\n", *((char *)ptr));
	// for (int i = 0; *((char *)ptr + (i * 50)) != '\0'; i++)
	for (int i = 0; *((char *)ptr + (i * 50)) != '\0'; i++)
	{
		printf("\ni= %d \t val = %s\n", i, (char *)ptr + (i * 50));
	}
}
int main(int argc, char **argv)
{
	FILE *fnew;
	int openConnections = 0;
	int PORT;
	int ret, i = 0;
	char ip1[20] = {0}, ip2[20] = {0}, ip3[20] = {0}, ip4[20] = {0};
	char port1[7], surpress_time[6], excute_timeout[6], command_type[2], t0[5], t1[5], t2[5], t3[5], k1[5], w[5], asdu1[4], tout[7];
	fnew = popen("sqlite3 /www/pages/iec104/db/iec104 \'select ip1,ip2,ip3,ip4,port,stime,outtime,ctype,t0,t1,t2,t3,k,w,asdu,ctime,srno from iecConfig\'", "r");
	fscanf(fnew, "%20[^|]|%20[^|]|%20[^|]|%20[^|]|%7[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]", ip1, ip2, ip3, ip4, port1, surpress_time, excute_timeout, command_type, t0, t1, t2, t3, k1, w, asdu1, tout);
	pclose(fnew);
	printf("port =%s,surpress_time=%s excute_timeout=%s command_type=%s t0=%s,t1=%s,t2=%s,t3=%s,k=%s,w=%s,asdu1=%s,tout=%s  \n", port1, surpress_time, excute_timeout, command_type, t0, t1, t2, t3, k1, w, asdu1, tout);
	PORT = atoi(port1);

	Lib60870_enableDebugOutput(true);

	// setSHMIdList();
	int totalTags = getTotal104Tags();
	union dataType_union oldValArr[totalTags];

	/* Getting IEC104 Mapping details */
	int totalStr = getTotalIEC104Str();
	char percOfChangeList[totalStr][50], interStrList[totalStr + 1][50];
	i = 0;
	FILE *fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select mapid,percentage,slave_type,object_address,points,event_log FROM map\';", "r");
	while (i < totalStr)
	{
		fgets(percOfChangeList[i], sizeof(percOfChangeList[i]), fsql);
		// printf("IEC104 Str %d = %s\n", i, percOfChangeList[i]);
		i++;
	}
	pclose(fsql);

	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select mapid,slave_type,object_address,points,group_id,periodic_level,device from map\';", "r");
	i = 0;
	while (i < totalStr)
	{
		fgets(interStrList[i], sizeof(interStrList[i]), fsql);
		// printf("IEC104 Str %d = %s\n", i, interStrList[i]);
		i++;
	}
	pclose(fsql);
	strcpy(interStrList[i], "\0");
	// print1((void *)interStrList);
	// return 0;
	spontaneousData(0, oldValArr, true, percOfChangeList, totalStr); /* Initializing oldata array with new value */

	/* Add Ctrl-C handler */
	signal(SIGINT, sigint_handler);

	/* create a new slave/server instance with default connection parameters and
     * default message queue size */
	slave = CS104_Slave_create(100, 100);

	CS104_Slave_setLocalAddress(slave, "0.0.0.0");

	CS104_Slave_setLocalPort(slave, PORT);

	/* get the connection parameters - we need them to create correct ASDUs */
	appLayerParameters = CS104_Slave_getAppLayerParameters(slave);
	printf("asdu length %d\n", appLayerParameters->maxSizeOfASDU);
	conParameters = CS104_Slave_getConnectionParameters(slave);
	conParameters->t0 = atoi(t0);
	conParameters->t1 = atoi(t1);
	conParameters->t2 = atoi(t2);
	conParameters->t3 = atoi(t3);
	conParameters->k = atoi(k1);
	conParameters->w = atoi(w);
	printf("t1= %d  \n", conParameters->t1);

	/* set the callback handler for the clock synchronization command */
	CS104_Slave_setClockSyncHandler(slave, clockSyncHandler, NULL);

	/* set the callback handler for the interrogation command */
	CS104_Slave_setInterrogationHandler(slave, interrogationHandler, (void *)interStrList);

	/* set handler for other message types */
	CS104_Slave_setASDUHandler(slave, asduHandler, NULL);

	CS104_Slave_setConnectionRequestHandler(slave, connectionRequestHandler, NULL);

	CS104_Slave_setConnectionEventHandler(slave, connectionEventHandler, NULL);

	/* Set server mode to allow multiple clients using the application layer
     * NOTE: library has to be compiled with CONFIG_CS104_SUPPORT_SERVER_MODE_CONNECTION_IS_REDUNDANCY_GROUP enabled (=1)
     */
	CS104_Slave_setServerMode(slave, CS104_MODE_CONNECTION_IS_REDUNDANCY_GROUP);
	// CS104_Slave_setServerMode(slave, CS104_MODE_MULTIPLE_REDUNDANCY_GROUPS);

	CS104_RedundancyGroup redGroup1 = CS104_RedundancyGroup_create("red-group-1");
	CS104_RedundancyGroup_addAllowedClient(redGroup1, ip1);

	CS104_RedundancyGroup redGroup2 = CS104_RedundancyGroup_create("red-group-2");
	CS104_RedundancyGroup_addAllowedClient(redGroup2, ip2);

	CS104_RedundancyGroup redGroup3 = CS104_RedundancyGroup_create("red-group-3");
	CS104_RedundancyGroup_addAllowedClient(redGroup3, ip3);

	CS104_RedundancyGroup redGroup4 = CS104_RedundancyGroup_create("red-group-4");
	CS104_RedundancyGroup_addAllowedClient(redGroup4, ip4);

	CS104_Slave_addRedundancyGroup(slave, redGroup1);
	CS104_Slave_addRedundancyGroup(slave, redGroup2);
	CS104_Slave_addRedundancyGroup(slave, redGroup3);
	CS104_Slave_addRedundancyGroup(slave, redGroup4);

	CS104_Slave_start(slave);

	if (CS104_Slave_isRunning(slave) == false)
	{
		printf("Starting server failed!\n");
		goto exit_program;
	}
	ret = 0;
	while (running)
	{
		int connectionsCount = CS104_Slave_getOpenConnections(slave);
		if (connectionsCount != openConnections)
		{
			openConnections = connectionsCount;
			printf("Connected clients: %i\n", openConnections);
			Activeconnection = openConnections;
		}
		Thread_sleep(1000);
		// Thread_sleep(2500);
		ret = spontaneousData(ret, oldValArr, false, percOfChangeList, totalStr); // spontaneous data calculation
		printf("ret=%d\n", ret);
		// sleep(1);
	}

	CS104_Slave_stop(slave);

exit_program:
	CS104_Slave_destroy(slave);
}