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

/* iec104 inbuilt header files*/
#include "iec60870_slave.h"
#include "cs104_slave.h"
#include "hal_thread.h"
#include "hal_time.h"
#include "tls_config.h"

#define SINGLE_CMD_TEST 1
#define DOUBLE_COMMAND_TEST 1
#define END_OF_INITIALIZATION_TEST 0

/* Current File 'multi_server_shm.c' Debugging on/off */
#define DEBUG_ON 1

/* Custom Header File*/
#include "modbusIEC104Common.h"
#include "iec104_custom/additional_func.h"
#include "iec104_custom/shared_memory.h"
#if SINGLE_CMD_TEST
#include "iec104_custom/command_helper.h"
#endif

#define TEST_DATA 0

#define TLS_UPLOAD_PATH "/www/pages/iec104/tls/"

// declared in iec104_custom/additional_func.h
extern mapDetailsStruct *MAP_DETAILS_LIST_PTR;
extern int TOTAL_IEC104_MAPPINGS;

// declared in iec104_custom/command_helper.h
#if SINGLE_CMD_TEST
extern cmdMapDetails *MAP_CMD_DETAILS_LIST_PTR;
extern int TOTAL_IEC104_COMMAND_MAPPINGS;
extern int SELECT_TIMEOUT;
#endif

static bool running = true;

// unsigned short	int dinew[5],diold[5];
uint16_t periodicAlert = 0, periodicData = 0, Activeconnection = 0, BG_THREAD_RUNNING = 0, BG_SCAN_INTERVAL = 0;
static CS101_AppLayerParameters appLayerParameters;
static CS104_APCIParameters conParameters;
static CS104_Slave slave;
int SHM_IDLIST[100];
int NT_FLAG_SHM_IDLIST[100];

typedef struct sMasterConnection *MasterConnection;

pthread_t BACKGROUND_SCAN_THREADID = -1;

