/**
 * @file multi_server_shm.c
 * @author digitalreach (info@digireach.com)
 * @brief
 * @version 0.1
 * @date 2023-05-10
 *
 * @copyright Copyright (c) 2023
 *
 * => Compile this program for arm-linux with tls:
 *  > make TARGET=LINUX-ARM WITH_TLSMBED=1
 * => Compile this program for arm-linux without tls :
 *  > make TARGET=LINUX-ARM
 */
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <pthread.h>
#include "iec60870_slave.h"
#include "cs104_slave.h"
#include "hal_thread.h"
#include "hal_time.h"
#include "modbusIEC104Common.h"
#include "tls_config.h"

#define TEST_DATA 0

#define TLS_UPLOAD_PATH "/www/pages/iec104/tls/"

#pragma pack(1)
typedef struct mapping_details
{
	unsigned char bit_masking;
	unsigned char asdu;
	unsigned char address_type;
	unsigned char points;
	unsigned char group;
	unsigned char periodic_interval;
	bool event_log;
	unsigned short int mapid;
	float percentage_of_Change;
	int *object_address;

} mapDetailsStruct;

mapDetailsStruct *MAP_DETAILS_LIST_PTR;
static bool running = true;
// unsigned short	int dinew[5],diold[5];
uint16_t periodicAlert = 0, periodicData = 0, Activeconnection = 0, BG_THREAD_RUNNING = 0, BG_SCAN_INTERVAL = 0;
static CS101_AppLayerParameters appLayerParameters;
static CS104_APCIParameters conParameters;
static CS104_Slave slave;
int SHM_IDLIST[100];
int NT_FLAG_SHM_IDLIST[100];
int TOTAL_IEC104_MAPPINGS;
int COMMON_ASDU = -1;
int TLS_ENABLED = 0;
typedef struct sMasterConnection *MasterConnection;

pthread_t BACKGROUND_SCAN_THREADID = -1;

int getIEC104ConvertionASDUType(int asduType)
{
	int iec104ConvertionASDUType = -1;
	switch (asduType)
	{
	case 1: // single point with out time tag
		printf("\n ================M_SP_NA_1  : %d===================\n", M_SP_NA_1);
		iec104ConvertionASDUType = M_SP_NA_1;
		break;

	case 2: // single point with cp56time time tag
		iec104ConvertionASDUType = M_SP_TB_1;
		break;

	case 3: // single point with cp24time time tag
		iec104ConvertionASDUType = M_SP_TA_1;
		break;

	case 4: // double point with out time tag
		iec104ConvertionASDUType = M_DP_NA_1;
		break;

	case 5: // double point with cp56time time tag
		iec104ConvertionASDUType = M_DP_TB_1;
		break;

	case 6: // double point with cp24time time tag
		iec104ConvertionASDUType = M_DP_TA_1;
		break;

	case 7: // Mesasurd scaled point with out time tag
		iec104ConvertionASDUType = M_ME_NB_1;
		break;

	case 8: // Mesasurd scaled point with cp56time time tag
		iec104ConvertionASDUType = M_ME_TE_1;
		break;

	case 9: // Mesasurd scaled point with cp24time time tag
		iec104ConvertionASDUType = M_ME_TB_1;
		break;

	case 10: // Mesasurd short (float) point with out time tag
		iec104ConvertionASDUType = M_ME_NC_1;
		break;

	case 11: // Mesasurd short (float) point with cp56time time tag
		iec104ConvertionASDUType = M_ME_TF_1;
		break;

	case 12: // Mesasurd short (float) point with cp24time time tag
		iec104ConvertionASDUType = M_ME_TC_1;
		break;

	case 13: // Mesasurd normalized point with out time tag
		iec104ConvertionASDUType = M_ME_NA_1;
		break;

	case 14: // Mesasurd normalized point with cp56time time tag
		iec104ConvertionASDUType = M_ME_TD_1;
		break;

	case 15: // Mesasurd normalized point with cp24time time tag
		iec104ConvertionASDUType = M_ME_TA_1;
		break;
	default:
		iec104ConvertionASDUType = 22;
		break;
	}
	return iec104ConvertionASDUType;
}

int getMAXAllowedPoints(int slaveType, int addressType)
{

	int iec104Points = 0;
	/* Single Point without time tag */
	if (slaveType == 1)
	{
		/* Structured */
		if (addressType == 1)
		{
			iec104Points = 127;
		}
		else
		{
			/* Unstructured */
			iec104Points = 81;
		}
	}
	else if (slaveType == 2)
	{
		/* single point with cp56time time tag */
		if (addressType == 1)
		{
			iec104Points = 30;
		}
		else
		{
			iec104Points = 22;
		}
	}
	else if (slaveType == 3)
	{
		/*single point with cp24time time tag */
		if (addressType == 1)
		{
			iec104Points = 30;
		}
		else
		{
			iec104Points = 22;
		}
	}
	else if (slaveType == 4)
	{
		/*double point with out time tag */
		if (addressType == 1)
		{
			iec104Points = 127;
		}
		else
		{
			iec104Points = 81;
		}
	}
	else if (slaveType == 5)
	{
		/*double point with cp56time time tag */
		if (addressType == 1)
		{
			iec104Points = 30;
		}
		else
		{
			iec104Points = 22;
		}
	}
	else if (slaveType == 6)
	{
		/*double point with cp24time time tag*/
		if (addressType == 1)
		{
			iec104Points = 30;
		}
		else
		{
			iec104Points = 22;
		}
	}
	else if (slaveType == 7)
	{
		/*Mesasurd scaled point with out time tag*/
		if (addressType == 1)
		{
			iec104Points = 80;
		}
		else
		{
			iec104Points = 40;
		}
	}
	else if (slaveType == 8)
	{
		/*Mesasurd scaled point with cp56time time tag*/
		if (addressType == 1)
		{
			iec104Points = 24;
		}
		else
		{
			iec104Points = 18;
		}
	}
	else if (slaveType == 9)
	{
		/*Mesasurd scaled point with cp24time time tag */
		if (addressType == 1)
		{
			iec104Points = 24;
		}
		else
		{
			iec104Points = 18;
		}
	}
	else if (slaveType == 10)
	{
		/*Mesasurd short (float) point with out time tag*/
		if (addressType == 1)
		{
			iec104Points = 48;
		}
		else
		{
			iec104Points = 30;
		}
	}
	else if (slaveType == 11)
	{
		/*Mesasurd short (float) point with cp56time time tag*/
		if (addressType == 1)
		{
			iec104Points = 20;
		}
		else
		{
			iec104Points = 16;
		}
	}
	else if (slaveType == 12)
	{
		/*Mesasurd short (float) point with cp24time time tag*/
		if (addressType == 1)
		{
			iec104Points = 20;
		}
		else
		{
			iec104Points = 16;
		}
	}
	else if (slaveType == 13)
	{
		/*Mesasurd normalized point with out time tag*/
		if (addressType == 1)
		{
			iec104Points = 80;
		}
		else
		{
			iec104Points = 40;
		}
	}
	else if (slaveType == 14)
	{
		/*Mesasurd normalized point with cp56time time tag*/
		if (addressType == 1)
		{
			iec104Points = 24;
		}
		else
		{
			iec104Points = 18;
		}
	}
	else if (slaveType == 15)
	{
		/*Mesasurd normalized point with cp24time time tag*/
		if (addressType == 1)
		{
			iec104Points = 24;
		}
		else
		{
			iec104Points = 18;
		}
	}
	return iec104Points;
}

int updateValueToShareMemory(int key, datatypeUnion *val, int position, int dtype, int points)
{
	void *ptr;

	int shmid;

	// printf("\n In updateValueToShareMemory, Key : %d , position : %d , points : %d , dtype : %d", key, position, points, dtype);

	/* Getting shared memory identifier for given key. */
	if (dtype == TYPE_BINARY)
	{
		/* For binary type each address will hold 1 byte of data */
		shmid = shmget(key, sizeof(unsigned char) * points, 0666 | IPC_EXCL);
	}
	else
	{
		/* For other than binary type each address will hold 4 byte of data */
		shmid = shmget(key, 4 * points, 0666 | IPC_EXCL);
	}

	/* Attaching shared memory block to the current program. */
	ptr = shmat(shmid, NULL, 0);

	/* Setting value to shared memory block for given data format */
	switch (dtype)
	{
	case TYPE_BINARY: // Binary
		/**
		 * @brief First converts the void pointer to unsigned char 1 byte pointer
		 * and increments the pointer at the position from the start to which the value is to be placed.
		 */
		*((unsigned char *)ptr + position) = val->uc;
		printf(" value : %d \n", *((unsigned char *)ptr + position));
		// return (unsigned char *)shmat(shmid, NULL, 0);
		break;
	case TYPE_SIGN_INT16: // Signed Int16
		*((short int *)ptr + position) = val->short_data_signed;
		printf(" value : %d \n", *((short int *)ptr + position));

		// return shmat(shmid, NULL, 0);
		break;
	case TYPE_UNSIGN_INT16: // Unsigned Int16
		*((unsigned short int *)ptr + position) = val->short_data_unsigned;
		// printf("TYPE_UNSIGN_INT16 value : %d \n", *((unsigned short int *)ptr + position));

		// return shmat(shmid, NULL, 0);
		break;
	case TYPE_SIGN_INT32: // Signed Int32
		*((int *)ptr + position) = val->big_data_signed;
		printf(" value : %d \n", *((int *)ptr + position));

		// return shmat(shmid, NULL, 0);

		break;
	case TYPE_UNSIGN_INT32: // Unsigned Int32
		*((unsigned int *)ptr + position) = val->big_data_unsigned;
		printf(" value : %d \n", *((unsigned int *)ptr + position));

		// return shmat(shmid, NULL, 0);
		break;
	case TYPE_FLOAT: // Float
		*((float *)ptr + position) = val->f;
		printf(" value : %f \n", *((float *)ptr + position));

		// return shmat(shmid, NULL, 0);
		break;
	case TYPE_FLOAT_INVERSE: // Float Inverse
		*((float *)ptr + position) = val->f;
		printf(" value : %f \n", *((float *)ptr + position));

		// return shmat(shmid, NULL, 0);
		break;
	default:
		*((int *)ptr + position) = val->big_data_signed;

		// return (int *)shmat(shmid, NULL, 0);
		break;
	}

	/* Detaching shared memory block from the program */
	shmdt(ptr);
}

/**
 * @brief Updates connection state for given ip
 *
 * @param ip ip to whose state is to be updated
 * @param state connection state. 1 = Connected, 0 = Disconnected
 */
