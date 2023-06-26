#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include "modbusIEC104Common.h"

#define MQTT_ADDRESS "139.144.12.125"
#define MQTT_PORT 1884
#define MQTT_USERNAME "green1"
#define MQTT_PASSWORD "rtu@digi@green1"
#define TOPIC "Test"
#define QOS 1

char mqttData[2000], mqttCmd[5000];

#define SQL_RESULT_SIZE 100

void setMQTTData(char arr[][SQL_RESULT_SIZE], int totalModbusStrings);
// void setMQTTData(char arr[][SQL_RESULT_SIZE], int totalModbusStrings, char *mqttData);
void setModbusArr(char arr[][SQL_RESULT_SIZE], int totalModbusStrings);
int getModbusStrCount();

int main()
{

    int totalModbusStrings = getModbusStrCount();
    char modbusStrArr[totalModbusStrings][100];

    FILE *fsql;
    int modbusStrCtr = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.sadd,m_str.points,m_str.data_format FROM modbus_str as m_str\'", "r");

    while (fgets(modbusStrArr[modbusStrCtr], sizeof(modbusStrArr[modbusStrCtr]), fsql) != NULL)
    {

        // printf("\n %d : %s", modbusStrCtr, arr[modbusStrCtr]);

        modbusStrCtr++;
    }
    pclose(fsql);

    int tt = 0;
    while (1)
    {

        time_t T = time(NULL);
        struct tm tm = *localtime(&T);

        printf("\n ========= %02d/%02d/%04d %02d:%02d:%02d =============\n", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900, tm.tm_hour, tm.tm_min, tm.tm_sec);

        setMQTTData(modbusStrArr, totalModbusStrings);

        printf("\n MQTT DATA : %s\n", mqttData);

        // sprintf(mqttCmd, "mosquitto_pub -h %s -p %d -u %s -P %s -t %s -m 'HELLO%d' ", MQTT_ADDRESS, MQTT_PORT, MQTT_USERNAME, MQTT_PASSWORD, TOPIC, ++tt); //test
        sprintf(mqttCmd, "mosquitto_pub -h %s -p %d -u %s -P %s -t %s -m '%s' ", MQTT_ADDRESS, MQTT_PORT, MQTT_USERNAME, MQTT_PASSWORD, TOPIC, mqttData);

        // printf("\n MQTT Cmd : %s", mqttCmd);
        system(mqttCmd);

        sleep(3);
        memset(mqttData, '\0', sizeof(mqttData));
        memset(mqttCmd, '\0', sizeof(mqttCmd));
    }

    return 0;
}