bool readValueFromSharedMemory(int receivedCOT, int receivedCommonASDU, IMasterConnection connection)
{
    uint_fast16_t mapDetailCtr = 0, prevASDU = -1, maxAllowedPoints = 0, unstructuredPointsCtr = 0, cot = 0, ntValue = 0, sendObjectAddress = 0, objAddrKey = 0, sharedMemPoints = 1;
    mapDetailsStruct mappingDetail;
    bool noCommonASDUFound = true;

    /* IEC104 Declaration */
    CS101_ASDU newAsdu;
    InformationObject io;
    QualityDescriptor qualityDesc;

    if (receivedCOT != CS101_COT_PERIODIC && (receivedCOT < CS101_COT_INTERROGATED_BY_STATION) && (receivedCOT > CS101_COT_INTERROGATED_BY_GROUP_16))
    {
        printf("\n **WRONG CAUSE OF TRANSMISSION RECEIVED **\n");
        return true;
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

        printf("\n->In readValueFromSharedMemory, Str %d : mapid = %d, object_address = %d, bit_masking = %d, slave_type = %d, address_type = %d, points = %d,common_asdu = %d, group_id = %d, periodic_level = %d, event_log = %d, percentage = %f", mapDetailCtr, mappingDetail.mapid, mappingDetail.object_address, mappingDetail.bit_masking, mappingDetail.asdu, mappingDetail.address_type, mappingDetail.points, mappingDetail.common_asdu, mappingDetail.group, mappingDetail.periodic_interval, mappingDetail.event_log, mappingDetail.percentage_of_Change);

        /* Skipping current mapping if periodic is disabled */
        if ((receivedCOT == CS101_COT_PERIODIC && mappingDetail.periodic_interval != 1) || ((receivedCOT >= CS101_COT_INTERROGATED_BY_STATION && receivedCOT <= CS101_COT_INTERROGATED_BY_GROUP_16) && (receivedCommonASDU != 65535) && (mappingDetail.common_asdu != receivedCommonASDU)))
        {
            if (prevASDU != -1 && mappingDetail.address_type == 0 && unstructuredPointsCtr != 0)
            {
                if (receivedCOT == CS101_COT_PERIODIC)
                {

                    CS104_Slave_enqueueASDU(slave, newAsdu);
                }
                else
                {
                    IMasterConnection_sendASDU(connection, newAsdu);
                }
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
        else if (ntValue == 2)
        {
            qualityDesc = IEC60870_QUALITY_INVALID;
        }
        else
        {
            qualityDesc = IEC60870_QUALITY_NON_TOPICAL;
        }

        objAddrKey = (int)mappingDetail.object_address;
        noCommonASDUFound = false;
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

                    newAsdu = CS101_ASDU_create(appLayerParameters, true, cot, 0, mappingDetail.common_asdu, false, false);
                }
                else
                {

                    newAsdu = CS101_ASDU_create(appLayerParameters, false, cot, 0, mappingDetail.common_asdu, false, false);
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

    /* If received Cause of Transfer i.e. COT is interrogation and out of all mappings no matching casdu found then return '46 : unknown Common asdu error' */
    if ((receivedCOT >= CS101_COT_INTERROGATED_BY_STATION && receivedCOT <= CS101_COT_INTERROGATED_BY_GROUP_16) && noCommonASDUFound)
    {
        return false;
    }
    return true;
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

        printf("\n->In readValueFromSharedMemory, Str %d : mapid = %d, object_address = %d, bit_masking = %d, slave_type = %d, address_type = %d, points = %d,common_asdu = %d, group_id = %d, periodic_level = %d, event_log = %d, percentage = %f", mapDetailCtr, mappingDetail.mapid, mappingDetail.object_address, mappingDetail.bit_masking, mappingDetail.asdu, mappingDetail.address_type, mappingDetail.points, mappingDetail.common_asdu, mappingDetail.group, mappingDetail.periodic_interval, mappingDetail.event_log, mappingDetail.percentage_of_Change);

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
        else if (ntValue == 2)
        {
            qualityDesc = IEC60870_QUALITY_INVALID;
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

                    newAsdu = CS101_ASDU_create(appLayerParameters, true, cot, 0, mappingDetail.common_asdu, false, false);
                }
                else
                {

                    newAsdu = CS101_ASDU_create(appLayerParameters, false, cot, 0, mappingDetail.common_asdu, false, false);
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
    readValueFromSharedMemory(CS101_COT_PERIODIC, -1, NULL);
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
    printf("\n * CLOCK SYNC HANDLER *\n");
    char command[120] = {0};
    printf(" In clocksynchandler, Process time sync command with time. ");
    printCP56Time2a(newTime);
    uint16_t receivedCommonASDU = CS101_ASDU_getCA(asdu);

    // if (receivedCommonASDU < 1 || receivedCommonASDU > 65535 || !isCommonASDUAvailable(asdu))
    // {
    // 	CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_CA);
    // 	IMasterConnection_sendASDU(connection, asdu);
    // 	// CS101_ASDU_destroy(asdu);
    // 	return false;
    // }

    /*Check ntp status. If ntp service is active  then return false i.e. negative confirmation / inactive then set time and return false i.e. positive confirmation*/
    if (getNTPStatus())
    {
        printf("\n NTP Status is active. So not setting new time.\n");
        return false; // negative confirmation
    }
    else
    {
        printf("\n NTP Status is deactive");
    }

    // printf("\n 20%02i-%02i-%02i %02i:%02i:%02i\n", CP56Time2a_getYear(newTime), CP56Time2a_getMonth(newTime), CP56Time2a_getDayOfMonth(newTime), CP56Time2a_getHour(newTime), CP56Time2a_getMinute(newTime), CP56Time2a_getSecond(newTime));

    /* "date -s "YYYY-MM-dd hh:mm:ss" " */
    sprintf(command, "date -s \"20%02i-%02i-%02i %02i:%02i:%02i\"", CP56Time2a_getYear(newTime), CP56Time2a_getMonth(newTime), CP56Time2a_getDayOfMonth(newTime), CP56Time2a_getHour(newTime), CP56Time2a_getMinute(newTime), CP56Time2a_getSecond(newTime));

    // IMasterConnection_sendASDU(connection, asdu);

    // sprintf(command, "date -s \'%02i-%02i%02i%02i%02i%02i\'", newTime->encodedValue[5], newTime->encodedValue[4], newTime->encodedValue[3], newTime->encodedValue[2], newTime->encodedValue[6]);

    // sprintf(command,"timedatectl set-time \"20%02i-%02i-%02i %02i:%02i:%02i\"",newTime->encodedValue[6],newTime->encodedValue[5],newTime->encodedValue[4],newTime->encodedValue[3],newTime->encodedValue[2],  CP56Time2a_getSecond(newTime));

    printf("command=%s\n", command);
    system(command);

    if (!isDatetimeSetToNew(newTime))
    {
        return false;
    }
    // return false; // for negative confirmation
    return true; // for positive confirmation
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

        if (receivedCommonASDU < 1 || receivedCommonASDU > 65535)
        {
            printf("\n In interrogation wrong Common ASDU received '%d'\n", receivedCommonASDU);

            /* Sending unknown common asdu error if it is not in range 1-65535*/
            CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_CA);

            IMasterConnection_sendASDU(connection, asdu);

            return true;
        }

        // printf("\n Inside if (qoi>=20 && qoi <=36) \n");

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

        if (!readValueFromSharedMemory(qoi, receivedCommonASDU, connection))
        {
            /* If no interrogation asdu is sent then return unknown asdu received */
            CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_CA);

            IMasterConnection_sendASDU(connection, asdu);

            return true;
        }

        // only handle station interrogation
        CS101_AppLayerParameters alParams = IMasterConnection_getApplicationLayerParameters(connection);
        IMasterConnection_sendACT_CON(connection, asdu, false);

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

    // if (!isCommonASDUAvailable(asdu) || !isCmdCommonASDUAvailable(asdu))
    // {
    // 	CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_CA);
    // 	IMasterConnection_sendASDU(connection, asdu);
    // 	return true;
    // }

    if (CS101_ASDU_getTypeID(asdu) == C_RD_NA_1)
    {
        /*READ COMMAND */

        if (!isCommonASDUAvailable(asdu))
        {
            CS101_ASDU_setNegative(asdu, true);
            CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_CA);
            IMasterConnection_sendASDU(connection, asdu);
            return true;
        }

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
            CS101_ASDU_setNegative(asdu, true);
            CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_IOA);
        }

        IMasterConnection_sendASDU(connection, asdu);
        return true;
    }
    else if (CS101_ASDU_getTypeID(asdu) == C_SC_NA_1)
    {
        printf("In asdu handler, received single command\n");

        if (!isCmdCommonASDUAvailable(asdu))
        {
            CS101_ASDU_setNegative(asdu, true);
            CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_CA);
            IMasterConnection_sendASDU(connection, asdu);
            return true;
        }

        if (CS101_ASDU_getCOT(asdu) == CS101_COT_ACTIVATION)
        {
            InformationObject io = CS101_ASDU_getElement(asdu, 0);
#if SINGLE_CMD_TEST
            unsigned int commandObjectAddress = InformationObject_getObjectAddress(io);

            int commandObjectIndex = getCommandObjectAddressIndex(commandObjectAddress, getCustomTypeIDFromIEC104Standard(CS101_ASDU_getTypeID(asdu)));
            // cmdMapDetails *mappedCommandObjectAddress = getCommandObjectAddressAvailable(commandObjectAddress, getCustomTypeIDFromIEC104Standard(CS101_ASDU_getTypeID(asdu)));
            if (commandObjectIndex != -1)
            {
                SingleCommand sc = (SingleCommand)io;

                /**
                 * @brief If received command has select operation and mapped command address is not configured for select before operate
                 *  or  If received command has execute operation and mapped command address is configured for select before operate and previously select before operate is not set then return with negative confirmation
                 */
                if ((SingleCommand_isSelect(sc) && !isObjectAddressSelectBeforeOperate(commandObjectIndex)) || (!SingleCommand_isSelect(sc) && isObjectAddressSelectBeforeOperate(commandObjectIndex) && !isObjectAddressSelectReceived(commandObjectIndex)))
                {
                    printf("\n 1.1");
                    CS101_ASDU_setNegative(asdu, true);
                    CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
                    IMasterConnection_sendASDU(connection, asdu);

                    // CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_TERMINATION);
                    // IMasterConnection_sendASDU(connection, asdu);

                    return true; // sending negative acknowledgement
                                 // saveCommandSelectTime(commandObjectAddress);
                }

                printf("\n 1.2");

                if (SingleCommand_isSelect(sc))
                {
                    /* setting current select time */
                    setObjectAddressSelectOperationReceivedTime(commandObjectIndex);

                    /* Select Timeout is left by using threading and structure 'selectTimeoutThreadDetails' defined in command_helper.h*/
                    /* ------------------------------ */

                    CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
                    IMasterConnection_sendASDU(connection, asdu);

                    return true;
                }
                else
                {
                    /* Execute command */
                    printf("\n 1.3");

                    if (isObjectAddressSelectBeforeOperate(commandObjectIndex) && isObjectAddressSelectTimeoutExceeded(commandObjectIndex))
                    {
                        CS101_ASDU_setNegative(asdu, true);
                        CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
                        IMasterConnection_sendASDU(connection, asdu);

                        // CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_TERMINATION);
                        // IMasterConnection_sendASDU(connection, asdu);

                        return true;
                    }

                    printf("\n 1.4");

                    resetObjectAddressSelectOperation(commandObjectIndex);
                    printf("\n 1.5");

                    printCmd();
                    executeObjectAddressSingleCommand(commandObjectIndex, SingleCommand_getQU(sc), SingleCommand_getState(sc));
                    printf("\n 1.6");
                }

                // if (CS101_ASDU_getTypeID(asdu) == C_SC_NA_1)
                // {
                // 	printf("IOA=%i state=%i qualifier=%i state=%i\n", InformationObject_getObjectAddress(io), SingleCommand_getState(sc), SingleCommand_getQU(sc), SingleCommand_isSelect(sc));
                // }
                // else
                // { // timecommand
                // }

                // printf("IOA: %i switch to %i\n", InformationObject_getObjectAddress(io),SingleCommand_getState(sc));
                CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
                IMasterConnection_sendASDU(connection, asdu);

                CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_TERMINATION);
                IMasterConnection_sendASDU(connection, asdu);
            }
            else
            {
                printf("In asduhandler, single command, unknown IOA received! \n");
                CS101_ASDU_setNegative(asdu, true);
                CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_IOA);
                IMasterConnection_sendASDU(connection, asdu);
            }
