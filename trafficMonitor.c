/**
 * @file trafficMonitor.c
 * @author digireach (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2022-11-09
 *
 * @copyright Copyright (c) 2022
 * Compile this program with user defined header 'modbusIEC104Common.c' . Command : 'arm-linux-gnueabihf-gcc trafficMonitor.c modbusIEC104Common.c -o trafficMonitor'
 * To remove shared memory using cli created use command 'ipcrm -M <keyInDecimal>'
 *
 */
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "modbusIEC104Common.h"

// #define MODBUS_SHMEM_START_ADDR 70000 /* Modbus start address */
// #define NT_SHMEM_START_ADDR 80000     /* NT flag start address */

// enum modbusDataTypeIndex
// {
//     TYPE_BINARY = 1,
//     TYPE_SIGN_INT16,
//     TYPE_UNSIGN_INT16,
//     TYPE_SIGN_INT32,
//     TYPE_UNSIGN_INT32,
//     TYPE_FLOAT,
//     TYPE_FLOAT_INVERSE
// };
// union modbus_dataType_union
// {
//     unsigned char c[4];
//     signed short int short_data_signed;
//     unsigned short int short_data_unsigned;
//     signed int big_data_signed;
//     unsigned int big_data_unsigned;
//     float f;
//     unsigned char bit : 1;
// };

void usage();
void printRowIdData(int rowid);
void printDigitalData(char *deviceName, char const *secondDI);
void printAnalogData(char *deviceName);
int getModbusStrCount();
int getIEC104StrCount(int rowid);
int printUnstructuredData(int mapid, int asdu);
int printShareMemDataSequence(int key, int len, int dtype, int addr, int isModbus);
int printSharedMemSingleData(int key, int len, int dtype, int addr);
int printObjectAddressValue(int objectAddress);
int readNTFlag(int map);

void main(int argc, char const *argv[])
{
    int rowid, objectAddress = -1;
    char aidiName[20] = {0};

    // printf("Program name: %s, argument count : %d , %d %d %d\n", argv[0], argc, strlen(argv[1]), strcmp(argv[1], "-d") == 0, !(argc == 3 || argc == 4));
    // (strcmp(argv[1], "-d") == 0 && !(argc == 3 || argc == 4))

    /* 3 arguments are required where 1 is the program name followed by selected cli option and its value.
    In case of digital (-d) it may allow 3 as well as 4 argument if it has  iec104 double point mapping of 2 digital inputs.  */

    if (argc != 1 && strcmp(argv[1], "-d") == 0 && (argc == 3 || argc == 4))
    {
    }
    else if (argc != 3 || strlen(argv[1]) != 2)
    {
        usage();
        return;
    }

    if ((argv[1][0] == '-'))
    // while ((argc > 1) && (argv[1][0] == '-'))
    {
        switch (argv[1][1])
        {
            /* Rowid selection */
        case 'r':
            // printf("%s\n", argv[2]);

            if (!isdigit(*argv[2]))
            {
                printf("\n%s is not a number.\n", argv[2]);
                usage();
                return;
            }
            sscanf(argv[2], "%d", &rowid);
            // printf("\n%d=\n", rowid);
            printRowIdData(rowid);
            break;

            /*Digital Input selection */
        case 'd':
            strcpy(aidiName, argv[2]);
            if (argc == 4)
            {
                printDigitalData(aidiName, argv[3]);
                break;
            }
            printDigitalData(aidiName, NULL);
            // printf("%s=\n", aidiName);

            break;

        case 'a':
            /*Analog Input selection */
            strcpy(aidiName, argv[2]);
            printAnalogData(aidiName);
            // printf("%s=\n", aidiName);
            break;

        case 'o':
            /*Object Address */
            objectAddress = atoi(argv[2]);
            // printf("Object Address = %d\n", objectAddress);
            // strcpy(aidiName, );
            printObjectAddressValue(objectAddress);
            break;

        default:
            printf("Wrong Argument: %s\n", argv[1]);
            usage();
            return;
        }

        // ++argv;
        // --argc;
    }
    printf("\n");
    return;
}

/**
 * @brief Printing command line options supported by current program to the user
 *
 */