void updateIEC104ClientState(char *ipAddress, int connectionState)
{
	datatypeUnion updateVal;
	updateVal.uc = connectionState;
	if (strstr(ipAddress, IP_LIST[0]) != NULL)
	// if ( strcmp(ipAddress, IP_LIST[0]) == 0)
	{
		printf("\nUpdating %s status to %d to shared memory\n", ipAddress, connectionState);
		updateValueToShareMemory(IEC104_CLIENT1_SHEM_ADDR, &updateVal, 0, TYPE_BINARY, 1);
	}
	else if (strstr(ipAddress, IP_LIST[1]) != NULL)
	{
		printf("\nUpdating %s status to %d to shared memory\n", ipAddress, connectionState);

		updateValueToShareMemory(IEC104_CLIENT2_SHEM_ADDR, &updateVal, 0, TYPE_BINARY, 1);
	}
	else if (strstr(ipAddress, IP_LIST[2]) != NULL)
	{
		printf("\nUpdating %s status to %d to shared memory\n", ipAddress, connectionState);

		updateValueToShareMemory(IEC104_CLIENT3_SHEM_ADDR, &updateVal, 0, TYPE_BINARY, 1);
	}
	else if (strstr(ipAddress, IP_LIST[3]) != NULL)
	{
		printf("\nUpdating %s status to %d to shared memory\n", ipAddress, connectionState);

		updateValueToShareMemory(IEC104_CLIENT4_SHEM_ADDR, &updateVal, 0, TYPE_BINARY, 1);
	}
}

/**
 * @brief Sets all mapped modbus address or bit no mapped
 * with respect to iec104 address in given struct.
 * This struct consists rowid, mapid and other required mapping information.
 * @param mappingDetail struct containing all mapping details whose unstructured iec14 mapping is to be set
 */
void setUnstructuredMappingDetails(mapDetailsStruct *mappingDetail)
{
	FILE *fsql;
	int i = 0, count = 0, mapid = mappingDetail->mapid, object_Address, points;
	char command[220] = {0}, res[50] = {0};
	bool isDoublePoint = mappingDetail->asdu >= 4 && mappingDetail->asdu <= 6 ? true : false;

	/* Declaring dynamic unstructured array list with size equal to points */
	mappingDetail->object_address = (int *)malloc(mappingDetail->points * sizeof(int));
	// 28
	printf("\n Attaching size to mapid  %d : %d", mapid, mappingDetail->points * sizeof(int));

	/* Getting unstructured rows of modbus to iec104 object address mapping for given mapid */
	sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \'SELECT object_address FROM modbus_iec104_map as mod_iec WHERE mod_iec.mapid = '%d' GROUP BY object_address ORDER BY object_address;\';", mapid);
	fsql = popen(command, "r");

	/* Iterating to each row for getting mapped modbus address, its bit_no and object address */
	while (fgets(res, sizeof(res), fsql) != NULL)
	{

		sscanf(res, "%d", &object_Address);
		// printf("\n %d : object Addr : %d", i, object_Address);
		*(mappingDetail->object_address + i) = object_Address;
		printf("\n %d : %d\n", i, *(mappingDetail->object_address + i));
		i++;
		object_Address = 0;
	}

	pclose(fsql);
}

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
		// pclose(fintero1);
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

datatypeUnion getValueFromShareMemory(int key, int position, int asdu, int points)
{
	void *ptr;

	int shmid;
	datatypeUnion data;

	// printf("\n Key : %d , position : %d , asdu : %d, points : %d", key, position, asdu, points);

	/* Getting shared memory identifier for given key. */
	if (asdu >= 1 && asdu <= 6)
	{
		/* For binary type each address will hold 1 byte of data */
		shmid = shmget(key, sizeof(unsigned char) * points, 0666 | IPC_EXCL);
	}
	else
	{
		/* For other than binary type each address will hold 4 byte of data */
		shmid = shmget(key, 4 * points, 0666 | IPC_EXCL);
	}

	/* Attaching shared memory block to the current program. */
	ptr = shmat(shmid, NULL, 0);

	/* Setting value to shared memory block for given data format */

	if (asdu >= 1 && asdu <= 6)
	{
		/* Binary type data */

		/**
		 * @brief First converts the void pointer to unsigned char 1 byte pointer
		 * and increments the pointer at the position from the start to which the value is present..
		 */
		data.uc = *((unsigned char *)ptr + position);
		printf(", data %d\n", data.uc);
	}
	else if (asdu >= 7 && asdu <= 9)
	{
		data.big_data_signed = *((int *)ptr + position);
	}
	else if (asdu >= 10 && asdu <= 15)
	{
		data.f = *((float *)ptr + position);
		// printf("\n Value received : %f", data.f);
	}

	/* Detaching shared memory block from the program */
	shmdt(ptr);

	return data;
}

int readNTFlag(int map)
{
	int *ptr;
	int val = -1;

	// printf("\n In readNTFlag, mapid : %d , shm key : %d\n", map, NT_SHMEM_START_ADDR + map);
	int shmid = shmget(NT_SHMEM_START_ADDR + map, sizeof(unsigned char), 0666 | IPC_EXCL);

	ptr = shmat(shmid, NULL, 0);
	if (ptr == (void *)-1)
	{
		perror("\nError physical memory not available in readNTFlag() ");
		printf("for key '%d'\n", NT_SHMEM_START_ADDR + map);
		return -1;
	}
	val = *ptr;

	shmdt((void *)ptr);
	printf("\nIn readNTFlag, nt value : %d\n", val);

	return val;
}

InformationObject getMappedInformationObject(uint_fast16_t objAddrKey, uint_fast16_t position, uint_fast16_t points, uint_fast16_t attachInfoObjectAddr, uint_fast16_t asdu, QualityDescriptor qualityDesc, uint_fast16_t addressType)
{
	/* If Address type is Structured i.e. 1 then only set points. Since for address type Unstructured, there are individual memory blocks. */
	uint_fast16_t sharedMemPoints = addressType == 1 ? points : 1;

	/* If Address type is Structured i.e. 1 then only set position. Since for address type Unstructured, there are individual memory blocks for each information object address and index starts from 0 so assigning 0. */
	position = addressType == 1 ? position : 0;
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

	/* CP24 Time tag calculation */
	newTime1.encodedValue[0] = newTime.encodedValue[0];
	newTime1.encodedValue[1] = newTime.encodedValue[1];
	newTime1.encodedValue[2] = newTime.encodedValue[2];

	printf("\n In getMappedInformationObject, asdu : %d, key : %d, position : %d, points : %d, actual object addr : %d\n", asdu, objAddrKey, position, points, attachInfoObjectAddr);

	datatypeUnion iec104Data = getValueFromShareMemory(objAddrKey, position, asdu, sharedMemPoints);

	switch (asdu)
	{
	case 1: // single point with out time tag
		io = (InformationObject)SinglePointInformation_create(NULL, attachInfoObjectAddr, iec104Data.uc, qualityDesc);
		break;

	case 2: // single point with cp56time time tag
		io = (InformationObject)SinglePointWithCP56Time2a_create(NULL, attachInfoObjectAddr, iec104Data.uc, qualityDesc, &newTime);
		break;

	case 3: // single point with cp24time time tag
		io = (InformationObject)SinglePointWithCP24Time2a_create(NULL, attachInfoObjectAddr, iec104Data.uc, qualityDesc, &newTime1);
		break;

	case 4: // double point with out time tag
		// printf("\n In interrogation, double point with out time tag addr = %d , value = %d", attachInfoObjectAddr, iec104Data.uc);
		io = (InformationObject)DoublePointInformation_create(NULL, attachInfoObjectAddr, iec104Data.uc, qualityDesc);
		break;

	case 5: // double point with cp56time time tag
		io = (InformationObject)DoublePointWithCP56Time2a_create(NULL, attachInfoObjectAddr, iec104Data.uc, qualityDesc, &newTime);
		break;

	case 6: // double point with cp24time time tag
		io = (InformationObject)DoublePointWithCP24Time2a_create(NULL, attachInfoObjectAddr, iec104Data.uc, qualityDesc, &newTime1);
		break;

	case 7: // Mesasurd scaled point with out time tag
		io = (InformationObject)MeasuredValueScaled_create(NULL, attachInfoObjectAddr, iec104Data.big_data_signed, qualityDesc);
		break;

	case 8: // Mesasurd scaled point with cp56time time tag
		io = (InformationObject)MeasuredValueScaledWithCP56Time2a_create(NULL, attachInfoObjectAddr, iec104Data.big_data_signed, qualityDesc, &newTime);
		break;

	case 9: // Mesasurd scaled point with cp24time time tag
		io = (InformationObject)MeasuredValueScaledWithCP24Time2a_create(NULL, attachInfoObjectAddr, iec104Data.big_data_signed, qualityDesc, &newTime1);
		break;

	case 10: // Mesasurd short (float) point with out time tag
		// printf("\t Value : %f", iec104Data.f);
		io = (InformationObject)MeasuredValueShort_create(NULL, attachInfoObjectAddr, iec104Data.f, qualityDesc);
		break;

	case 11: // Mesasurd short (float) point with cp56time time tag
		io = (InformationObject)MeasuredValueShortWithCP56Time2a_create(NULL, attachInfoObjectAddr, iec104Data.f, qualityDesc, &newTime);
		break;

	case 12: // Mesasurd short (float) point with cp24time time tag
		io = (InformationObject)MeasuredValueShortWithCP24Time2a_create(NULL, attachInfoObjectAddr, iec104Data.f, qualityDesc, &newTime1);
		break;

	case 13: // Mesasurd normalized point with out time tag
		io = (InformationObject)MeasuredValueNormalized_create(NULL, attachInfoObjectAddr, iec104Data.f, qualityDesc);
		break;

	case 14: // Mesasurd normalized point with cp56time time tag
		io = (InformationObject)MeasuredValueNormalizedWithCP56Time2a_create(NULL, attachInfoObjectAddr, iec104Data.f, qualityDesc, &newTime);
		break;

	case 15: // Mesasurd normalized point with cp24time time tag
		io = (InformationObject)MeasuredValueNormalizedWithCP24Time2a_create(NULL, attachInfoObjectAddr, iec104Data.f, qualityDesc, &newTime1);

	default:

		break;
	}
	return io;
}