void setMQTTData(char arr[][100], int totalModbusStrings)
// void setMQTTData(char arr[][SQL_RESULT_SIZE], int totalModbusStrings, char *mqttData)
{
    // char mqttData[2000];
    memset(mqttData, '\0', sizeof(mqttData));
    int rowid, modbusStartAddress, modbusPoints, dtype, shmid, key = 0;
    void *ptr;

    for (int i = 0; i < totalModbusStrings; i++)
    {

        sscanf(arr[i], "%d|%d|%d|%d", &rowid, &modbusStartAddress, &modbusPoints, &dtype);
        // printf("\nReading modbus data for %d : %s", i, arr[i]);
        // continue;
        key = MODBUS_SHMEM_START_ADDR + rowid;

        switch (dtype)
        {
        case TYPE_BINARY: // Binary

            shmid = shmget(key, sizeof(uint_fast8_t) * modbusPoints, 0666 | IPC_EXCL);
            ptr = shmat(shmid, NULL, 0);

            for (size_t j = 0; j < modbusPoints; j++, modbusStartAddress++)
            {
                // printf(" i = %d", i);
                sprintf(mqttData + strlen(mqttData), "%d,", *((uint_fast8_t *)ptr + j));

                // printf("%d:%d", addr, *((uint_fast8_t *)ptr + j));
            }

            shmdt((void *)ptr);
            // return (unsigned char *)shmat(shmid, NULL, 0);
            break;
        case TYPE_SIGN_INT16: // Signed Int16

            shmid = shmget(key, 4 * modbusPoints, 0666 | IPC_EXCL);
            ptr = shmat(shmid, NULL, 0);

            for (size_t j = 0; j < modbusPoints; j++, modbusStartAddress++)
            {
                // printf(" i = %d", i);
                sprintf(mqttData + strlen(mqttData), "%d,", *((short int *)ptr + j));

                // printf("%d:%d", addr, *((uint_fast8_t *)ptr + j));
            }

            shmdt((void *)ptr);
            // return (unsigned char *)shmat(shmid, NULL, 0);
            break;
        case TYPE_UNSIGN_INT16: // Unsigned Int16

            shmid = shmget(key, 4 * modbusPoints, 0666 | IPC_EXCL);
            ptr = shmat(shmid, NULL, 0);

            for (size_t j = 0; j < modbusPoints; j++, modbusStartAddress++)
            {
                // printf(" i = %d", i);
                sprintf(mqttData + strlen(mqttData), "%d,", *((unsigned short int *)ptr + j));

                // printf("%d:%d", addr, *((uint_fast8_t *)ptr + j));
            }

            shmdt((void *)ptr);
            // return (unsigned char *)shmat(shmid, NULL, 0);
            break;
        case TYPE_SIGN_INT32: // Signed Int32

            shmid = shmget(key, 4 * modbusPoints, 0666 | IPC_EXCL);
            ptr = shmat(shmid, NULL, 0);

            for (size_t j = 0; j < modbusPoints; j++, modbusStartAddress++)
            {
                // printf(" i = %d", i);
                sprintf(mqttData + strlen(mqttData), "%d,", *((int *)ptr + j));

                // printf("%d:%d", addr, *((uint_fast8_t *)ptr + j));
            }

            shmdt((void *)ptr);
            // return (unsigned char *)shmat(shmid, NULL, 0);
            break;

        case TYPE_UNSIGN_INT32: // Unsigned Int32

            shmid = shmget(key, 4 * modbusPoints, 0666 | IPC_EXCL);
            ptr = shmat(shmid, NULL, 0);

            for (size_t j = 0; j < modbusPoints; j++, modbusStartAddress++)
            {
                // printf(" i = %d", i);
                sprintf(mqttData + strlen(mqttData), "%d,", *((unsigned int *)ptr + j));

                // printf("%d:%d", addr, *((uint_fast8_t *)ptr + j));
            }

            shmdt((void *)ptr);
            // return (unsigned char *)shmat(shmid, NULL, 0);
            break;
        case TYPE_FLOAT: // Float

            shmid = shmget(key, 4 * modbusPoints, 0666 | IPC_EXCL);
            ptr = shmat(shmid, NULL, 0);

            for (size_t j = 0; j < modbusPoints; j++, modbusStartAddress++)
            {
                // printf(" i = %d", i);
                sprintf(mqttData + strlen(mqttData), "%f,", *((float *)ptr + j));

                // printf("%d:%d", addr, *((uint_fast8_t *)ptr + j));
            }

            shmdt((void *)ptr);
            // return (unsigned char *)shmat(shmid, NULL, 0);
            break;
        case TYPE_FLOAT_INVERSE: // Float Inverse

            shmid = shmget(key, 4 * modbusPoints, 0666 | IPC_EXCL);
            ptr = shmat(shmid, NULL, 0);

            for (size_t j = 0; j < modbusPoints; j++, modbusStartAddress++)
            {
                // printf(" i = %d", i);
                // printf("\n %d modbus address %d ,value  = %f", j, modbusStartAddress, *((float *)ptr + j));
                sprintf(mqttData + strlen(mqttData), "%f,", *((float *)ptr + j));

                // printf("%d:%d", addr, *((uint_fast8_t *)ptr + j));
            }

            shmdt((void *)ptr);

            // return (unsigned char *)shmat(shmid, NULL, 0);
            break;
        default:

            shmid = shmget(key, 4 * modbusPoints, 0666 | IPC_EXCL);
            ptr = shmat(shmid, NULL, 0);

            for (size_t j = 0; j < modbusPoints; j++, modbusStartAddress++)
            {

                sprintf(mqttData + strlen(mqttData), "%d,", *((int *)ptr + j));

                // printf("%d:%d", addr, *((uint_fast8_t *)ptr + j));
            }

            shmdt((void *)ptr);
            // return (unsigned char *)shmat(shmid, NULL, 0);
            break;
        }

        rowid = -1;
        modbusStartAddress = -1;
        modbusPoints = -1;
        dtype = -1;
        shmid = -1;
        key = -1;
    }
    mqttData[strlen(mqttData) - 1] = '\0';

    // printf("\n mqtt data : %s", mqttData);
}

void setModbusArr(char arr[][SQL_RESULT_SIZE], int totalModbusStrings)
{
    FILE *fsql;
    int modbusStrCtr = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.sadd,m_str.points,m_str.data_format FROM modbus_str as m_str\'", "r");

    while (fgets(arr[modbusStrCtr], sizeof(arr[modbusStrCtr]), fsql) != NULL)
    {

        // printf("\n %d : %s", modbusStrCtr, arr[modbusStrCtr]);

        modbusStrCtr++;
    }
    pclose(fsql);
}

int getModbusStrCount()
{
    FILE *fsql;
    int count = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from modbus_str \';", "r");

    fscanf(fsql, "%d", &count);
    pclose(fsql);
    return count;
}