void usage()
{
    printf("Usage:\n");
    printf(" -r [Rowid] , rowid is unique id present across each modbus string(See Protocol Configuration by visiting http://[ip]/iec104/profile.php). Example -r 1 \n");
    printf(" -d [Digital-Input Name] [optional Digital Input 2 name], digital input exact name same as defined in UI. Example -d DI-1 or -d DI-1 DI-2\n");
    printf(" -a [Analog-Input Name] , analog input exact name same as defined in UI. Example -a AI-1 \n");
    printf(" -o [Object Address] , information object address as defined in UI. Example -o 5001 \n");
    exit(8);
}

void printRowIdData(int rowid)
{

    int i = 0, mapStrCtr = 0, totalModbusStrCount = 0, totalIEC104StrCount = 0;
    FILE *fp, *fmap;
    int sid = 0, modbusStartAddress = 0, ftype = 0, str1 = 0, str2 = 0, modbusPoints = 0, iec104Points = 0, dtype = 0, asdu = 0, frm = 0, map = 0, objAdd = 0, addressType = 0, modStrCount = 0, modbusRowIdStatus = 0;
    float slope = 0, b_yintercept = 0;

    char modbusStr[20] = {0}, modbusStrSqlCommand[300] = {0}, mapSqlCommand[300] = {0}, mapSQLResult[100] = {0};

    totalIEC104StrCount = getIEC104StrCount(rowid);
    // totalModbusStrCount = getModbusStrCount();

    sprintf(modbusStrSqlCommand, "sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.sadd-1,m_str.points,m_str.data_format FROM modbus_str as m_str WHERE m_str.rowid = '%d' \';", rowid);

    // printf("\nmodbusStrSqlCommand : %s ", modbusStrSqlCommand);

    fp = popen(modbusStrSqlCommand, "r");

    if (fgets(modbusStr, sizeof(modbusStr), fp) != NULL)
    {
        // printf("\n\nStr %d : %s", i, modbusStr);
        sscanf(modbusStr, "%d|%d|%d|%d", &rowid, &modbusStartAddress, &modbusPoints, &dtype);

        printf("Modbus=");
        /* Get Modbus data status flag */
        // printShareMemData(MODBUS_STATUS_START_ADDR + rowid, 1, TYPE_BINARY);

        // printf("=");

        /* Modbus Data Print */
        printShareMemDataSequence(MODBUS_SHMEM_START_ADDR + rowid, modbusPoints, dtype, modbusStartAddress + 1, 1);

        if (totalIEC104StrCount != 0)
        {

            /* IEC104 Data Print */
            printf("\nIEC104=");

            sprintf(mapSqlCommand, "sqlite3 /www/pages/iec104/db/iec104 \'SELECT map.mapid,mod_iec.object_address,map.slave_type,map.address_type,map.points FROM map INNER JOIN modbus_iec104_map as mod_iec ON mod_iec.mapid = map.mapid WHERE map.device = '%d' GROUP BY map.mapid HAVING mod_iec.modbus_addr=0 OR MIN(mod_iec.modbus_addr) ORDER BY map.address_type DESC,map.slave_type\';", rowid);

            // printf("\nmapSqlCommand : %s", mapSqlCommand);

            fmap = popen(mapSqlCommand, "r");
            i = 0;
            /* Iterating through each mapping string */
            while (fgets(mapSQLResult, sizeof(mapSQLResult), fmap) != NULL)
            {
                // printf("\n res = %s", mapSQLResult);

                sscanf(mapSQLResult, "%d|%d|%d|%d|%d", &map, &objAdd, &asdu, &addressType, &iec104Points);

                if (map != 0)
                {
                    // printf("\n  i : %d", i);

                    /* For Address type structured, since all data are in sequence */
                    if (addressType == 1)
                    {

                        if (asdu >= 1 && asdu <= 3) // SINGLE POINT
                        {
                            printShareMemDataSequence(objAdd, iec104Points, TYPE_BINARY, objAdd, 0);
                        }
                        else if (asdu >= 4 && asdu <= 6) // DOUBLE POINT
                        {
                            printShareMemDataSequence(objAdd, iec104Points, TYPE_BINARY, objAdd, 0);
                        }
                        else if (asdu >= 7 && asdu <= 9) // MEASURED SCALED
                        {
                            printShareMemDataSequence(objAdd, iec104Points, TYPE_SIGN_INT16, objAdd, 0);
                        }
                        else if (asdu >= 10 && asdu <= 12) /// FLOAT
                        {
                            printShareMemDataSequence(objAdd, iec104Points, TYPE_FLOAT, objAdd, 0);
                        }
                        else if (asdu >= 13 && asdu <= 15) // MEASURED NORMALIZED POINT
                        {
                            printShareMemDataSequence(objAdd, iec104Points, TYPE_FLOAT, objAdd, 0);
                        }
                    }
                    else
                    {
                        /* For Address type Unstructured */
                        printUnstructuredData(map, asdu);
                    }
                    // if (i != 0)
                    // {
                    //     printf(",");
                    // }
                    i++;
                }
                // printf("=\n");

                // memset(mapSQLResult, '\0', sizeof(mapSQLResult));

                // i++;

                map = 0;
                addressType = 0;
                objAdd = 0;
                iec104Points = 0;
                asdu = 0;
            }
        }
    }
    else
    {
        printf("Error! Rowid %d not found!", rowid);
    }
    pclose(fp);
}