#endif
            InformationObject_destroy(io);
        }
        else
        {
            CS101_ASDU_setNegative(asdu, true);
            CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_COT);
            IMasterConnection_sendASDU(connection, asdu);
        }

        return true;
    }
    else if (CS101_ASDU_getTypeID(asdu) == C_DC_NA_1)
    {
        printf("\n In double command");

        if (!isCmdCommonASDUAvailable(asdu))
        {
            CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_CA);
            IMasterConnection_sendASDU(connection, asdu);
            return true;
        }

        if (CS101_ASDU_getCOT(asdu) == CS101_COT_ACTIVATION)
        {
            InformationObject io = CS101_ASDU_getElement(asdu, 0);
#if DOUBLE_COMMAND_TEST
            unsigned int commandObjectAddress = InformationObject_getObjectAddress(io);
            int commandObjectIndex = getCommandObjectAddressIndex(commandObjectAddress, getCustomTypeIDFromIEC104Standard(CS101_ASDU_getTypeID(asdu)));

            if (commandObjectIndex != -1)
            {
                DoubleCommand dc = (DoubleCommand)io;

                /**
                 * @brief If received command has select operation and mapped command address is not configured for select before operate
                 *  or  If received command has execute operation and mapped command address is configured for select before operate and previously select before operate is not set then return with negative confirmation
                 */
                if ((DoubleCommand_isSelect(dc) && !isObjectAddressSelectBeforeOperate(commandObjectIndex)) || (!DoubleCommand_isSelect(dc) && isObjectAddressSelectBeforeOperate(commandObjectIndex) && !isObjectAddressSelectReceived(commandObjectIndex)))
                {
                    printf("\n 3.1");
                    CS101_ASDU_setNegative(asdu, true);
                    CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
                    IMasterConnection_sendASDU(connection, asdu);

                    CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_TERMINATION);
                    IMasterConnection_sendASDU(connection, asdu);

                    return true; // sending negative acknowledgement
                                 // saveCommandSelectTime(commandObjectAddress);
                }
                printf("\n 3.2");

                if (DoubleCommand_isSelect(dc))
                {
                    /* setting current select time */
                    setObjectAddressSelectOperationReceivedTime(commandObjectIndex);

                    /* Select Timeout is left by using threading and structure 'selectTimeoutThreadDetails' defined in command_helper.h*/
                    /* ------------------------------ */

                    CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
                    IMasterConnection_sendASDU(connection, asdu);

                    return true;
                }
                else
                {
                    /* Execute command */
                    printf("\n 3.3");

                    if (isObjectAddressSelectBeforeOperate(commandObjectIndex) && isObjectAddressSelectTimeoutExceeded(commandObjectIndex))
                    {
                        CS101_ASDU_setNegative(asdu, true);
                        CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
                        IMasterConnection_sendASDU(connection, asdu);

                        CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_TERMINATION);
                        IMasterConnection_sendASDU(connection, asdu);

                        return true;
                    }
                    printf("\n 3.4");

                    resetObjectAddressSelectOperation(commandObjectIndex);
                    printf("\n 3.5");

                    printCmd();
                    executeObjectAddressDoubleCommand(commandObjectIndex, DoubleCommand_getQU(dc), DoubleCommand_getState(dc));
                    printf("\n 3.6");
                }
            }
            else
            {
                CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_IOA);
            }