void readValueFromSharedMemory(int receivedCOT, IMasterConnection connection)
{
	uint_fast16_t mapDetailCtr = 0, prevASDU = -1, maxAllowedPoints = 0, unstructuredPointsCtr = 0, cot = 0, ntValue = 0, sendObjectAddress = 0, objAddrKey = 0, sharedMemPoints = 1;
	mapDetailsStruct mappingDetail;

	/* IEC104 Declaration */
	CS101_ASDU newAsdu;
	InformationObject io;
	QualityDescriptor qualityDesc;

	if (receivedCOT != CS101_COT_PERIODIC && (receivedCOT < CS101_COT_INTERROGATED_BY_STATION) && (receivedCOT > CS101_COT_INTERROGATED_BY_GROUP_16))
	{
		printf("\n **WRONG CAUSE OF TRANSMISSION RECEIVED **\n");
		return;
	}

	for (mapDetailCtr = 0; mapDetailCtr < TOTAL_IEC104_MAPPINGS; mapDetailCtr++)
	{

		/* Getting mapping details reference */
		mappingDetail = *(MAP_DETAILS_LIST_PTR + mapDetailCtr);

		if (mappingDetail.address_type == 1)
		{
			/* If address type is Structured, then memory block size will be equal to number of points  */
			sharedMemPoints = mappingDetail.points;
		}
		else
		{
			/* If Address type is Untructured, then set memory points to 1 , as for unstructured each object address has its own memory space with unique identifier */
			sharedMemPoints = 1;
		}

		/* IF COT is of type Group interrogation  */
		if (receivedCOT != CS101_COT_PERIODIC)
		{

			/* Getting group interrogation requested for current mapping string */
			cot = mappingDetail.group;

			/* adding group interrogation of mapping string by 20 as group interrogation starts from 20,21,... . For e.g. in mapping string if group 3 is present then group 3 interrogation value will be equal to 23 w*/
			cot = cot + 20;

			/* If requested COT is GENERAL INTERROGATION then setting cause of transmission equal to 20 and will send all mapping data*/
			if (receivedCOT == 20)
			{
				cot = 20;
			}
			else if (receivedCOT != cot)
			{
				/* Disallowing all the mapped string whose group does not match with received group request from master. It will skip entire loop and will shift to next mapping string */
				continue;
			}
		}
		else
		{
			/* For periodic Cause of transmission*/
			cot = receivedCOT;
		}

		printf("\n->In readValueFromSharedMemory, Str %d : mapid = %d, object_address = %d, bit_masking = %d, slave_type = %d, address_type = %d, points = %d, group_id = %d, periodic_level = %d, event_log = %d, percentage = %f", mapDetailCtr, mappingDetail.mapid, mappingDetail.object_address, mappingDetail.bit_masking, mappingDetail.asdu, mappingDetail.address_type, mappingDetail.points, mappingDetail.group, mappingDetail.periodic_interval, mappingDetail.event_log, mappingDetail.percentage_of_Change);

		/* Skipping current mapping if periodic is disabled */
		if (receivedCOT == CS101_COT_PERIODIC && mappingDetail.periodic_interval != 1)
		{
			if (prevASDU != -1 && mappingDetail.address_type == 0 && unstructuredPointsCtr != 0)
			{
				CS104_Slave_enqueueASDU(slave, newAsdu);
				unstructuredPointsCtr = 0;
				CS101_ASDU_destroy(newAsdu);
			}

			prevASDU = mappingDetail.asdu;

			continue;
		}

		/* Skipping if address type is unstrucutured . Testing */
		// if (mappingDetail.address_type == 0)
		// {
		// 	printf("\n TEST. Skipping interrogation for mapid %d address type %d \n", mappingDetail.mapid, mappingDetail.address_type);
		// 	continue;
		// }

		/* Skipping if address type is unstrucutured . Testing ends*/
		printf("\n (((((((((((((TEST receivedCOT : %d)))))))))))))", receivedCOT);
		/* Getting Maximum Information Objects allowed for a given ASDU type */
		maxAllowedPoints = getMAXAllowedPoints(mappingDetail.asdu, mappingDetail.address_type);

		/* Reading NT Value for given mapid */
		ntValue = readNTFlag(mappingDetail.mapid);

		/* If Address type is Unstructured AND prev ASDU is not same as current mapping asdu , in that case send ASDU with already attached  Information Objectsand destroy */
		if (mappingDetail.address_type == 0 && prevASDU != mappingDetail.asdu)
		{

			printf("\n TEST Unstructured ctr :  %d \n", unstructuredPointsCtr);
			if (prevASDU != -1)
			{
				/* If current iteration of mapping strings is not first (prevASDU = -1) for address type Unstructured then send current ASDU and destroy as ASDU type is changed. */

				prevASDU = mappingDetail.asdu;

				/* If there is atleast 1 unstructured point added in ASDU then only send. In some case like requesting for specific group interrogation and only 1 matching iec104 unstructured mapping available in that case no previously added points will be present and throws Segmentation fault on sending.*/
				if (unstructuredPointsCtr != 0)
				{

					if (receivedCOT == CS101_COT_PERIODIC)
					{
						CS104_Slave_enqueueASDU(slave, newAsdu);
					}
					else
					{
						printf("\n Before for, sending aSDu \n");
						IMasterConnection_sendASDU(connection, newAsdu);
					}

					printf("\n Before for, Destroying ASDU\n");
					/* Destroy ASDU */
					CS101_ASDU_destroy(newAsdu);
				}

				unstructuredPointsCtr = 0;
			}

			prevASDU = mappingDetail.asdu;
		}

		/* Setting Quality descriptor as per NT value received */
		if (ntValue == 0)
		{
			qualityDesc = IEC60870_QUALITY_GOOD;
		}
		else
		{
			qualityDesc = IEC60870_QUALITY_NON_TOPICAL;
		}

		objAddrKey = (int)mappingDetail.object_address;

		for (int i = 0; i < mappingDetail.points; i++)
		{

			/**
			 * @brief IF Address type is Structured and it is first iteration
			 * OR if Address type is structured and unstructured information object Counter is set to 0
			 *
			 */
			if (((mappingDetail.address_type == 1) && (i == 0)) || ((mappingDetail.address_type == 0) && (unstructuredPointsCtr == 0)))
			{
				printf("\n Creating ASDU . Address type : %d", mappingDetail.address_type);
				/* Creating ASDU */

				/**
				 * @brief  For periodic, cot value will be 1 which is equivalent to using enum  CS101_COT_PERIODIC flag
				 * For interrogation, cot will be from 20  (CS101_COT_INTERROGATED_BY_STATION) to 36 (CS101_COT_INTERROGATED_BY_GROUP_16)
				 * 2nd argument is 'isSequence' boolean flag ASDU contains a sequence of consecutive information object address (if true) or one or more independent information object address(if false)
				 */
				if (mappingDetail.address_type == 1)
				{

					newAsdu = CS101_ASDU_create(appLayerParameters, true, cot, 0, COMMON_ASDU, false, false);
				}
				else
				{

					newAsdu = CS101_ASDU_create(appLayerParameters, false, cot, 0, COMMON_ASDU, false, false);
				}
			}
			if (mappingDetail.address_type == 1)
			{
				printf("\n ---if----");

				/* If Address type is Structured */

				sendObjectAddress = objAddrKey + i;
			}
			else
			{
				printf("\n ---else----");
				/* If Address type is Unstructure */
				objAddrKey = *(mappingDetail.object_address + i);
				sendObjectAddress = objAddrKey;

				// printf("\n ---else after----");
				unstructuredPointsCtr++;
			}

			InformationObject io = getMappedInformationObject(objAddrKey, i, mappingDetail.points, sendObjectAddress, mappingDetail.asdu, qualityDesc, mappingDetail.address_type);

			/* Attaching information object to ASDU */
			bool ioCreationStatus = CS101_ASDU_addInformationObject(newAsdu, io);

			printf("\n Addr : %d, IO Created Status : %d, unstructured Points' index : %d, map details index : %d, totalmapped points : %d\n", sendObjectAddress, ioCreationStatus, unstructuredPointsCtr, mapDetailCtr, TOTAL_IEC104_MAPPINGS);

			/* Destroying Information object */
			// InformationObject_destroy(io);

			/**
			 * @brief Destroy ASDU If Address type is Structured AND it has reached maximum mapped points
			 * OR If address type is Unstructured AND ASDU has reached its limit OR current mapping string is last and the iteration of the loop is last one.
			 */
			if (((mappingDetail.address_type == 1) && (i + 1 == mappingDetail.points)) || ((mappingDetail.address_type == 0) && ((unstructuredPointsCtr == maxAllowedPoints) || ((mapDetailCtr + 1 == TOTAL_IEC104_MAPPINGS) && (i + 1 == mappingDetail.points)))))
			{
				printf("\n In readValueFromSharedMemory, MAX LIMIT Reached. Sending data. ");

				InformationObject_destroy(io);

				if (receivedCOT == CS101_COT_PERIODIC)
				{
					CS104_Slave_enqueueASDU(slave, newAsdu);
				}
				else
				{
					IMasterConnection_sendASDU(connection, newAsdu);
				}
				printf("\n Destoying ASDU.\n");

				/* Destroy ASDU */
				CS101_ASDU_destroy(newAsdu);

				/* Resetting Unstructured object counter to 0 */
				unstructuredPointsCtr = 0;
			}
		}
	}
	// InformationObject_destroy(io);
}

