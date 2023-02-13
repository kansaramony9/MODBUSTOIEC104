/**
 * @file clearShareMem.c
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2022-11-09
 *
 * @copyright Copyright (c) 2022
 * Compile this program with user defined header 'modbusCommon.c' . Command : 'arm-linux-gnueabihf-gcc clearShareMem.c modbusCommon.c -o clearShareMem'
 * To remove shared memory using cli created use command 'ipcrm -M <keyInDecimal>'
 */
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

#include "modbusCommon.h"

int clearShareMem(int key, int len, int dtype);
void clearUnstructuredMappingDetails(int mapid, int asdu);

int main(int argc, char const *argv[])
{
    int i = 0, rowid = 0, objAdd = 0, mapid = 0, modbusPoints = 0, iec104Points = 0, asdu = 0, dtype = 0, addressType = -1;
    // int modStrCount = getModbusStrCount();
    char rowSqlRes[50] = {0}, command[300] = {0}, mapSqlRes[50] = {0};
    FILE *frowSQL, *fmapSQL;

    // sqlite3 /var/www/html/iec104/db/iec104 "SELECT m_str.rowid,m_str.map,map.object_address FROM modbus_str as m_str LEFT OUTER JOIN map ON map.mapid = m_str.map ORDER BY m_str.rowid"

    frowSQL = popen(" sqlite3 /var/www/html/iec104/db/iec104 \'SELECT m_str.rowid,m_str.points,m_str.data_format FROM modbus_str AS m_str ORDER BY m_str.rowid\'", "r");
    while (fgets(rowSqlRes, sizeof(rowSqlRes), frowSQL) != 0)
    {
        printf(" \nStr %d : %s", i, rowSqlRes);
        sscanf(rowSqlRes, "%d|%d|%d", &rowid, &modbusPoints, &dtype);

        /* Clearing modbus row id status block from shared memory */
        clearShareMem(MODBUS_STATUS_START_ADDR + rowid, 1, TYPE_BINARY);

        /* Clearing modbus share memory */
        if (clearShareMem(MODBUS_SHMEM_START_ADDR + rowid, modbusPoints, dtype) == -1)
        {
            perror("\nError deleting modbus row id ");
            printf("%d , key %d", rowid, MODBUS_SHMEM_START_ADDR + rowid);
        }

        /* Clearing iec104 share memory */
        sprintf(command, "sqlite3 /var/www/html/iec104/db/iec104 \"SELECT map.mapid,map.object_address,map.slave_type,map.address_type,map.points FROM map INNER JOIN modbus_iec104_map as mod_iec ON mod_iec.mapid = map.mapid WHERE map.device = '%d' GROUP BY mod_iec.mapid HAVING MIN(mod_iec.modbus_addr);\";", rowid);
        fmapSQL = popen(command, "r");

        while (fgets(mapSqlRes, sizeof(mapSqlRes), fmapSQL) != NULL)
        {
            // printf("\n iecb 104 res : %s", mapSqlRes);
            sscanf(mapSqlRes, "%d|%d|%d|%d|%d", &mapid, &objAdd, &asdu, &addressType, &iec104Points);

            if (addressType == 1)
            {
                if (asdu >= 1 && asdu <= 6)
                {
                    asdu = 1;
                }

                /* If address type is structured */
                if (clearShareMem(objAdd, iec104Points, asdu) == -1)
                {
                    perror("\nError deleting iec104 address  ");
                    printf("%d", objAdd);
                }
            }
            else
            {
                /* If address type is Unstructured */
                clearUnstructuredMappingDetails(mapid, asdu);
            }

            /* Clearing nt share memory */
            if (clearShareMem(NT_SHMEM_START_ADDR + mapid, 1, 1) == -1)
            {
                perror("\nError deleting nt flag mapid ");
                printf("%d , key %d", mapid, NT_SHMEM_START_ADDR + mapid);
            }
        } /* End of while, iec104 mapping */

        pclose(fmapSQL);

        rowid = 0;
        objAdd = 0;
        asdu = 0;
        dtype = 0;
        mapid = 0;
        modbusPoints = 0;
        iec104Points = 0;
        asdu = 0;
        i++;
    } /* End of main while, rowid mapping */
    pclose(frowSQL);
}

int getModbusStrCount()
{
    FILE *fsql;
    int count = 0;
    fsql = popen("sqlite3 /var/www/html/iec104/db/iec104 \'select COUNT(rowid) from modbus_str \';", "r");
    fscanf(fsql, "%d", &count);
    fclose(fsql);
    printf("Count : %d \n", count);
    return count;
}

void clearUnstructuredMappingDetails(int mapid, int asdu)
{
    printf("\nIn clearUnstructuredMappingDetails, mapid : %d,asdu : %d", mapid, asdu);

    FILE *fsql;
    int i = 0, count = 0, object_address;
    char command[220] = {0}, res[50] = {0};

    /* If asdu is single point /Double point then no .of databytes in shared memory for each  object address is 1byte which is used for modbus data format 1 */
    if (asdu >= 1 && asdu <= 6)
    {
        asdu = 1;
    }

    /* Getting unstructured rows of modbus to iec104 object address mapping for given mapid */
    sprintf(command, "sqlite3 /var/www/html/iec104/db/iec104 \'SELECT object_address FROM modbus_iec104_map as mod_iec WHERE mod_iec.mapid = '%d' GROUP BY object_address ORDER BY mod_iec.modbus_addr\';", mapid);
    fsql = popen(command, "r");
    printf("\n In clearUnstructuredMappingDetails, sqlcommand : %s ", command);
    /* Iterating to each row for clearing object address */
    while (fgets(res, sizeof(res), fsql) != NULL)
    {

        sscanf(res, "%d", &object_address);
        printf("\n In clearUnstructuredMappingDetails, object address : %d ", object_address);
        /* Deleting individual shared memory block with object address as key and length is 1 */
        clearShareMem(object_address, 1, asdu);

        i++;
    }

    // fscanf(fsql, "%d", &count);
    pclose(fsql);
}

int clearShareMem(int key, int len, int dtype)
{

    int shmid, i;
    // printf("\n Clearing Shared Memory of key : %d, len : %d , dtype : %d ", key, len, dtype);
    if (dtype == 1)
    {
        if ((key >= MODBUS_SHMEM_START_ADDR && key <= NT_SHMEM_START_ADDR) && (len % 8 != 0))
        {
            len = len + (8 - (len % 8));
        }
        // printf("\nInside if 1\n");
        printf("\n Clearing Shared Memory of key : %d, len : %d , dtype : %d ", key, len, dtype);

        shmid = shmget(key, 1 * len, 0666 | IPC_CREAT);
    }
    else
    {
        shmid = shmget(key, 4 * len, 0666 | IPC_CREAT);
    }
    printf("SHMID : %d\n", shmid);
    // shmdt((void *)arr);
    return shmctl(shmid, IPC_RMID, NULL);
}