#endif

            InformationObject_destroy(io);
        }
        else
        {
            CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_COT);
        }
        IMasterConnection_sendASDU(connection, asdu);

        CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_TERMINATION);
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
    else if (CS101_ASDU_getTypeID(asdu) == M_EI_NA_1)
    {
        /* End of Initialization handling */
    }
    else
    {
        // CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_TYPE_ID);
        // IMasterConnection_sendASDU(connection, asdu);
        return false;
    }
    return false;
}

static bool connectionRequestHandler(void *parameter, const char *ipAddress)
{
    char ip1[20], ip2[20], ip3[20], ip4[20], p1[5], p2[5], p3[5], p4[5], peanble[5], bgscan_enable[5];
    int bgscanTime = 0;
    printf("New connection from %s \n", ipAddress);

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
    system("date");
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
#if END_OF_INITIALIZATION_TEST

        printf("\n In connectionEventHandler, sending EOI to ip '%s'", ip);
        CS101_ASDU newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_INITIALIZED, 0, 1, false, false);

        EndOfInitialization eoi;

        eoi = EndOfInitialization_create(eoi, 1);
        CS101_ASDU_addInformationObject(newAsdu, (InformationObject)eoi);

        InformationObject_destroy((InformationObject)eoi);
        // InformationObject io = EndOfInitialization_initi
        CS101_ASDU_setTypeID(newAsdu, M_EI_NA_1);

        IMasterConnection_sendASDU(con, newAsdu);

        CS101_ASDU_destroy(newAsdu);