void readValueFromSharedMemoryBackgroundScan(int receivedCOT, IMasterConnection connection)
{
	uint_fast16_t mapDetailCtr = 0, prevASDU = -1, maxAllowedPoints = 0, unstructuredPointsCtr = 0, cot = 0, ntValue = 0, sendObjectAddress = 0, objAddrKey = 0, sharedMemPoints = 1;
	mapDetailsStruct mappingDetail;

	/* IEC104 Declaration */
	CS101_ASDU newAsdu;
	InformationObject io;
	QualityDescriptor qualityDesc;

	if (receivedCOT != CS101_COT_BACKGROUND_SCAN && (receivedCOT < CS101_COT_INTERROGATED_BY_STATION) && (receivedCOT > CS101_COT_INTERROGATED_BY_GROUP_16))
	{
		printf("\n **WRONG CAUSE OF TRANSMISSION RECEIVED **\n");
		return;
	}

	for (mapDetailCtr = 0; mapDetailCtr < TOTAL_IEC104_MAPPINGS; mapDetailCtr++)
	{

		/* Getting mapping details reference */
		mappingDetail = *(MAP_DETAILS_LIST_PTR + mapDetailCtr);

		if (mappingDetail.address_type == 1)
		{
			/* If address type is Structured, then memory block size will be equal to number of points  */
			sharedMemPoints = mappingDetail.points;
		}
		else
		{
			/* If Address type is Untructured, then set memory points to 1 , as for unstructured each object address has its own memory space with unique identifier */
			sharedMemPoints = 1;
		}

		printf("\n->In readValueFromSharedMemory, Str %d : mapid = %d, object_address = %d, bit_masking = %d, slave_type = %d, address_type = %d, points = %d, group_id = %d, periodic_level = %d, event_log = %d, percentage = %f", mapDetailCtr, mappingDetail.mapid, mappingDetail.object_address, mappingDetail.bit_masking, mappingDetail.asdu, mappingDetail.address_type, mappingDetail.points, mappingDetail.group, mappingDetail.periodic_interval, mappingDetail.event_log, mappingDetail.percentage_of_Change);

		/* Skipping current mapping if periodic is disabled */
		if (receivedCOT == CS101_COT_BACKGROUND_SCAN && mappingDetail.periodic_interval != 2)
		{
			if (prevASDU != -1 && mappingDetail.address_type == 0 && unstructuredPointsCtr != 0)
			{
				CS104_Slave_enqueueASDU(slave, newAsdu);
				unstructuredPointsCtr = 0;
				CS101_ASDU_destroy(newAsdu);
			}

			prevASDU = mappingDetail.asdu;

			continue;
		}

		/* Skipping if address type is unstrucutured . Testing */
		// if (mappingDetail.address_type == 0)
		// {
		// 	printf("\n TEST. Skipping interrogation for mapid %d address type %d \n", mappingDetail.mapid, mappingDetail.address_type);
		// 	continue;
		// }

		/* Skipping if address type is unstrucutured . Testing ends*/

		/* If Address type is Unstructured AND prev ASDU is not same as current mapping asdu , in that case send ASDU with already attached  Information Objectsand destroy */
		if (mappingDetail.address_type == 0 && prevASDU != mappingDetail.asdu)
		{

			if (prevASDU != -1)
			{
				/* If current iteration of mapping strings is not first (prevASDU = -1) for address type Unstructured then send current ASDU and destroy as ASDU type is changed. */

				prevASDU = mappingDetail.asdu;

				/* If there is atleast 1 unstructured point added in ASDU then only send. In some case like requesting for specific group interrogation and only 1 matching iec104 unstructured mapping available in that case no previously added points will be present and throws Segmentation fault on sending.*/
				if (unstructuredPointsCtr != 0)
				{

					if (receivedCOT == CS101_COT_BACKGROUND_SCAN)
					{
						CS104_Slave_enqueueASDU(slave, newAsdu);
					}
					else
					{
						printf("\n Before for, sending aSDu \n");
						IMasterConnection_sendASDU(connection, newAsdu);
					}

					printf("\n Before for, Destroying ASDU\n");
					/* Destroy ASDU */
					CS101_ASDU_destroy(newAsdu);
				}

				unstructuredPointsCtr = 0;
			}

			prevASDU = mappingDetail.asdu;
		}

		/* IF COT is of type Group interrogation  */
		if (receivedCOT != CS101_COT_BACKGROUND_SCAN)
		{

			/* Getting group interrogation requested for current mapping string */
			cot = mappingDetail.group;

			/* adding group interrogation of mapping string by 20 as group interrogation starts from 20,21,... . For e.g. in mapping string if group 3 is present then group 3 interrogation value will be equal to 23 w*/
			cot = cot + 20;

			/* If requested COT is GENERAL INTERROGATION then setting cause of transmission equal to 20 and will send all mapping data*/
			if (receivedCOT == 20)
			{
				cot = 20;
			}
			else if (receivedCOT != cot)
			{
				/* Disallowing all the mapped string whose group does not match with received group request from master. It will skip entire loop and will shift to next mapping string */
				continue;
			}
		}
		else
		{
			/* For periodic Cause of transmission*/
			cot = receivedCOT;
		}

		/* Getting Maximum Information Objects allowed for a given ASDU type */
		maxAllowedPoints = getMAXAllowedPoints(mappingDetail.asdu, mappingDetail.address_type);

		/* Reading NT Value for given mapid */
		ntValue = readNTFlag(mappingDetail.mapid);

		/* Setting Quality descriptor as per NT value received */
		if (ntValue == 0)
		{
			qualityDesc = IEC60870_QUALITY_GOOD;
		}
		else
		{
			qualityDesc = IEC60870_QUALITY_NON_TOPICAL;
		}

		objAddrKey = (int)mappingDetail.object_address;

		for (int i = 0; i < mappingDetail.points; i++)
		{

			/**
			 * @brief IF Address type is Structured and it is first iteration
			 * OR if Address type is structured and unstructured information object Counter is set to 0
			 *
			 */
			if (((mappingDetail.address_type == 1) && (i == 0)) || ((mappingDetail.address_type == 0) && (unstructuredPointsCtr == 0)))
			{
				printf("\n Creating ASDU . Address type : %d", mappingDetail.address_type);
				/* Creating ASDU */

				/**
				 * @brief  For periodic, cot value will be 1 which is equivalent to using enum  CS101_COT_BACKGROUND_SCAN flag
				 * For interrogation, cot will be from 20  (CS101_COT_INTERROGATED_BY_STATION) to 36 (CS101_COT_INTERROGATED_BY_GROUP_16)
				 * 2nd argument is 'isSequence' boolean flag ASDU contains a sequence of consecutive information object address (if true) or one or more independent information object address(if false)
				 */
				if (mappingDetail.address_type == 1)
				{

					newAsdu = CS101_ASDU_create(appLayerParameters, true, cot, 0, COMMON_ASDU, false, false);
				}
				else
				{

					newAsdu = CS101_ASDU_create(appLayerParameters, false, cot, 0, COMMON_ASDU, false, false);
				}
			}
			if (mappingDetail.address_type == 1)
			{
				printf("\n ---if----");

				/* If Address type is Structured */

				sendObjectAddress = objAddrKey + i;
			}
			else
			{
				printf("\n ---else----");
				/* If Address type is Unstructure */
				objAddrKey = *(mappingDetail.object_address + i);
				sendObjectAddress = objAddrKey;

				// printf("\n ---else after----");
				unstructuredPointsCtr++;
			}

			InformationObject io = getMappedInformationObject(objAddrKey, i, mappingDetail.points, sendObjectAddress, mappingDetail.asdu, qualityDesc, mappingDetail.address_type);

			/* Attaching information object to ASDU */
			bool ioCreationStatus = CS101_ASDU_addInformationObject(newAsdu, io);

			printf("\n Addr : %d, IO Created Status : %d, unstructured Points' index : %d, map details index : %d, totalmapped points : %d\n", sendObjectAddress, ioCreationStatus, unstructuredPointsCtr, mapDetailCtr, TOTAL_IEC104_MAPPINGS);

			/* Destroying Information object */
			// InformationObject_destroy(io);

			/**
			 * @brief Destroy ASDU If Address type is Structured AND it has reached maximum mapped points
			 * OR If address type is Unstructured AND ASDU has reached its limit OR current mapping string is last and the iteration of the loop is last one.
			 */
			if (((mappingDetail.address_type == 1) && (i + 1 == mappingDetail.points)) || ((mappingDetail.address_type == 0) && ((unstructuredPointsCtr == maxAllowedPoints) || ((mapDetailCtr + 1 == TOTAL_IEC104_MAPPINGS) && (i + 1 == mappingDetail.points)))))
			{
				printf("\n In readValueFromSharedMemory, MAX LIMIT Reached. Sending data. ");

				InformationObject_destroy(io);

				if (receivedCOT == CS101_COT_BACKGROUND_SCAN)
				{
					CS104_Slave_enqueueASDU(slave, newAsdu);
				}
				else
				{
					IMasterConnection_sendASDU(connection, newAsdu);
				}
				printf("\n Destoying ASDU.\n");

				/* Destroy ASDU */
				CS101_ASDU_destroy(newAsdu);

				/* Resetting Unstructured object counter to 0 */
				unstructuredPointsCtr = 0;
			}
		}
	}
	// InformationObject_destroy(io);
}

bool searchAndSetObjectAddressVal(CS101_ASDU asdu)
{

	FILE *fsql;
	char command[500] = {0}, res1[20] = {0};

	int mapid = -1, mappedObjectAddress = -1, mappedASDUType = -1, mappedPoints = -1, mappedAddressType = -1, ntValue = -1;
	int requestedOjectAddress = InformationObject_getObjectAddress(CS101_ASDU_getElement(asdu, 0));
	InformationObject io;
	QualityDescriptor qualityDesc = IEC60870_QUALITY_NON_TOPICAL;

	sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT map.mapid, CASE WHEN mod_iec.mapid IS NULL THEN map.object_address ELSE mod_iec.object_address END, map.slave_type, map.points, map.address_type FROM map INNER JOIN modbus_iec104_map as mod_iec ON mod_iec.mapid = map.mapid AND mod_iec.mapid = (SELECT mapid FROM modbus_iec104_map WHERE object_address=%d) GROUP BY map.mapid HAVING MIN(mod_iec.object_address) OR MIN(map.object_address) ORDER BY map.address_type DESC,map.slave_type\"", requestedOjectAddress);

	fsql = popen(command, "r");

	if (fgets(res1, sizeof(res1), fsql) != NULL)
	{
		/* Clearing previously added all information object to send new information object otherwise error will be thrown, since only 1 asdu is expected.*/
		CS101_ASDU_removeAllElements(asdu);

		printf("\nIn searchAndSetObjectAddressVal, sql res = %s\n", res1);
		sscanf(res1, "%d|%d|%d|%d|%d", &mapid, &mappedObjectAddress, &mappedASDUType, &mappedPoints, &mappedAddressType);
		pclose(fsql);
		printf("\nIn searchAndSetObjectAddressVal, mapid = %d, obj addre : %d, asdu type : %d, points : %d, address type : %d, requestedOjectAddress : %d\n", mapid, mappedObjectAddress, mappedASDUType, mappedPoints, mappedAddressType, requestedOjectAddress);

		printf("\n 1 \n");
		/* Reading NT Value for given mapid */
		ntValue = readNTFlag(mapid);

		// printf("\n 1.1 %d", ntValue);

		/* Setting Quality descriptor as per NT value received */
		if (ntValue == 0)
		{
			qualityDesc = IEC60870_QUALITY_GOOD;
		}
		else
		{
			qualityDesc = IEC60870_QUALITY_NON_TOPICAL;
		}

		if (mappedAddressType == 1)
		{
			io = getMappedInformationObject(mappedObjectAddress, requestedOjectAddress - mappedObjectAddress, mappedPoints, requestedOjectAddress, mappedASDUType, qualityDesc, mappedAddressType);
		}
		else
		{
			io = getMappedInformationObject(requestedOjectAddress, 0, 1, requestedOjectAddress, mappedASDUType, qualityDesc, mappedAddressType);
		}

		CS101_ASDU_addInformationObject(asdu, io);

		printf("\n In searchAndSetObjectAddressVal, user asdu type : %d , iec104 asdu type : %d \n", mappedASDUType, getIEC104ConvertionASDUType(mappedASDUType));
		/* Setting type identification to Inform IEC104 Master about the type of data */
		CS101_ASDU_setTypeID(asdu, getIEC104ConvertionASDUType(mappedASDUType));

		return true;
	}
	pclose(fsql);

	return false;
}