void printDigitalData(char *firstDIName, char const *secondDIName)
{
    char command[500] = {0}, res[50] = {0};
    int di1RowId, di2RowId, mapid, asdu, di1GPIO, di2GPIO, objectAddress;
    FILE *fp;

    // printf("\n %s %s", firstDIName, secondDIName);

    if (secondDIName != NULL)
    {
        sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \'SELECT card1.rowid,card1.gpio_no,card2.rowid,card2.gpio_no,map.mapid,map.object_address,map.slave_type FROM card as card1 INNER JOIN card as card2 ON card2.map = card1.map INNER JOIN map ON card1.map = map.mapid WHERE card1.map != 0 AND card1.rowid >= 3 AND card1.channel LIKE \"%s\" AND card2.channel LIKE \"%s\";\';", firstDIName, secondDIName);

        // printf("\n di command : %s ", command);
        fp = popen(command, "r");
        if (fgets(res, sizeof(res), fp) != NULL)
        {
            sscanf(res, "%d|%d|%d|%d|%d|%d|%d", &di1RowId, &di1GPIO, &di2RowId, &di2GPIO, &mapid, &objectAddress, &asdu);

            /* Printing DI values */
            printf("%s=", firstDIName);
            printSharedMemSingleData(DIGITAL_STATUS_SHEM_START_ADDR + di1RowId, 1, TYPE_BINARY, -1);
            printf(",%s=", secondDIName);
            printSharedMemSingleData(DIGITAL_STATUS_SHEM_START_ADDR + di2RowId, 1, TYPE_BINARY, -1);

            /* Print IEC104 Value*/
            printf("\nIEC104=");
            printSharedMemSingleData(objectAddress, 1, TYPE_BINARY, objectAddress);
        }
        else
        {
            printf("\n Digital Input with names %s OR %s not found !", firstDIName, secondDIName);
        }
    }
    else
    {
        sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \'SELECT card.rowid,card.gpio_no,map.mapid,map.object_address,map.slave_type FROM card INNER JOIN map ON card.map = map.mapid WHERE card.map != 0 AND card.rowid >= 3 AND card.channel LIKE \"%s\" ORDER BY map;\';", firstDIName);

        fp = popen(command, "r");

        if (fgets(res, sizeof(res), fp) != NULL)
        {
            // printf("\n single di res = %s", res);

            sscanf(res, "%d|%d|%d|%d|%d|%d", &di1RowId, &di1GPIO, &mapid, &objectAddress, &asdu);

            /* Printing DI values */
            printf("%s=", firstDIName);
            printSharedMemSingleData(DIGITAL_STATUS_SHEM_START_ADDR + di1RowId, 1, TYPE_BINARY, -1);

            /* Print IEC104 Value*/
            printf("\nIEC104=");
            printSharedMemSingleData(objectAddress, 1, TYPE_BINARY, objectAddress);
        }
        else
        {
            printf("\n Digital Input with names %s not found !", firstDIName);
        }
    }
}

void printAnalogData(char *deviceName)
{
    char command[300] = {0}, res[50] = {0};
    int rowId, mapid, asdu, gpioNo, objectAddress;
    FILE *fp;

    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \'SELECT card.channel,card.gpio_no,map.mapid,map.object_address,map.slave_type FROM card INNER JOIN map ON card.map = map.mapid WHERE card.map != 0 AND card.rowid < 3 AND card.channel LIKE \"%s\" ORDER BY map;\';", deviceName);

    fp = popen(command, "r");
    if (fgets(res, sizeof(res), fp) != NULL)
    {
        sscanf(res, "%d|%d|%d|%d|%d", &rowId, &gpioNo, &mapid, &objectAddress, &asdu);

        /* Printing AI values from shared*/
        printf("%s=", deviceName);
        printSharedMemSingleData(ANALOG_STATUS_SHEM_START_ADDR + rowId, 1, asdu, -1);

        /* Print IEC104 Value*/
        printf("\nIEC104=");
        printSharedMemSingleData(objectAddress, 1, asdu, objectAddress);
    }
}