#endif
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
#if DEBUG_ON
    printf("\n * SPONTANEOUS * \n");
#endif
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

#if DEBUG_ON
    printf("spontaneous time : %02i %02i %02i %02i %02i %02i %02i \n", newTime.encodedValue[0], newTime.encodedValue[1], newTime.encodedValue[2], newTime.encodedValue[3], newTime.encodedValue[4], newTime.encodedValue[5], newTime.encodedValue[6]);
#endif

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
#if DEBUG_ON
    printf("\n In spontaneous total strings : %d", TOTAL_IEC104_MAPPINGS);
#endif
    while (mapDetailCtr < TOTAL_IEC104_MAPPINGS)
    {
#if DEBUG_ON
        printf("\nIn spontaneous, Str %d : mapid = %d, object_address = %d, bit_masking = %d, slave_type = %d, address_type = %d, points = %d, common_asdu = %d, group_id = %d, periodic_level = %d, event_log = %d, percentage = %f", mapDetailCtr, (mappingDetailListPtr + mapDetailCtr)->mapid, (mappingDetailListPtr + mapDetailCtr)->object_address, (mappingDetailListPtr + mapDetailCtr)->bit_masking, (mappingDetailListPtr + mapDetailCtr)->asdu, (mappingDetailListPtr + mapDetailCtr)->address_type, (mappingDetailListPtr + mapDetailCtr)->points, (mappingDetailListPtr + mapDetailCtr)->common_asdu, (mappingDetailListPtr + mapDetailCtr)->group, (mappingDetailListPtr + mapDetailCtr)->periodic_interval, (mappingDetailListPtr + mapDetailCtr)->event_log, (mappingDetailListPtr + mapDetailCtr)->percentage_of_Change);
#endif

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

            if (isOldDataEmpty || event_log == 1 || Activeconnection >= 1)
            {
#if DEBUG_ON
                printf("\n In spontaneous, ASDU - 1/2/3 \n");
#endif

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
#if DEBUG_ON
                            printf("In spontaneous, single point VALUE CHANGED. Old Value = %d , new value = %d\n", (oldDataPtr + oldDataPtrCtr)->uc, iec104Data.uc);
#endif
                            newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, (mappingDetailListPtr + mapDetailCtr)->common_asdu, false, false);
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
#if DEBUG_ON
                printf("\n In spontaneous, ASDU - 4/5/6 \n");
#endif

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
#if DEBUG_ON
                            printf("In spontaneous, double point VALUE CHANGED. Old Value = %d , new value = %d\n", (oldDataPtr + oldDataPtrCtr)->uc, iec104Data.uc);
#endif
                            newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, (mappingDetailListPtr + mapDetailCtr)->common_asdu, false, false);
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
                            tvalue = soldvalue - ((soldvalue * pr) / 100);  // low

                            if (svalue > 0)
                            {
                                if ((svalue > tvalue1) || (svalue < tvalue)) /// stripping down the queue
                                {
#if DEBUG_ON
                                    printf("In spontaneous, measured value scaled VALUE CHANGED where value <= 0.0f. old value = %d, new value = %d ,spam oldvalue low=%d spam oldvalue high= %d\n", soldvalue, svalue, tvalue, tvalue1);
#endif

                                    newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, (mappingDetailListPtr + mapDetailCtr)->common_asdu, false, false);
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
#if DEBUG_ON
                                    printf("In spontaneous, measured value scaled VALUE CHANGED where value <= 0.0f. old value = %d, new value = %d ,spam oldvalue low=%d spam oldvalue high= %d\n", soldvalue, svalue, tvalue, tvalue1);
#endif

                                    newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, (mappingDetailListPtr + mapDetailCtr)->common_asdu, false, false);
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
#if DEBUG_ON
            printf("\n In spontaneous, ASDU - 10/11/12 ::-\n");
