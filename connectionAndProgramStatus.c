/**
 * @file connectionAndProgramStatus.c
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2022-11-09
 *
 * @copyright Copyright (c) 2022
 * Compile this program with user defined header 'modbusIEC104Common.c' . Command : 'arm-linux-gnueabihf-gcc connectionAndProgramStatus.c modbusIEC104Common.c -o connectionAndProgramStatus'
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "modbusIEC104Common.h"

void printConnectionStateFromSharedMem(int key);

void main()
{
    int rowid = 0;
    FILE *fp;
    char res[10] = {0};
    setIPLIST();

    fp = popen("sqlite3 /www/pages/iec104/db/iec104 \"SELECT m_str.rowid FROM modbus_str as m_str ORDER BY m_str.rowid; \";", "r");

    while (fgets(res, sizeof(res), fp) != NULL)
    {
        sscanf(res, "%d", &rowid);
        printf("\n%d=", rowid);
        printConnectionStateFromSharedMem(MODBUS_STATUS_START_ADDR + rowid);

        rowid = 0;
    }
    pclose(fp);
    // printf("\n IP1 : %s, IP2 : %s, IP3 : %s, IP4 : %s", IP_LIST[0], IP_LIST[1], IP_LIST[2], IP_LIST[3]);

    /* Printing all iec104 client ip connection status */
    printf("\nClient1=%s=", IP_LIST[0]);
    printConnectionStateFromSharedMem(IEC104_CLIENT1_SHEM_ADDR);
    printf("\nClient2=%s=", IP_LIST[1]);
    printConnectionStateFromSharedMem(IEC104_CLIENT2_SHEM_ADDR);
    printf("\nClient3=%s=", IP_LIST[2]);
    printConnectionStateFromSharedMem(IEC104_CLIENT3_SHEM_ADDR);
    printf("\nClient4=%s=", IP_LIST[3]);
    printConnectionStateFromSharedMem(IEC104_CLIENT4_SHEM_ADDR);

    memset(res, '\0', sizeof(res));

    /* modbus tcp program status */
    fp = popen("pidof modbus_tcp_thread", "r");
    printf("\nModbus_TCP=");
    if (fgets(res, sizeof(res), fp) != NULL)
    {
        printf("1");
    }
    else
    {
        printf("0");
    }
    pclose(fp);

    memset(res, '\0', sizeof(res));

    /* modbus serial 1 program status */
    fp = popen("pidof modbus_serial1", "r");
    printf("\nModbus_Serial1=");
    if (fgets(res, sizeof(res), fp) != NULL)
    {
        printf("1");
    }
    else
    {
        printf("0");
    }
    pclose(fp);

    memset(res, '\0', sizeof(res));
    /* modbus serial 2 program status */
    fp = popen("pidof modbus_serial2", "r");
    printf("\nModbus_Serial2=");
    if (fgets(res, sizeof(res), fp) != NULL)
    {
        printf("1");
    }
    else
    {
        printf("0");
    }
    pclose(fp);

    memset(res, '\0', sizeof(res));
    /* modbus serial 3 program status */
    fp = popen("pidof modbus_serial3", "r");
    printf("\nModbus_Serial3=");
    if (fgets(res, sizeof(res), fp) != NULL)
    {
        printf("1");
    }
    else
    {
        printf("0");
    }
    pclose(fp);

    memset(res, '\0', sizeof(res));
    /* modbus serial 4 program status */
    fp = popen("pidof modbus_serial4", "r");
    printf("\nModbus_Serial4=");
    if (fgets(res, sizeof(res), fp) != NULL)
    {
        printf("1");
    }
    else
    {
        printf("0");
    }
    pclose(fp);

    memset(res, '\0', sizeof(res));

    /* iec104 program status */
    fp = popen("pidof multi_server_shm", "r");
    printf("\nIEC104_Slave=");
    if (fgets(res, sizeof(res), fp) != NULL)
    {
        printf("1");
    }
    else
    {
        printf("0");
    }

    pclose(fp);

    memset(res, '\0', sizeof(res));
    /* iec104 program status */
    fp = popen("pidof digital_shm", "r");
    printf("\nDigital_Input=");
    if (fgets(res, sizeof(res), fp) != NULL)
    {
        printf("1");
    }
    else
    {
        printf("0");
    }
    pclose(fp);

    printf("\n");
    return;
}

void printConnectionStateFromSharedMem(int key)
{
    int shmid;
    unsigned char *ptr;
    int state;

    shmid = shmget(key, sizeof(unsigned char), 0666 | IPC_EXCL);
    ptr = shmat(shmid, NULL, 0);

    if (ptr == (unsigned char *)-1)
    {
        perror("\nNo ptr found.");
        printf("SHM Id : %d\n", shmid);
        return;
    }

    printf("%d", *ptr);

    shmdt((void *)ptr);
}