int printUnstructuredData(int mapid, int asdu)
{
    FILE *fsql;
    int object_Address = 0;
    char command[300] = {0}, res[20] = {0};

    // printf("\n In printUnstructuredData , mapid : %d, asdu : %d", mapid, asdu);

    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \'SELECT object_address FROM modbus_iec104_map as mod_iec WHERE mod_iec.mapid = '%d' GROUP BY object_address ORDER BY object_address;\';", mapid);

    // printf("\n In unstructured sql : %s", command);
    fsql = popen(command, "r");
    while (fgets(res, sizeof(res), fsql) != NULL)
    {

        sscanf(res, "%d", &object_Address);

        /* Printing addr:data from shared memory for each object address one by one*/
        if (asdu >= 1 && asdu <= 3) // SINGLE POINT
        {
            printSharedMemSingleData(object_Address, 1, TYPE_BINARY, object_Address);
        }
        else if (asdu >= 4 && asdu <= 6) // DOUBLE POINT
        {
            printSharedMemSingleData(object_Address, 1, TYPE_BINARY, object_Address);
        }
        else if (asdu >= 7 && asdu <= 9) // MEASURED SCALED
        {
            printSharedMemSingleData(object_Address, 1, TYPE_SIGN_INT16, object_Address);
        }
        else if (asdu >= 10 && asdu <= 12) /// FLOAT
        {
            printSharedMemSingleData(object_Address, 1, TYPE_FLOAT, object_Address);
        }
        else if (asdu >= 13 && asdu <= 15) // MEASURED NORMALIZED POINT
        {
            printSharedMemSingleData(object_Address, 1, TYPE_FLOAT, object_Address);
        }
        printf(",");
        object_Address = 0;
    }

    pclose(fsql);
}

/**
 * @brief print all data of shared memory in [addr]:[value] sequence
 *
 * @param key shared memory key value
 * @param len no. of points defined in shared memory block
 * @param dtype data format to cast the data from shared memory bytes
 * @param addr address to be printed with value
 * @param isModbus if the data is to be printed of modbus address then 1 else 0
 * @return int
 */