#endif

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
                        ftvalue = foldvalue - ((foldvalue * pr) / 100);  // low

                        // printf("\nIn spontaneous, measured value float VALUE CHANGED before if . old value = %f, new value = %f ,spam oldvalue low=%f spam oldvalue high= %f\n", foldvalue, value, ftvalue, ftvalue1);
                        if (value > 0.0f)
                        {

                            // printf("\n VALUE : %f \n", value);
                            if ((value > ftvalue1) || (value < ftvalue))
                            {
#if DEBUG_ON
                                printf("In... spontaneous, measured value float VALUE CHANGED where value > 0.0f. old value = %f, new value = %f ,spam oldvalue low=%f spam oldvalue high= %f\n", foldvalue, value, ftvalue, ftvalue1);
#endif

                                newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, (mappingDetailListPtr + mapDetailCtr)->common_asdu, false, false);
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
#if DEBUG_ON
                                printf("In spontaneous, measured value float VALUE CHANGED where value <= 0.0f. old value = %f, new value = %f ,spam oldvalue low=%f spam oldvalue high= %f\n", foldvalue, value, ftvalue, ftvalue1);
#endif

                                newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, (mappingDetailListPtr + mapDetailCtr)->common_asdu, false, false);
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
                        ftvalue = foldvalue - ((foldvalue * pr) / 100);  // low

                        if (value > 0.0f)
                        {

                            if ((value > ftvalue1) || (value < ftvalue))
                            {
#if DEBUG_ON
                                printf("In spontaneous, measured value float VALUE CHANGED where value > 0.0f. old value = %f, new value = %f ,spam oldvalue low=%f spam oldvalue high= %f\n", foldvalue, value, ftvalue, ftvalue1);
#endif

                                newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, (mappingDetailListPtr + mapDetailCtr)->common_asdu, false, false);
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
#if DEBUG_ON
                                printf("In spontaneous, measured value float VALUE CHANGED where value <= 0.0f. old value = %f, new value = %f ,spam oldvalue low=%f spam oldvalue high= %f\n", foldvalue, value, ftvalue, ftvalue1);
#endif

                                newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, (mappingDetailListPtr + mapDetailCtr)->common_asdu, false, false);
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