void sigint_handler(int signalId)
{
	running = false;
}

void sigalarm_handler(int sig)
{

	printf("\n * PERIODIC * ");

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

	// printf("\n%02i %02i %02i %02i %02i %02i %02i \n", newTime.encodedValue[0], newTime.encodedValue[1], newTime.encodedValue[2], newTime.encodedValue[3], newTime.encodedValue[4], newTime.encodedValue[5], newTime.encodedValue[6]);

	/* CP24 Time tag calculation */
	newTime1.encodedValue[0] = newTime.encodedValue[0];
	newTime1.encodedValue[1] = newTime.encodedValue[1];
	newTime1.encodedValue[2] = newTime.encodedValue[2];

	/* Setting periodic callback flag to 1 to notify periodic callback is running*/
	periodicAlert = 1;

#if TEST_DATA

	newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);

	io = (InformationObject)MeasuredValueScaled_create(NULL, 110, 88, IEC60870_QUALITY_GOOD);

	CS101_ASDU_addInformationObject(newAsdu, io);

	InformationObject_destroy(io);

	/* Add ASDU to slave event queue */
	CS104_Slave_enqueueASDU(slave, newAsdu);

	CS101_ASDU_destroy(newAsdu);

#else
	readValueFromSharedMemory(CS101_COT_PERIODIC, NULL);
#endif
	// readValueFromSharedMemoryBackgroundScan(CS101_COT_BACKGROUND_SCAN, NULL);

	// fperiodic1 = fopen("/www/pages/iec104/data_text/iec104string.txt", "r");
	// if (fperiodic1 == NULL)
	// {
	// 	printf("In periodic, no data available in 'iec104string.txt' or doesn't exists. \n");
	// }
	// else
	// {

	// 	while (fgets(data, sizeof(data), fperiodic1) != 0)
	// 	{
	// 		io = 0;
	// 		printf("data_periodic %d = ", ++modStrCount);

	// 		sscanf(data, "%d|%d|%d|%d|%d|%d|%s", &mapid, &masdu, &objadd, &points, &grp, &period, rowid);
	// 		printf("%d|%d|%d|%d|%d|%d|%s\n", mapid, masdu, objadd, points, grp, period, rowid);

	// 		if (period == 1)
	// 		{
	// 			newAsdu = readValueFromSharedMemory(masdu, objadd, points, mapid, grp);
	// 			CS104_Slave_enqueueASDU(slave, newAsdu);
	// 			CS101_ASDU_destroy(newAsdu);
	// 		}
	// 		memset(buf, 0, sizeof(buf));
	// 	}
	// }
	// fclose(fperiodic1);

	/* Checking if any active connection is there then only send run periodic callback*/
	if (Activeconnection >= 1)
	{
		signal(SIGALRM, sigalarm_handler);
		alarm(periodicData);
	}
	else
	{
		/* Setting periodic callback flag to 0 notifying periodic callback is not running*/
		periodicAlert = 0;
	}
}