int printShareMemDataSequence(int key, int len, int dtype, int addr, int isModbus)
{
    // printf("INside printShareMemData\n");
    void *ptr;
    int i = 0, shmid;

    switch (dtype)
    {
    case TYPE_BINARY: // Binary
        // printf("\nTYPE_BINARY");
        shmid = shmget(key, sizeof(uint_fast8_t) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);

        for (i = 0; i < len; i++, addr++)
        {
            // printf(" i = %d", i);
            if (i == 0)
            {
                printf("%d:%d", addr, *((uint_fast8_t *)ptr + i));
            }
            else
            {
                printf(",%d:%d", addr, *((uint_fast8_t *)ptr + i));
                /* code */
            }
        }
        shmdt((void *)ptr);
        // return (unsigned char *)shmat(shmid, NULL, 0);
        break;
    case TYPE_SIGN_INT16: // Signed Int16
        // printf("\nTYPE_SIGN_INT16");
        // *((short int *)ptr + position) = val->short_data_signed;
        shmid = shmget(key, sizeof(signed short int) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);
        for (i = 0; i < len; i++, addr++)
        {
            if (i == 0)
            {
                printf("%d:%d", addr, *((short int *)ptr + i));
            }
            else
            {
                printf(",%d:%d", addr, *((short int *)ptr + i));
                /* code */
            }
        }
        shmdt((void *)ptr);

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_UNSIGN_INT16: // Unsigned Int16
        // printf("\nTYPE_UNSIGN_INT16");
        // *((unsigned short int *)ptr + position) = val->short_data_unsigned;
        shmid = shmget(key, sizeof(unsigned short int) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);
        for (i = 0; i < len; i++, addr++)
        {
            if (i == 0)
            {
                printf("%d:%d", addr, *((unsigned short int *)ptr + i));
            }
            else
            {
                printf(",%d:%d", addr, *((unsigned short int *)ptr + i));
                /* code */
            }
        }
        shmdt((void *)ptr);

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_SIGN_INT32: // Signed Int32
        // printf("\nTYPE_SIGN_INT32");
        // *((int *)ptr + position) = val->big_data_signed;
        shmid = shmget(key, sizeof(signed int) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);
        for (i = 0; i < len; i++, addr++)
        {

            if (i == 0)
            {
                printf("%d:%d", addr, *((int *)ptr + i));
            }
            else
            {
                printf(",%d:%d", addr, *((int *)ptr + i));
            }
            /* .If address is of modbus address.Modbus address data for 32 bit type is shown at lower address. For e.g. for 32 bit data of address 101 & 102 data is shown at 101*/
            if (isModbus == 1)
            {
                addr++;
            }
        }
        // return shmat(shmid, NULL, 0);
        shmdt((void *)ptr);

        break;
    case TYPE_UNSIGN_INT32: // Unsigned Int32
        // printf("\nTYPE_UNSIGN_INT32");
        // *((unsigned int *)ptr + position) = val->big_data_unsigned;
        shmid = shmget(key, sizeof(unsigned int) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);
        for (i = 0; i < len; i++, addr++)
        {
            if (i == 0)
            {
                printf("%d:%d", addr, *((unsigned int *)ptr + i));
            }
            else
            {
                printf(",%d:%d", addr, *((unsigned int *)ptr + i));
                /* code */
            }
            /* Modbus address data for 32 bit type is shown at lower address. For e.g. for 32 bit data of address 101 & 102 data is shown at 101*/
            if (isModbus == 1)
            {
                addr++;
            }
        }
        shmdt((void *)ptr);

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_FLOAT: // Float
        // printf("\nTYPE_FLOAT");
        // *((float *)ptr + position) = val->f;
        shmid = shmget(key, sizeof(float) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);
        for (i = 0; i < len; i++, addr++)
        {
            if (i == 0)
            {
                printf("%d:%f", addr, *((float *)ptr + i));
            }
            else
            {
                printf(",%d:%f", addr, *((float *)ptr + i));
                /* code */
            }
            /* Modbus address data for 32 bit type is shown at lower address. For e.g. for 32 bit data of address 101 & 102 data is shown at 101*/
            if (isModbus == 1)
            {
                addr++;
            }
        }
        shmdt((void *)ptr);

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_FLOAT_INVERSE: // Float Inverse
        // printf("\nTYPE_FLOAT_INVERSE");
        // *((float *)ptr + position) = val->f;
        shmid = shmget(key, sizeof(float) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);
        for (i = 0; i < len; i++, addr++)
        {
            if (i == 0)
            {
                printf("%d:%f", addr, *((float *)ptr + i));
            }
            else
            {
                printf(",%d:%f", addr, *((float *)ptr + i));
                /* code */
            }
            /* Modbus address data for 32 bit type is shown at lower address. For e.g. for 32 bit data of address 101 & 102 data is shown at 101*/
            if (isModbus == 1)
            {
                addr++;
            }
        }
        shmdt((void *)ptr);

        // return shmat(shmid, NULL, 0);
        break;
    default:
        shmid = shmget(key, sizeof(signed short int) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);
        for (i = 0; i < len; i++, addr++)
        {
            if (i == 0)
            {
                printf("%d:%d", addr, *((int *)ptr + i));
            }
            else
            {
                printf(",%d:%d", addr, *((int *)ptr + i));
                /* code */
            }
        }
        shmdt((void *)ptr);

        // return (int *)shmat(shmid, NULL, 0);
        break;
    }

    printf(",");
}

/**
 * @brief printing only single data from shared memory (e.g. 3012:23). If 'addr' is NULL then prints only * value.
 *
 * @param key shared memory key
 * @param len no. of points defined in shared memory
 * @param dtype data format to cast the data from shared memory bytes
 * @param addr address to be printed along with data
 * @return int
 */
