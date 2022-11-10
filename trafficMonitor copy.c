#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdint.h>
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
int getModbusStrCount();
int getIEC104StrCount();
int printShareMemData(int key, int len, int dtype);

int main(int argc, char const *argv[])
{
    int i = 0, totalModbusStrCount = 0, totalIEC104StrCount = 0;
    FILE *fp;
    int sid = 0, ftype = 0, str1 = 0, str2 = 0, modbusPoints = 0, iec104Points = 0, dtype = 0, asdu = 0, frm = 0, rowid = 0, map = 0, objAdd = 0, modStrCount = 0, modbusRowIdStatus = 0;
    float slope = 0, b_yintercept = 0;

    char res[100] = {0};

    totalIEC104StrCount = getIEC104StrCount();
    totalModbusStrCount = getModbusStrCount();

    fp = popen("sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.map,m_str.points,m_str.data_format,map.address_type,map.object_address,map.points,map.slave_type FROM modbus_str as m_str LEFT OUTER JOIN map ON map.mapid = m_str.map ORDER BY m_str.rowid \';", "r");
    while (i < totalModbusStrCount)
    {
        fgets(res, sizeof(res), fp);
        // printf("\n\nStr %d : %s", i, res);
        sscanf(res, "%d|%d|%d|%d|%d|%d|%d", &rowid, &map, &modbusPoints, &dtype, &objAdd, &iec104Points, &asdu);

        printf("%d=", rowid);

        /* Get Modbus data status flag */
        printShareMemData(MODBUS_STATUS_START_ADDR + rowid, 1, TYPE_BINARY);

        printf("=");

        /* Modbus Data Print */
        printShareMemData(MODBUS_SHMEM_START_ADDR + rowid, modbusPoints, dtype);

        /* IEC104 Data Print */
        if (map != 0)
        {
            printf("=");

            printf("%d=", objAdd);

            if (asdu >= 1 && asdu <= 3) // SINGLE POINT
            {
                printShareMemData(objAdd, iec104Points, TYPE_BINARY);
            }
            else if (asdu >= 4 && asdu <= 6) // DOUBLE POINT
            {
                printShareMemData(objAdd, iec104Points, TYPE_BINARY);
            }
            else if (asdu >= 7 && asdu <= 9) // MEASURED SCALED
            {
                printShareMemData(objAdd, iec104Points, TYPE_SIGN_INT16);
            }
            else if (asdu >= 10 && asdu <= 12) /// FLOAT
            {
                printShareMemData(objAdd, iec104Points, TYPE_FLOAT);
            }
            else if (asdu >= 13 && asdu <= 15) // MEASURED NORMALIZED POINT
            {
                printShareMemData(objAdd, iec104Points, TYPE_FLOAT);
            }
        }
        printf("=\n");
        i++;
        rowid = 0;
        map = 0;
        modbusPoints = 0;
        dtype = 0;
        objAdd = 0;
        iec104Points = 0;
        asdu = 0;
    }
    pclose(fp);

    return 0;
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
int getIEC104StrCount()
{
    FILE *fsql;
    int count = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from map \';", "r");
    fscanf(fsql, "%d", &count);
    fclose(fsql);
    return count;
}

/**
 * @brief Sets all mapped modbus address or bit no mapped
 * with respect to iec104 address in given struct.
 * This struct consists rowid, mapid and other required mapping information.
 * @param mappingDetail struct containing all mapping details whose unstructured iec14 mapping is to be set
 */
void printUnstructuredMappingDetails(mapDetailsStruct *mappingDetail)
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

int printShareMemData(int key, int len, int dtype)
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

        for (i = 0; i < len; i++)
        {
            // printf(" i = %d", i);
            if (i == 0)
            {
                printf("%d", *((uint_fast8_t *)ptr + i));
            }
            else
            {
                printf(",%d", *((uint_fast8_t *)ptr + i));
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
        for (i = 0; i < len; i++)
        {
            if (i == 0)
            {
                printf("%d", *((short int *)ptr + i));
            }
            else
            {
                printf(",%d", *((short int *)ptr + i));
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
        for (i = 0; i < len; i++)
        {
            if (i == 0)
            {
                printf("%d", *((unsigned short int *)ptr + i));
            }
            else
            {
                printf(",%d", *((unsigned short int *)ptr + i));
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
        for (i = 0; i < len; i++)
        {
            if (i == 0)
            {
                printf("%d", *((int *)ptr + i));
            }
            else
            {
                printf(",%d", *((int *)ptr + i));
                /* code */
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
        for (i = 0; i < len; i++)
        {
            if (i == 0)
            {
                printf("%d", *((unsigned int *)ptr + i));
            }
            else
            {
                printf(",%d", *((unsigned int *)ptr + i));
                /* code */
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
        for (i = 0; i < len; i++)
        {
            if (i == 0)
            {
                printf("%f", *((float *)ptr + i));
            }
            else
            {
                printf(",%f", *((float *)ptr + i));
                /* code */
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
        for (i = 0; i < len; i++)
        {
            if (i == 0)
            {
                printf("%f", *((float *)ptr + i));
            }
            else
            {
                printf(",%f", *((float *)ptr + i));
                /* code */
            }
        }
        shmdt((void *)ptr);

        // return shmat(shmid, NULL, 0);
        break;
    default:
        shmid = shmget(key, sizeof(signed short int) * len, 0666 | IPC_EXCL);
        ptr = shmat(shmid, NULL, 0);
        for (i = 0; i < len; i++)
        {
            if (i == 0)
            {
                printf("%d", *((int *)ptr + i));
            }
            else
            {
                printf(",%d", *((int *)ptr + i));
                /* code */
            }
        }
        shmdt((void *)ptr);

        // return (int *)shmat(shmid, NULL, 0);
        break;
    }
    shmdt(ptr);
}