int main(int argc, char **argv)
{
    struct timespec tv;

    FILE *fnew, *fsql;
    int openConnections = 0;
    int PORT;
    int ret, i = 0, mapid = -1, temp = -1, tls_min_version = -1;
    char res[SQLITE_RESULT_SIZE];
    char ip1[20] = {0}, ip2[20] = {0}, ip3[20] = {0}, ip4[20] = {0};
    char port1[7], surpress_time[6], excute_timeout[6], command_type[2], t0[5], t1[5], t2[5], t3[5], k1[5], w[5], asdu1[4], tout[7];
    float f1;
    int apdu_data_size = 0, cot_size = 0, casdu_size = 0, ioa_size = 0;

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

    fnew = popen("sqlite3 /www/pages/iec104/db/iec104 \'select common_asdu_size,cot_size,ioa_size,apdu_data_size,ip1,ip2,ip3,ip4,port,stime,select_timeout,ctype,t0,t1,t2,t3,k,w,asdu from iecConfig\'", "r");
    fscanf(fnew, "%d|%d|%d|%d|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%7[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]", &casdu_size, &cot_size, &ioa_size, &apdu_data_size, ip1, ip2, ip3, ip4, port1, surpress_time, excute_timeout, command_type, t0, t1, t2, t3, k1, w, asdu1);

    // fnew = popen("sqlite3 /www/pages/iec104/db/iec104 \'select ip1,ip2,ip3,ip4,port,stime,select_timeout,ctype,t0,t1,t2,t3,k,w,asdu,tls_own_key_file,tls_own_cert_file,tls_ca_1_cert_file,tls_allowed_1_cert_file,tls_ca_2_cert_file,tls_allowed_2_cert_file,tls_ca_3_cert_file,tls_allowed_3_cert_file,tls_ca_4_cert_file,tls_allowed_4_cert_file,tls_enable,tls_min_version,renegotiation_time,session_resumption_enable,session_resumption_interval,allow_only_known_cert,common_asdu_size,cot_size,ioa_size,apdu_data_size from iecConfig\'", "r");
    // fscanf(fnew, "%20[^|]|%20[^|]|%20[^|]|%20[^|]|%7[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%100[^|]|%100[^|]|%100[^|]|%100[^|]|%100[^|]|%100[^|]|%100[^|]|%100[^|]|%100[^|]|%100[^|]|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d", ip1, ip2, ip3, ip4, port1, surpress_time, excute_timeout, command_type, t0, t1, t2, t3, k1, w, asdu1, tls_own_key_file, tls_own_cert_file, tls_ca_1_cert_file, tls_allowed_1_cert_file, tls_ca_2_cert_file, tls_allowed_2_cert_file, tls_ca_3_cert_file, tls_allowed_3_cert_file, tls_ca_4_cert_file, tls_allowed_4_cert_file, &TLS_ENABLED, &tls_min_version, &tls_renegotiation_interval, &tls_enable_session_resumpt, &tls_session_resumption_interval, &tls_allow_only_known_cert, &casdu_size, &cot_size, &ioa_size, &apdu_data_size);
    pclose(fnew);

    printf("port =%s,surpress_time=%s excute_timeout=%s command_type=%s t0=%s,t1=%s,t2=%s,t3=%s,k=%s,w=%s,asdu1=%s,tout=%s, common_asdu_size = %d, cot_size = %d, ioa_size = %d, apdu_data_size = %d   \n", port1, surpress_time, excute_timeout, command_type, t0, t1, t2, t3, k1, w, asdu1, tout, casdu_size, cot_size, ioa_size, apdu_data_size);
    PORT = atoi(port1);

#if SINGLE_CMD_TEST
    SELECT_TIMEOUT = atoi(excute_timeout);
#endif

    /* Enable/Disable iec104 Communication Debugging */
    Lib60870_enableDebugOutput(false);

    // setSHMIdList();
    /* Getting total iec104 tags present */
    int totalTags = getTotal104Tags();

    if (totalTags <= 0)
    {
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
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'SELECT map.mapid, CASE WHEN mod_iec.mapid IS NULL THEN map.object_address ELSE mod_iec.object_address END, map.bit_masking, map.slave_type, map.address_type, map.points, map.common_asdu, map.group_id, map.periodic_level, map.event_log, map.percentage FROM map LEFT OUTER JOIN modbus_iec104_map as mod_iec ON mod_iec.mapid = map.mapid GROUP BY map.mapid HAVING MIN(mod_iec.object_address) OR MIN(map.object_address) ORDER BY map.address_type DESC,map.slave_type;\';", "r");

    /* WIthout AI/DI only modbus mappings .*/
    // fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'SELECT map.mapid, mod_iec.object_address, map.bit_masking, map.slave_type, map.address_type, map.points, map.group_id, map.periodic_level, map.event_log, map.percentage FROM map INNER JOIN modbus_iec104_map as mod_iec ON mod_iec.mapid = map.mapid GROUP BY mod_iec.mapid HAVING MIN(mod_iec.object_address) ORDER BY map.address_type DESC,map.slave_type;\';", "r");
    while (fgets(res, sizeof(res), fsql) != NULL)
    {
        uint16_t t1 = -1;
        printf("\n res = %s", res);
        sscanf(res, "%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%f", &mapid, &mappingDetails[i].object_address, &mappingDetails[i].bit_masking, &mappingDetails[i].asdu, &mappingDetails[i].address_type, &mappingDetails[i].points, &t1, &mappingDetails[i].group, &mappingDetails[i].periodic_interval, &temp, &f1);

        /* Using temporary variable for setting values */
        mappingDetails[i].mapid = mapid;
        mappingDetails[i].event_log = temp == 1 ? true : false;
        mappingDetails[i].common_asdu = t1;
        mappingDetails[i].percentage_of_Change = f1;

        printf("i=%d, mapid = %d, object_address = %d, bit_masking = %d, slave_type = %d, address_type = %d, points = %d, common asdu = %d, group_id = %d, periodic_level = %d, event_log = %d, percentage = %f", i, mappingDetails[i].mapid, mappingDetails[i].object_address, mappingDetails[i].bit_masking, mappingDetails[i].asdu, mappingDetails[i].address_type, mappingDetails[i].points, mappingDetails[i].common_asdu, mappingDetails[i].group, mappingDetails[i].periodic_interval, mappingDetails[i].event_log, mappingDetails[i].percentage_of_Change);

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

#if SINGLE_CMD_TEST
    /* Setting IEC104 Commands mapping*/
    setCommandMappingDetails();
#endif

    //-test
    // test();
    // return 0;
    //-test ends

    /* Initializing oldata array with new value */
    spontaneousData(0, oldValArr, true, mappingDetails);

    /* Add Ctrl-C handler */
    signal(SIGINT, sigint_handler);

    /* create a new slave/server instance with default connection parameters and
     * default message queue size */
    slave = CS104_Slave_create(100, 100);

    CS104_Slave_setLocalAddress(slave, "0.0.0.0");

    CS104_Slave_setLocalPort(slave, PORT);

    /* Getting application layer parameters to set number of octets of ASDU frame*/

    appLayerParameters = CS104_Slave_getAppLayerParameters(slave);
    appLayerParameters->sizeOfCA = casdu_size;
    appLayerParameters->sizeOfCOT = cot_size;
    appLayerParameters->sizeOfIOA = ioa_size;

    printf("asdu length %d , ioa size : %d\n", appLayerParameters->maxSizeOfASDU, appLayerParameters->sizeOfIOA);
    /* get the connection parameters - we need them to create correct ASDUs */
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
                                                                      // printf("ret=%d\n", ret);
                                                                      // sleep(1);
    }

    CS104_Slave_stop(slave);

exit_program:

    CS104_Slave_destroy(slave);
}