int printSharedMemSingleData(int key, int len, int dtype, int addr)
{
    // printf("INside printShareMemData\n");
    void *ptr;
    int i = 0, shmid;

    switch (dtype)
    {
    case TYPE_BINARY: // Binary
        // printf("\nTYPE_BINARY");
        shmid = shmget(key, sizeof(uint_fast8_t) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);

        if (addr != -1)
        {

            printf("%d:%d", addr, *((uint_fast8_t *)ptr + i));
        }
        else
        {
            printf("%d", *((uint_fast8_t *)ptr + i));
        }

        shmdt((void *)ptr);
        // return (unsigned char *)shmat(shmid, NULL, 0);
        break;
    case TYPE_SIGN_INT16: // Signed Int16
        // printf("\nTYPE_SIGN_INT16");
        // *((short int *)ptr + position) = val->short_data_signed;
        shmid = shmget(key, sizeof(signed short int) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);

        if (addr != -1)
        {

            printf("%d:%d", addr, *((short int *)ptr + i));
        }
        else
        {
            printf("%d", *((short int *)ptr + i));
        }

        shmdt((void *)ptr);

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_UNSIGN_INT16: // Unsigned Int16
        // printf("\nTYPE_UNSIGN_INT16");
        // *((unsigned short int *)ptr + position) = val->short_data_unsigned;
        shmid = shmget(key, sizeof(unsigned short int) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);

        if (addr != -1)
        {

            printf("%d:%d", addr, *((unsigned short int *)ptr + i));
        }
        else
        {
            printf("%d", *((unsigned short int *)ptr + i));
        }

        shmdt((void *)ptr);

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_SIGN_INT32: // Signed Int32
        // printf("\nTYPE_SIGN_INT32");
        // *((int *)ptr + position) = val->big_data_signed;
        shmid = shmget(key, sizeof(signed int) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);

        if (addr != -1)
        {

            printf("%d:%d", addr, *((int *)ptr + i));
        }
        else
        {
            printf("%d", *((int *)ptr + i));
        }

        // return shmat(shmid, NULL, 0);
        shmdt((void *)ptr);

        break;
    case TYPE_UNSIGN_INT32: // Unsigned Int32
        // printf("\nTYPE_UNSIGN_INT32");
        // *((unsigned int *)ptr + position) = val->big_data_unsigned;
        shmid = shmget(key, sizeof(unsigned int) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);

        if (addr != -1)
        {

            printf("%d:%d", addr, *((unsigned int *)ptr + i));
        }
        else
        {
            printf("%d", *((unsigned int *)ptr + i));
        }

        shmdt((void *)ptr);

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_FLOAT: // Float
        // printf("\nTYPE_FLOAT");
        // *((float *)ptr + position) = val->f;
        shmid = shmget(key, sizeof(float) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);

        if (addr != -1)
        {

            printf("%d:%f", addr, *((float *)ptr + i));
        }
        else
        {

            printf("%f", addr, *((float *)ptr + i));
        }

        shmdt((void *)ptr);

        // return shmat(shmid, NULL, 0);
        break;
    case TYPE_FLOAT_INVERSE: // Float Inverse
        // printf("\nTYPE_FLOAT_INVERSE");
        // *((float *)ptr + position) = val->f;
        shmid = shmget(key, sizeof(float) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);

        if (addr != -1)
        {
            printf("%d:%f", addr, *((float *)ptr + i));
        }
        else
        {
            printf("%f", addr, *((float *)ptr + i));
        }

        shmdt((void *)ptr);

        // return shmat(shmid, NULL, 0);
        break;
    default:
        shmid = shmget(key, sizeof(signed short int) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);

        if (addr != -1)
        {

            printf("%d:%d", addr, *((int *)ptr + i));
        }
        else
        {
            printf("%d", *((int *)ptr + i));
        }

        shmdt((void *)ptr);

        // return (int *)shmat(shmid, NULL, 0);
        break;
    }
}

