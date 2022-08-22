#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

#define MODBUS_SHMEM_START_ADDR 70000 /* Modbus start address */
#define NT_SHMEM_START_ADDR 80000     /* NT flag start address */

int getModbusStrCount();
int clearShareMem(int key, int len, int dtype);

int main(int argc, char const *argv[])
{
    int i = 0, rowid = 0, objAdd = 0, mapid = 0, modbusPoints = 0, iec104Points = 0, asdu = 0, dtype = 0;
    int modStrCount = getModbusStrCount();
    char res[50] = {0};
    //sqlite3 /www/pages/iec104/db/iec104 "SELECT m_str.rowid,m_str.map,map.object_address FROM modbus_str as m_str LEFT OUTER JOIN map ON map.mapid = m_str.map ORDER BY m_str.rowid"

    FILE *fp = popen(" sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.len,m_str.data_format,m_str.map,map.object_address,map.slave_type,map.points FROM modbus_str as m_str LEFT OUTER JOIN map ON map.mapid = m_str.map ORDER BY m_str.rowid\'", "r");
    while (fgets(res, sizeof(res), fp) != 0)
    {
        printf(" \nStr %d : %s", i, res);
        sscanf(res, "%d|%d|%d|%d|%d|%d|%d", &rowid, &modbusPoints, &dtype, &mapid, &objAdd, &asdu, &iec104Points);

        /* Clearing modbus share memory */
        if (clearShareMem(MODBUS_SHMEM_START_ADDR + rowid, modbusPoints, dtype) == -1)
        {
            perror("\nError deleting modbus row id ");
            printf("%d , key %d", rowid, MODBUS_SHMEM_START_ADDR + rowid);
        }

        /* Clearing iec104 share memory */
        if (clearShareMem(objAdd, modbusPoints, dtype) == -1)
        {
            perror("\nError deleting iec104 address  ");
            printf("%d", objAdd);
        }

        /* Clearing nt share memory */
        if (clearShareMem(NT_SHMEM_START_ADDR + mapid, 1, 1) == -1)
        {
            perror("\nError deleting nt flag mapid ");
            printf("%d , key %d", mapid, MODBUS_SHMEM_START_ADDR + mapid);
        }

        rowid = 0;
        objAdd = 0;
        dtype = 0;
        mapid = 0;
        modbusPoints = 0;
        iec104Points = 0;
        asdu = 0;
        i++;
    }
}
int getModbusStrCount()
{
    FILE *fsql;
    int count = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(rowid) from modbus_str \';", "r");
    fscanf(fsql, "%d", &count);
    fclose(fsql);
    printf("Count : %d \n", count);
    return count;
}
int clearShareMem(int key, int len, int dtype)
{

    int shmid, i;

    if (dtype == 1)
    {
        if (len % 8 != 0)
        {
            len = len + (8 - (len % 8));
        }
        shmid = shmget(key, sizeof(unsigned char) * len, 0666 | IPC_EXCL);
    }
    else
    {
        shmid = shmget(key, 4 * len, 0666 | IPC_CREAT);
    }
    printf("SHMID : %d\n", shmid);
    // shmdt((void *)arr);
    return shmctl(shmid, IPC_RMID, NULL);
}