void *backgroundScanHandler(void *parameter)
{
	sleep(2);
	BG_THREAD_RUNNING = 1;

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

	// readValueFromSharedMemory(CS101_COT_PERIODIC, NULL);
	/* Looping until Atleast 1 IEC104 master is connected */
	printf("\n *& Background Scan, Active Connections : %d\n", Activeconnection);
	while (Activeconnection >= 1)
	{
		printf("\n *& Background Scan , background scan interval : %d&* \n", BG_SCAN_INTERVAL);

		readValueFromSharedMemoryBackgroundScan(CS101_COT_BACKGROUND_SCAN, NULL);

		sleep(BG_SCAN_INTERVAL);
	}
	printf("\n Exiting background scan thread");
	BG_THREAD_RUNNING = 0;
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
	// printf("\n 20%02i-%02i-%02i %02i:%02i:%02i\n", CP56Time2a_getYear(newTime), CP56Time2a_getMonth(newTime), CP56Time2a_getDayOfMonth(newTime), CP56Time2a_getHour(newTime), CP56Time2a_getMinute(newTime), CP56Time2a_getSecond(newTime));

	/* "date -s "YYYY-MM-dd hh:mm:ss" " */
	sprintf(command, "date -s \"20%02i-%02i-%02i %02i:%02i:%02i\"", CP56Time2a_getYear(newTime), CP56Time2a_getMonth(newTime), CP56Time2a_getDayOfMonth(newTime), CP56Time2a_getHour(newTime), CP56Time2a_getMinute(newTime), CP56Time2a_getSecond(newTime));

	// sprintf(command, "date -s \'%02i-%02i%02i%02i%02i%02i\'", newTime->encodedValue[5], newTime->encodedValue[4], newTime->encodedValue[3], newTime->encodedValue[2], newTime->encodedValue[6]);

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
	mapDetailsStruct mappingDetail;

	short unsigned int i = 0, j = 0, k = 0, mapDetailCtr = 0, prevASDU = 0, maxAllowedPoints = 0, unstructuredPointsCtr = 0, receivedCommonASDU = -1;
	int mapid = 0, masdu = 0, objadd = 0, points = 0, grp = 0, dvalue = 0, period, msvalue, msOldValue, rowid = 0;
	InformationObject io;
	CS101_ASDU newAsdu;
	struct sCP56Time2a newTime;
	struct sCP24Time2a newTime1;

	/* Getting common asdu */
	receivedCommonASDU = CS101_ASDU_getCA(asdu);

	printf("In interrogation, received interrogation for group %i , asdu : %d\n", qoi, receivedCommonASDU);
	if (qoi >= 20 && qoi <= 36)
	{
		// printf("\n Inside if (qoi>=20 && qoi <=36) \n");

		// only handle station interrogation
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

		readValueFromSharedMemory(qoi, connection);

		// while (*((char *)parameter + (i * 50)) != '\0')
		// {
		// 	/* Getting mapping details reference */
		// 	mappingDetail = *(MAP_DETAILS_LIST_PTR + mapDetailCtr);

		// 	mapDetailCtr = 0;
		// 	prevASDU = 0;
		// 	maxAllowedPoints = 0;
		// 	unstructuredPointsCtr = 0;
		// 	i = 0;

		// 	grp = grp + 20;
		// 	k = 0;

		// 	if (qoi == 20)
		// 	{
		// 		grp = 20;
		// 	}
		// 	mapDetailCtr++;

		// 	io = 0;
		// 	// printf("data_interrogationHandler %d = ", ++modStrCount);
		// 	printf("i = %d , interrogation str = %s", i, (char *)parameter + (i * 50));
		// 	sscanf((char *)parameter + (i * 50), "%d|%d|%d|%d|%d|%d|%d", &mapid, &masdu, &objadd, &points, &grp, &period, &rowid);
		// 	printf("%d|%d|%d|%d|%d|%d|%d\n", mapid, masdu, objadd, points, grp, period, rowid);

		// 	grp = grp + 20;
		// 	k = 0;

		// 	if (qoi == 20)
		// 	{
		// 		grp = 20;
		// 	}
		// 	printf("\nGroup Interrogation :: %d, Interrogation Request :: %d", grp, qoi);

		// 	if (qoi == grp || qoi == 20)
		// 	{
		// 		newAsdu = readValueFromSharedMemory(masdu, objadd, points, mapid, grp);
		// 		IMasterConnection_sendASDU(connection, newAsdu);
		// 		CS101_ASDU_destroy(newAsdu);
		// 	}

		// 	i++;
		// }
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
	printf("\n=>In asdu handler, TYPE ID : %d \n", CS101_ASDU_getTypeID(asdu));

	struct sCP56Time2a newTimeCP56;
	struct sCP24Time2a newTimeCP24;

	CP56Time2a_createFromMsTimestamp(&newTimeCP56, Hal_getTimeInMs());

	/* CP56 Time tag calculation */
	newTimeCP56.encodedValue[2] = newTimeCP56.encodedValue[2] + 30;
	if (newTimeCP56.encodedValue[2] >= 60)
	{
		newTimeCP56.encodedValue[2] = newTimeCP56.encodedValue[2] - 60;
		newTimeCP56.encodedValue[3] = newTimeCP56.encodedValue[3] + 1;
	}
	newTimeCP56.encodedValue[3] = newTimeCP56.encodedValue[3] + 5;
	if (newTimeCP56.encodedValue[3] >= 24)
	{
		newTimeCP56.encodedValue[3] = newTimeCP56.encodedValue[3] - 24;
		newTimeCP56.encodedValue[4] = newTimeCP56.encodedValue[4] + 1;
	}

	/* CP24 Time tag calculation */
	newTimeCP24.encodedValue[0] = newTimeCP56.encodedValue[0];
	newTimeCP24.encodedValue[1] = newTimeCP56.encodedValue[1];
	newTimeCP24.encodedValue[2] = newTimeCP56.encodedValue[2];

	if (CS101_ASDU_getTypeID(asdu) == C_RD_NA_1)
	{
		/*READ COMMAND */
		printf("\n READ COMMAND  | TYPE ID : %d | object address : %d\n", CS101_ASDU_getTypeID(asdu), InformationObject_getObjectAddress(CS101_ASDU_getElement(asdu, 0)));
		int requestedObjectAddress = InformationObject_getObjectAddress(CS101_ASDU_getElement(asdu, 0));

		if (searchAndSetObjectAddressVal(asdu))
		{
			printf("\n Object Address Found!");
			// CS101_ASDU_setTypeID(asdu, M_ME_NC_1);
		}
		else
		{
			/* Chaning Cause of Transmission to notify master of object address not available. */
			printf("\n Object address not available!");
			CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_IOA);
		}

		IMasterConnection_sendASDU(connection, asdu);
		return true;
	}
	else if (CS101_ASDU_getTypeID(asdu) == C_SC_NA_1 || CS101_ASDU_getTypeID(asdu) == C_SC_TA_1)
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
				{ // timecommand
				}
				// printf("IOA: %i switch to %i\n", InformationObject_getObjectAddress(io),SingleCommand_getState(sc));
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
				{ // timecommand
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
	char ip1[20], ip2[20], ip3[20], ip4[20], p1[5], p2[5], p3[5], p4[5], peanble[5], bgscan_enable[5];
	int bgscanTime = 0;
	printf("New connection from %s\n", ipAddress);

	FILE *fip;
	fip = popen("sqlite3 /www/pages/iec104/db/iec104 \'select ip1,ip2,ip3,ip4,p1,p2,p3,p4,penable,bgscan_enable from iecConfig\'", "r");
	fscanf(fip, "%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]", ip1, ip2, ip3, ip4, p1, p2, p3, p4, peanble, bgscan_enable);
	pclose(fip);
	printf("%s %s %s %s %s %s %s %s %s ", ip1, ip2, ip3, ip4, p1, p2, p3, p4, peanble);
	if ((!strcmp(ipAddress, ip1) || !strcmp(ipAddress, ip2) || !strcmp(ipAddress, ip3) || !strcmp(ipAddress, ip4)) || !strcmp(ip1, "127.0.0.1"))
	{
		if (peanble[0] == '0')
		{
			/* Checking if periodic callback is running*/
			if (periodicAlert == 0)
			{
				/* Periodic callback is not running so registering to signal handler*/
				periodicData = atoi(p1);
				signal(SIGALRM, sigalarm_handler);
				alarm(periodicData);
				printf("periodic on..\n");
			}
			// else
			// {
			// 	periodicAlert = 1;
			// }
		}

		if (bgscan_enable[0] == '0')
		{

			if (BG_THREAD_RUNNING == 0)
			{
				BG_SCAN_INTERVAL = atoi(p2);
				Activeconnection = CS104_Slave_getOpenConnections(slave);
				/* If background scan enabled globally then create thread */
				if (pthread_create(&BACKGROUND_SCAN_THREADID, NULL, backgroundScanHandler, &bgscanTime) != 0)
				{
					printf("\n Failed to create background scan thread\n");
				}
				else
				{
					printf("\n Background scan thread created. \n");
				}
			}
		}
		return true;
	}
	else
	{
		return false;
	}
}

static void connectionEventHandler(void *parameter, IMasterConnection con, CS104_PeerConnectionEvent event)
{

	char ip[50] = {0};
	// MasterConnection mc = (MasterConnection)con->object;
	IMasterConnection_getPeerAddress(con, ip, sizeof(ip));
	// printf("addr=%s \n",addr);

	if (event == CS104_CON_EVENT_CONNECTION_OPENED)
	{
		printf("Connection opened (%s)\n", ip);
		updateIEC104ClientState(ip, 1);
	}
	else if (event == CS104_CON_EVENT_CONNECTION_CLOSED)
	{
		printf("Connection closed (%s)\n", ip);
		updateIEC104ClientState(ip, 0);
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

int spontaneousData(int ret, datatypeUnion *oldDataPtr, bool isOldDataEmpty, mapDetailsStruct *mappingDetailListPtr)
{
	printf("\n * SPONTANEOUS * \n");

	FILE *fmain, *flocal;
	bool event_log;
	uint8_t mapid;
	int newadd, objAddrKey, sendObjectAddress, modStrCount = 0, tempAddr = 0, oldDataPtrCtr = 0, iec104ObjectAddressCtr = 0;
	uint16_t single, single1;
	uint16_t i = 0, j = 0, mapDetailCtr = 0;
	int16_t svalue, dvalue, svalue1, cvalue, tvalue, tvalue1, soldvalue, doldValue;
	uint16_t nvalue, nvalue1;
	float value, fvalue, fcvalue, ftvalue, ftvalue1, foldvalue;
	uint16_t sharedMemPoints, asduadd;
	float pr;
	datatypeUnion iec104Data;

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
	mapDetailCtr = 0;
	printf("\n In spontaneous total strings : %d", TOTAL_IEC104_MAPPINGS);
	while (mapDetailCtr < TOTAL_IEC104_MAPPINGS)
	{

		printf("\nIn spontaneous, Str %d : mapid = %d, object_address = %d, bit_masking = %d, slave_type = %d, address_type = %d, points = %d, group_id = %d, periodic_level = %d, event_log = %d, percentage = %f", mapDetailCtr, (mappingDetailListPtr + mapDetailCtr)->mapid, (mappingDetailListPtr + mapDetailCtr)->object_address, (mappingDetailListPtr + mapDetailCtr)->bit_masking, (mappingDetailListPtr + mapDetailCtr)->asdu, (mappingDetailListPtr + mapDetailCtr)->address_type, (mappingDetailListPtr + mapDetailCtr)->points, (mappingDetailListPtr + mapDetailCtr)->group, (mappingDetailListPtr + mapDetailCtr)->periodic_interval, (mappingDetailListPtr + mapDetailCtr)->event_log, (mappingDetailListPtr + mapDetailCtr)->percentage_of_Change);

		asduadd = (mappingDetailListPtr + mapDetailCtr)->asdu;
		event_log = (mappingDetailListPtr + mapDetailCtr)->event_log;
		iec104ObjectAddressCtr = 0;
		objAddrKey = 0;
		sendObjectAddress = 0;

		/* setting value from structure mapping  */
		pr = (mappingDetailListPtr + mapDetailCtr)->percentage_of_Change;
		objAddrKey = (int)(mappingDetailListPtr + mapDetailCtr)->object_address;

		/* If Address type structured then only set points for shared memory since for Unstructured their are individual block for each Object address. */
		if ((mappingDetailListPtr + mapDetailCtr)->address_type == 1)
		{
			sharedMemPoints = (mappingDetailListPtr + mapDetailCtr)->points;
		}
		else
		{
			sharedMemPoints = 1; /* For Unstructured Type, each address has its own separate space with unique identifier so points is 1.*/
		}

		if (asduadd == 1 || asduadd == 2 || asduadd == 3) /* Single Point */
		{
			printf("\n In spontaneous, ASDU - 1/2/3 \n");

			if (isOldDataEmpty || event_log == 1 || Activeconnection >= 1)
			{

				for (i = 0; i < (mappingDetailListPtr + mapDetailCtr)->points; i++)
				{
					if ((mappingDetailListPtr + mapDetailCtr)->address_type == 1)
					{
						/* If Address type is Structured */
						iec104ObjectAddressCtr = i;
						sendObjectAddress = objAddrKey + i;
					}
					else
					{
						/* If Address type is Unstructure */
						iec104ObjectAddressCtr = 0;
						objAddrKey = *((mappingDetailListPtr + mapDetailCtr)->object_address + i);
						sendObjectAddress = objAddrKey;
					}
					// printf("\n Key : %d", objAddrKey);

					/* Getting iec104 data from shared memory */
					iec104Data = getValueFromShareMemory(objAddrKey, iec104ObjectAddressCtr, (mappingDetailListPtr + mapDetailCtr)->asdu, sharedMemPoints);

					if (!isOldDataEmpty)
					{
						if ((oldDataPtr + oldDataPtrCtr)->uc != iec104Data.uc)
						{
							printf("In spontaneous, single point VALUE CHANGED. Old Value = %d , new value = %d\n", (oldDataPtr + oldDataPtrCtr)->uc, iec104Data.uc);
							newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, COMMON_ASDU, false, false);
							io = (InformationObject)SinglePointWithCP56Time2a_create(NULL, sendObjectAddress, iec104Data.uc, IEC60870_QUALITY_GOOD, &newTime);
							CS101_ASDU_addInformationObject(newAsdu, io);
							InformationObject_destroy(io);
							CS104_Slave_enqueueASDU(slave, newAsdu);
							CS101_ASDU_destroy(newAsdu);
						}
						else
						{
						}
					}

					(oldDataPtr + oldDataPtrCtr)->uc = iec104Data.uc;
					// printf("addr = %d ,old data = %d, new data %d\n", sendObjectAddress, (oldDataPtr + oldDataPtrCtr)->uc, iec104Data.uc);

					tempAddr++;
					oldDataPtrCtr++; // incrementing olddataptr;
				}
			}
		}
		else if (asduadd == 4 || asduadd == 5 || asduadd == 6)
		{
			if (isOldDataEmpty || event_log == 1 || Activeconnection >= 1)
			{
				printf("\n In spontaneous, ASDU - 4/5/6 \n");

				for (i = 0; i < (mappingDetailListPtr + mapDetailCtr)->points; i++)
				{
					if ((mappingDetailListPtr + mapDetailCtr)->address_type == 1)
					{
						/* If Address type is Structured */
						iec104ObjectAddressCtr = i;
						sendObjectAddress = objAddrKey + i;
					}
					else
					{
						/* If Address type is Unstructure */
						iec104ObjectAddressCtr = 0;
						objAddrKey = *((mappingDetailListPtr + mapDetailCtr)->object_address + i);
						sendObjectAddress = objAddrKey;
					}

					// printf("\n Key : %d", objAddrKey);
					/* Getting iec104 data from shared memory */
					iec104Data = getValueFromShareMemory(objAddrKey, iec104ObjectAddressCtr, (mappingDetailListPtr + mapDetailCtr)->asdu, sharedMemPoints);

					if (!isOldDataEmpty)
					{

						if ((oldDataPtr + oldDataPtrCtr)->uc != iec104Data.uc)
						{
							printf("In spontaneous, double point VALUE CHANGED. Old Value = %d , new value = %d\n", (oldDataPtr + oldDataPtrCtr)->uc, iec104Data.uc);
							newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, COMMON_ASDU, false, false);
							io = (InformationObject)DoublePointWithCP56Time2a_create(NULL, sendObjectAddress, iec104Data.uc, IEC60870_QUALITY_GOOD, &newTime);
							CS101_ASDU_addInformationObject(newAsdu, io);
							InformationObject_destroy(io);
							CS104_Slave_enqueueASDU(slave, newAsdu);
							CS101_ASDU_destroy(newAsdu);
						}
					}
					(oldDataPtr + oldDataPtrCtr)->uc = 1;
					(oldDataPtr + oldDataPtrCtr)->uc = iec104Data.uc;
					// printf("addr = %d, old data = %d, new data %d\n", sendObjectAddress, (oldDataPtr + oldDataPtrCtr)->uc, *((signed short int *)shmPtr + i));

					oldDataPtrCtr++;
				}
			}
		}
		else if (asduadd == 7 || asduadd == 8 || asduadd == 9)
		{
			if (isOldDataEmpty || event_log == 1 || Activeconnection >= 1)
			{
				if (event_log == 1 || Activeconnection >= 1)
				{

					for (i = 0; i < (mappingDetailListPtr + mapDetailCtr)->points; i++)
					{
						if ((mappingDetailListPtr + mapDetailCtr)->address_type == 1)
						{
							/* If Address type is Structured */
							iec104ObjectAddressCtr = i;
							sendObjectAddress = objAddrKey + i;
						}
						else
						{
							/* If Address type is Unstructure */
							iec104ObjectAddressCtr = 0;
							objAddrKey = *((mappingDetailListPtr + mapDetailCtr)->object_address + i);
							sendObjectAddress = objAddrKey;
						}
						/* Getting iec104 data from shared memory */
						iec104Data = getValueFromShareMemory(objAddrKey, iec104ObjectAddressCtr, (mappingDetailListPtr + mapDetailCtr)->asdu, sharedMemPoints);
						if (!isOldDataEmpty)
						{
							soldvalue = (oldDataPtr + oldDataPtrCtr)->short_data_signed;
							svalue = iec104Data.short_data_signed;

							tvalue1 = soldvalue + ((soldvalue * pr) / 100); // high
							tvalue = soldvalue - ((soldvalue * pr) / 100);	// low

							if (svalue > 0)
							{
								if ((svalue > tvalue1) || (svalue < tvalue)) /// stripping down the queue
								{
									printf("In spontaneous, measured value scaled VALUE CHANGED where value <= 0.0f. old value = %d, new value = %d ,spam oldvalue low=%d spam oldvalue high= %d\n", soldvalue, svalue, tvalue, tvalue1);

									newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, COMMON_ASDU, false, false);
									io = (InformationObject)MeasuredValueScaledWithCP56Time2a_create(NULL, sendObjectAddress, svalue, IEC60870_QUALITY_GOOD, &newTime);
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

								if ((svalue < tvalue1) || (svalue > tvalue)) /// stripping down the queue
								{
									printf("In spontaneous, measured value scaled VALUE CHANGED where value <= 0.0f. old value = %d, new value = %d ,spam oldvalue low=%d spam oldvalue high= %d\n", soldvalue, svalue, tvalue, tvalue1);

									newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, COMMON_ASDU, false, false);
									io = (InformationObject)MeasuredValueScaledWithCP56Time2a_create(NULL, sendObjectAddress, svalue, IEC60870_QUALITY_GOOD, &newTime);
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
						(oldDataPtr + oldDataPtrCtr)->short_data_signed = iec104Data.short_data_signed;
						// printf("old data = %d, new data %d", (oldDataPtr + oldDataPtrCtr)->short_data_signed, *((signed short int *)shmPtr + i));

						oldDataPtrCtr++;
					}
				}
			}
		}
		else if (asduadd == 10 || asduadd == 11 || asduadd == 12)
		{
			printf("\n In spontaneous, ASDU - 10/11/12 ::-\n");

			if (isOldDataEmpty || event_log == 1 || Activeconnection >= 1)
			{

				for (i = 0; i < (mappingDetailListPtr + mapDetailCtr)->points; i++)
				{
					// printf("\n i = %d, address type : %d", i, (mappingDetailListPtr + mapDetailCtr)->address_type);
					if ((mappingDetailListPtr + mapDetailCtr)->address_type == 1)
					{
						/* If Address type is Structured */
						iec104ObjectAddressCtr = i;
						sendObjectAddress = objAddrKey + i;
					}
					else
					{
						/* If Address type is Unstructure */
						iec104ObjectAddressCtr = 0;
						objAddrKey = *((mappingDetailListPtr + mapDetailCtr)->object_address + i);
						sendObjectAddress = objAddrKey;
					}
					// printf("\n Key : %d", objAddrKey);

					/* Getting iec104 data from shared memory */
					memset(iec104Data.c, '\0', sizeof(iec104Data.c));
					iec104Data = getValueFromShareMemory(objAddrKey, iec104ObjectAddressCtr, (mappingDetailListPtr + mapDetailCtr)->asdu, sharedMemPoints);

					if (!isOldDataEmpty)
					{
						// printf("\n In spontaneous, ASDU - 10/11/12, old data is set %d , new value %f, old value %f ", i, iec104Data.f, (oldDataPtr + oldDataPtrCtr)->f);
						foldvalue = (oldDataPtr + oldDataPtrCtr)->f;
						value = iec104Data.f;
						ftvalue1 = foldvalue + ((foldvalue * pr) / 100); // high
						ftvalue = foldvalue - ((foldvalue * pr) / 100);	 // low

						// printf("\nIn spontaneous, measured value float VALUE CHANGED before if . old value = %f, new value = %f ,spam oldvalue low=%f spam oldvalue high= %f\n", foldvalue, value, ftvalue, ftvalue1);
						if (value > 0.0f)
						{

							// printf("\n VALUE : %f \n", value);
							if ((value > ftvalue1) || (value < ftvalue))
							{
								printf("In... spontaneous, measured value float VALUE CHANGED where value > 0.0f. old value = %f, new value = %f ,spam oldvalue low=%f spam oldvalue high= %f\n", foldvalue, value, ftvalue, ftvalue1);

								newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, COMMON_ASDU, false, false);
								io = (InformationObject)MeasuredValueShortWithCP56Time2a_create(NULL, sendObjectAddress, value, IEC60870_QUALITY_GOOD, &newTime);
								CS101_ASDU_addInformationObject(newAsdu, io);
								InformationObject_destroy(io);
								CS104_Slave_enqueueASDU(slave, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
							else
							{
								;
							}
						}
						else if (value <= 0.0f)
						{

							if ((value < ftvalue1) || (value > ftvalue))
							{
								printf("In spontaneous, measured value float VALUE CHANGED where value <= 0.0f. old value = %f, new value = %f ,spam oldvalue low=%f spam oldvalue high= %f\n", foldvalue, value, ftvalue, ftvalue1);

								newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, COMMON_ASDU, false, false);
								io = (InformationObject)MeasuredValueShortWithCP56Time2a_create(NULL, sendObjectAddress, value, IEC60870_QUALITY_GOOD, &newTime);
								CS101_ASDU_addInformationObject(newAsdu, io);
								InformationObject_destroy(io);
								CS104_Slave_enqueueASDU(slave, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
							else
							{
								;
							}
						}
					}

					value = 0.0f;
					(oldDataPtr + oldDataPtrCtr)->f = iec104Data.f;
					// printf("\n addr = %d, old data = %f, new data %f\n", sendObjectAddress, (oldDataPtr + oldDataPtrCtr)->f, iec104Data.f);

					oldDataPtrCtr++;
				}
			}
		}
		else if (asduadd == 13 || asduadd == 14 || asduadd == 15)
		{

			if (isOldDataEmpty || event_log == 1 || Activeconnection >= 1)
			{

				for (i = 0; i < (mappingDetailListPtr + mapDetailCtr)->points; i++)
				{
					if ((mappingDetailListPtr + mapDetailCtr)->address_type == 1)
					{
						/* If Address type is Structured */
						iec104ObjectAddressCtr = i;
						sendObjectAddress = objAddrKey + i;
					}
					else
					{
						/* If Address type is Unstructure */
						iec104ObjectAddressCtr = 0;
						objAddrKey = *((mappingDetailListPtr + mapDetailCtr)->object_address + i);
						sendObjectAddress = objAddrKey;
					}

					/* Getting iec104 data from shared memory */
					iec104Data = getValueFromShareMemory(objAddrKey, iec104ObjectAddressCtr, (mappingDetailListPtr + mapDetailCtr)->asdu, sharedMemPoints);
					if (!isOldDataEmpty)
					{
						foldvalue = (oldDataPtr + oldDataPtrCtr)->f;
						value = iec104Data.f;
						ftvalue1 = foldvalue + ((foldvalue * pr) / 100); // high
						ftvalue = foldvalue - ((foldvalue * pr) / 100);	 // low

						if (value > 0.0f)
						{

							if ((value > ftvalue1) || (value < ftvalue))
							{
								printf("In spontaneous, measured value float VALUE CHANGED where value > 0.0f. old value = %f, new value = %f ,spam oldvalue low=%f spam oldvalue high= %f\n", foldvalue, value, ftvalue, ftvalue1);

								newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, COMMON_ASDU, false, false);
								io = (InformationObject)MeasuredValueNormalizedWithCP56Time2a_create(NULL, sendObjectAddress, value, IEC60870_QUALITY_GOOD, &newTime);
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

								newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, COMMON_ASDU, false, false);
								io = (InformationObject)MeasuredValueNormalizedWithCP56Time2a_create(NULL, sendObjectAddress, value, IEC60870_QUALITY_GOOD, &newTime);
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
					oldDataPtrCtr++;
				}
			}
		}
		else if (asduadd == 16 || asduadd == 17 || asduadd == 18)
		{
		}
		/* Incrementing mapping details pointer */
		mapDetailCtr++;
	}
	// }

	// fclose(fmain);
	return (0);
}

/**
 * @brief Get the Total mapping string present
 *
 * @return int
 */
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

/**
 * @brief Get the Total 104 tags present
 *
 * @return int
 */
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
	int i = 0;
	printf("\nInside print1\n");
	// printf("%s\n", *((char *)ptr));
	// for (int i = 0; *((char *)ptr + (i * 50)) != '\0'; i++)

	for (i = 0; i < TOTAL_IEC104_MAPPINGS; i++)
	{
		mapDetailsStruct mappingDetail = *(MAP_DETAILS_LIST_PTR + i);
		printf("\ni= %d \t mapid = %d , object address : %d , percentage of change : %f \n", i, mappingDetail.mapid, mappingDetail.object_address, mappingDetail.percentage_of_Change);
		// printf("\ni= %d \t mapid = %d , object address : %d , percentage of change : %f \n", i, ((mapDetailsStruct *)ptr + i)->mapid, ((mapDetailsStruct *)ptr + i)->object_address, ((mapDetailsStruct *)ptr + i)->percentage_of_Change);
		// printf("\ni= %d \t val = %s\n", i, (char *)ptr + (i * 50));
	}
}

bool checkTLSFileExists(char *filename){

	char filePath[300] = {0};

	strcpy(filePath,TLS_UPLOAD_PATH);
	strcat(filePath,filename);


	if (access(filePath, F_OK) == 0) {
		printf("\n File found at %s.\n",filePath);
    	return true;
	} else {
		printf("\n File %s not found!\n",filePath);
		return false;
	}
}


static void
securityEventHandler(void *parameter, TLSEventLevel eventLevel, int eventCode, const char *msg, TLSConnection con)
{
	(void)parameter;

	char peerAddrBuf[60];
	char *peerAddr = NULL;
	const char *tlsVersion = "unknown";

	if (con)
	{
		peerAddr = TLSConnection_getPeerAddress(con, peerAddrBuf);
		tlsVersion = TLSConfigVersion_toString(TLSConnection_getTLSVersion(con));
	}

	printf("[SECURITY EVENT] %s (t: %i, c: %i, version: %s remote-ip: %s)\n", msg, eventLevel, eventCode, tlsVersion, peerAddr);
}

int main(int argc, char **argv)
{
	FILE *fnew, *fsql;
	int openConnections = 0;
	int PORT;
	int ret, i = 0, mapid = -1, temp = -1, tls_min_version = -1;
	char res[SQLITE_RESULT_SIZE];
	char ip1[20] = {0}, ip2[20] = {0}, ip3[20] = {0}, ip4[20] = {0}, tls_own_key_file[100] = {0}, tls_own_cert_file[100] = {0}, tls_ca_cert_file[100] = {0}, tls_allowed_cert_file[100] = {0},tempFilePath[300] = {0};
	char port1[7], surpress_time[6], excute_timeout[6], command_type[2], t0[5], t1[5], t2[5], t3[5], k1[5], w[5], asdu1[4], tout[7];
	float f1;
	TLSConfiguration tlsConfig;

	/* Sets all ip list. Function defined in header file */
	setIPLIST();

	datatypeUnion connectionValue;
	connectionValue.uc = 0;

	/* Updating iec104 client 1 connection status to 0 */
	updateValueToShareMemory(IEC104_CLIENT1_SHEM_ADDR, &connectionValue, 0, TYPE_BINARY, 1);

	/* Updating iec104 client 2 connection status to 0 */
	updateValueToShareMemory(IEC104_CLIENT2_SHEM_ADDR, &connectionValue, 0, TYPE_BINARY, 1);

	/* Updating iec104 client 3 connection status to 0 */
	updateValueToShareMemory(IEC104_CLIENT3_SHEM_ADDR, &connectionValue, 0, TYPE_BINARY, 1);

	/* Updating iec104 client 4 connection status to 0 */
	updateValueToShareMemory(IEC104_CLIENT4_SHEM_ADDR, &connectionValue, 0, TYPE_BINARY, 1);


	fnew = popen("sqlite3 /www/pages/iec104/db/iec104 \'select ip1,ip2,ip3,ip4,port,stime,outtime,ctype,t0,t1,t2,t3,k,w,asdu,tls_own_key_file,tls_own_cert_file,tls_ca_cert_file,tls_allowed_cert_file,tls_enable,tls_min_version from iecConfig\'", "r");
	fscanf(fnew, "%20[^|]|%20[^|]|%20[^|]|%20[^|]|%7[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%100[^|]|%100[^|]|%100[^|]|%100[^|]|%d|%d", ip1, ip2, ip3, ip4, port1, surpress_time, excute_timeout, command_type, t0, t1, t2, t3, k1, w, asdu1, tls_own_key_file, tls_own_cert_file, tls_ca_cert_file, tls_allowed_cert_file, &TLS_ENABLED, &tls_min_version);
	pclose(fnew);

	printf("port =%s,surpress_time=%s excute_timeout=%s command_type=%s t0=%s,t1=%s,t2=%s,t3=%s,k=%s,w=%s,asdu1=%s,tout=%s,tls_enable=%d,tls_min_version=%d,tls_own_key_file=%s,tls_own_cert_file=%s,tls_ca_cert_file=%s,tls_allowed_cert_file=%s  \n", port1, surpress_time, excute_timeout, command_type, t0, t1, t2, t3, k1, w, asdu1, tout, TLS_ENABLED, tls_min_version, tls_own_key_file, tls_own_cert_file, tls_ca_cert_file, tls_allowed_cert_file);
	PORT = atoi(port1);
	COMMON_ASDU = atoi(asdu1);

	/* Enable/Disable iec104 Communication Debugging */
	Lib60870_enableDebugOutput(false);

printf("\n %s ", tls_own_key_file);
	// setSHMIdList();
	/* Getting total iec104 tags present */
	int totalTags = getTotal104Tags();

	if(totalTags <= 0){
		printf("\nNo mapped tags found for IEC104 slave!\n");
		return 0;
	}



	/* Declaring total iec104 tags for holding old data */
	datatypeUnion oldValArr[totalTags];

	/* Getting IEC104 Mapping details */
	TOTAL_IEC104_MAPPINGS = getTotalIEC104Str();

	/* Declaring iec104 structure */
	mapDetailsStruct mappingDetails[TOTAL_IEC104_MAPPINGS];

	
	i = 0;

	/* Updated with AI/DI rows set to below string if not working properly */
	fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'SELECT map.mapid, CASE WHEN mod_iec.mapid IS NULL THEN map.object_address ELSE mod_iec.object_address END, map.bit_masking, map.slave_type, map.address_type, map.points, map.group_id, map.periodic_level, map.event_log, map.percentage FROM map LEFT OUTER JOIN modbus_iec104_map as mod_iec ON mod_iec.mapid = map.mapid GROUP BY map.mapid HAVING MIN(mod_iec.object_address) OR MIN(map.object_address) ORDER BY map.address_type DESC,map.slave_type;\';", "r");

	/* WIthout AI/DI only modbus mappings .*/
	// fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'SELECT map.mapid, mod_iec.object_address, map.bit_masking, map.slave_type, map.address_type, map.points, map.group_id, map.periodic_level, map.event_log, map.percentage FROM map INNER JOIN modbus_iec104_map as mod_iec ON mod_iec.mapid = map.mapid GROUP BY mod_iec.mapid HAVING MIN(mod_iec.object_address) ORDER BY map.address_type DESC,map.slave_type;\';", "r");
	while (fgets(res, sizeof(res), fsql) != NULL)
	{
		printf("\n res = %s", res);
		sscanf(res, "%d|%d|%d|%d|%d|%d|%d|%d|%d|%f", &mapid, &mappingDetails[i].object_address, &mappingDetails[i].bit_masking, &mappingDetails[i].asdu, &mappingDetails[i].address_type, &mappingDetails[i].points, &mappingDetails[i].group, &mappingDetails[i].periodic_interval, &temp, &f1);

		/* Using temporary variable for setting values */
		mappingDetails[i].mapid = mapid;
		mappingDetails[i].event_log = temp == 1 ? true : false;
		mappingDetails[i].percentage_of_Change = f1;

		printf("i=%d, mapid = %d, object_address = %d, bit_masking = %d, slave_type = %d, address_type = %d, points = %d, group_id = %d, periodic_level = %d, event_log = %d, percentage = %f", i, mappingDetails[i].mapid, mappingDetails[i].object_address, mappingDetails[i].bit_masking, mappingDetails[i].asdu, mappingDetails[i].address_type, mappingDetails[i].points, mappingDetails[i].group, mappingDetails[i].periodic_interval, mappingDetails[i].event_log, mappingDetails[i].percentage_of_Change);

		if (mappingDetails[i].address_type == 0)
		{
			setUnstructuredMappingDetails(&mappingDetails[i]);
		}

		// printf("IEC104 Str %d = %s\n", i, percOfChangeList[i]);
		f1 = 0.0;
		temp = 0;
		i++;
	}
	pclose(fsql);

	/* Setting mapping Details to be globally accessible */
	MAP_DETAILS_LIST_PTR = mappingDetails;

	/* Testing for getting string of mapping */
	// print1((void *)mappingDetails);
	// return 0;

	/* Initializing oldata array with new value */
	spontaneousData(0, oldValArr, true, mappingDetails);

	/* Add Ctrl-C handler */
	signal(SIGINT, sigint_handler);

	if (TLS_ENABLED)
	{

		/* Checking if file exists for tls*/
		if(!checkTLSFileExists(tls_own_key_file) || !checkTLSFileExists(tls_own_cert_file)  || !checkTLSFileExists(tls_ca_cert_file)  || !checkTLSFileExists(tls_allowed_cert_file) ){
			return 0;
		}

		/* If TLS enabled from UI*/

		tlsConfig = TLSConfiguration_create();

		TLSConfiguration_setEventHandler(tlsConfig, securityEventHandler, NULL);

		TLSConfiguration_setMinTlsVersion(tlsConfig, tls_min_version);

		TLSConfiguration_setChainValidation(tlsConfig, false);
		TLSConfiguration_setAllowOnlyKnownCertificates(tlsConfig, true);

		strcpy(tempFilePath,TLS_UPLOAD_PATH);
		strcat(tempFilePath,tls_own_key_file);
		TLSConfiguration_setOwnKeyFromFile(tlsConfig,tempFilePath, NULL);
		memset(tempFilePath,'\0',sizeof(tempFilePath));

		strcpy(tempFilePath,TLS_UPLOAD_PATH);
		strcat(tempFilePath,tls_own_cert_file);
		TLSConfiguration_setOwnCertificateFromFile(tlsConfig,tempFilePath);
		memset(tempFilePath,'\0',sizeof(tempFilePath));

		strcpy(tempFilePath,TLS_UPLOAD_PATH);
		strcat(tempFilePath,tls_ca_cert_file);
		TLSConfiguration_addCACertificateFromFile(tlsConfig,tempFilePath);
		memset(tempFilePath,'\0',sizeof(tempFilePath));

		strcpy(tempFilePath,TLS_UPLOAD_PATH);
		strcat(tempFilePath,tls_allowed_cert_file);
		TLSConfiguration_addAllowedCertificateFromFile(tlsConfig, tempFilePath);
		memset(tempFilePath,'\0',sizeof(tempFilePath));

		// TLSConfiguration_setOwnCertificateFromFile(tlsConfig, "/home/root/straton_mz_tls/SLAVE1.crt");
		// TLSConfiguration_addCACertificateFromFile(tlsConfig, "/home/root/straton_mz_tls/CACOMMON.crt");

		// TLSConfiguration_addAllowedCertificateFromFile(tlsConfig, "/home/root/straton_mz_tls/MASTER.crt");

		// TLSConfiguration_setRenegotiationTime(tlsConfig, 1000);

		slave = CS104_Slave_createSecure(100, 100, tlsConfig);
	}
	else
	{

		/* create a new slave/server instance with default connection parameters and
		 * default message queue size */
		slave = CS104_Slave_create(100, 100);
	}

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
	CS104_Slave_setInterrogationHandler(slave, interrogationHandler, (void *)mappingDetails);

	/* set handler for other message types */
	CS104_Slave_setASDUHandler(slave, asduHandler, NULL);

	CS104_Slave_setConnectionRequestHandler(slave, connectionRequestHandler, NULL);

	CS104_Slave_setConnectionEventHandler(slave, connectionEventHandler, NULL);

	/* Set server mode to allow multiple clients using the application layer
	 * NOTE: library has to be compiled with CONFIG_CS104_SUPPORT_SERVER_MODE_CONNECTION_IS_REDUNDANCY_GROUP enabled (=1)
	 */
	// CS104_Slave_setServerMode(slave, CS104_MODE_CONNECTION_IS_REDUNDANCY_GROUP);
	CS104_Slave_setServerMode(slave, CS104_MODE_MULTIPLE_REDUNDANCY_GROUPS);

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
		// printf("END\n");
		Thread_sleep(1500);
		// Thread_sleep(2500);
		ret = spontaneousData(ret, oldValArr, false, mappingDetails); // spontaneous data calculation
		// printf("END1\n");
		printf("ret=%d\n", ret);
		// sleep(1);
	}

	CS104_Slave_stop(slave);

exit_program:

	if (TLS_ENABLED)
	{

		TLSConfiguration_destroy(tlsConfig);
	}
	CS104_Slave_destroy(slave);
}