int printObjectAddressValue(int requestedOjectAddress)
{
    FILE *fsql;
    char command[500] = {0}, res1[20] = {0};
    datatypeUnion data;

    void *ptr;
    int i = 0, shmid, position = -1;
    ;

    int mapid = -1, mappedObjectAddress = -1, mappedASDUType = -1, mappedPoints = -1, mappedAddressType = -1, ntValue = -1;

    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT map.mapid, CASE WHEN mod_iec.mapid IS NULL THEN map.object_address ELSE mod_iec.object_address END, map.slave_type, map.points, map.address_type FROM map INNER JOIN modbus_iec104_map as mod_iec ON mod_iec.mapid = map.mapid AND mod_iec.mapid = (SELECT mapid FROM modbus_iec104_map WHERE object_address=%d) GROUP BY map.mapid HAVING MIN(mod_iec.object_address) OR MIN(map.object_address) ORDER BY map.address_type DESC,map.slave_type\"", requestedOjectAddress);

    fsql = popen(command, "r");

    if (fgets(res1, sizeof(res1), fsql) != NULL)
    {

        // printf("\nIn searchAndSetObjectAddressVal, sql res = %s\n", res1);
        sscanf(res1, "%d|%d|%d|%d|%d", &mapid, &mappedObjectAddress, &mappedASDUType, &mappedPoints, &mappedAddressType);
        // printf("\nIn searchAndSetObjectAddressVal, mapid = %d, obj address : %d, asdu type : %d, points : %d, address type : %d, requestedOjectAddress : %d\n", mapid, mappedObjectAddress, mappedASDUType, mappedPoints, mappedAddressType, requestedOjectAddress);

        /* Reading NT Value for given mapid */
        ntValue = readNTFlag(mapid);

        // printf("\nTYPE_BINARY");

        /* If Address type is Structured i.e. 1 then only set points. Since for address type Unstructured, there are individual memory blocks. */
        uint_fast16_t sharedMemPoints = mappedAddressType == 1 ? mappedPoints : 1;

        /* If Address type is Structured i.e. 1 then only set position. Since for address type Unstructured, there are individual memory blocks for each information object address and index starts from 0 so assigning 0. */
        position = mappedAddressType == 1 ? requestedOjectAddress - mappedObjectAddress : 0;

        if (mappedASDUType >= 1 && mappedASDUType <= 6)
        {
            /* For binary type each address will hold 1 byte of data */
            shmid = shmget(requestedOjectAddress, sizeof(unsigned char) * sharedMemPoints, 0666 | IPC_EXCL);
        }
        else
        {
            /* For other than binary type each address will hold 4 byte of data */
            shmid = shmget(requestedOjectAddress, 4 * sharedMemPoints, 0666 | IPC_EXCL);
        }

        ptr = shmat(shmid, NULL, 0);

        if (mappedASDUType == 1 || mappedASDUType == 2 || mappedASDUType == 3) /* Single Point */
        {
            data.uc = *((unsigned char *)ptr + position);
            printf("\nMapid : %d, ASDU Type = %d, Address : %d, Value : %d", mapid, mappedASDUType, requestedOjectAddress, data.uc);
        }
        else if (mappedASDUType == 4 || mappedASDUType == 5 || mappedASDUType == 6) /* Double Point */
        {
            data.uc = *((unsigned char *)ptr + position);
            printf("\nMapid : %d, ASDU Type = %d, Address : %d, Value : %d", mapid, mappedASDUType, requestedOjectAddress, data.uc);
        }
        else if (mappedASDUType == 7 || mappedASDUType == 8 || mappedASDUType == 9) /* Measured scaled value*/
        {
            data.big_data_signed = *((int *)ptr + position);
            printf("\nMapid : %d, ASDU Type = %d, Address : %d, Value : %d", mapid, mappedASDUType, requestedOjectAddress, data.big_data_signed);
        }
        else if (mappedASDUType == 10 || mappedASDUType == 11 || mappedASDUType == 12)
        {
            data.f = *((float *)ptr + position);
            printf("\nMapid : %d, ASDU Type = %d, Address : %d, Value : %f", mapid, mappedASDUType, requestedOjectAddress, data.f);
        }
        else if (mappedASDUType == 13 || mappedASDUType == 14 || mappedASDUType == 15)
        {
            data.f = *((float *)ptr + position);
            printf("\nMapid : %d, ASDU Type = %d, Address : %d, Value : %f", mapid, mappedASDUType, requestedOjectAddress, data.f);
        }

        shmdt((void *)ptr);
    }
    else
    {
        printf("\n Object address '%d' not found!", requestedOjectAddress);
    }
    pclose(fsql);
    return 0;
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
    // printf("\nIn readNTFlag, nt value : %d\n", val);

    return val;
}

int getModbusStrCount()
{
    FILE *fsql;
    int count = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from modbus_str \';", "r");
    fscanf(fsql, "%d", &count);
    fclose(fsql);
    return count;
}

/**
 * @brief returns number of mapped iec104 rows for given modbus string's rowid
 *
 * @param rowid
 * @return int
 */
int getIEC104StrCount(int rowid)
{
    FILE *fsql;
    int count = 0;
    char command[200] = {0};
    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \'SELECT COUNT(*) from map WHERE device = '%d' \';", rowid);

    fsql = popen(command, "r");
    fscanf(fsql, "%d", &count);
    fclose(fsql);
    return count;
}
