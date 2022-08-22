#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

#define MODBUS_SHMEM_START_ADDR 70000 /* Modbus start address */
#define NT_SHMEM_START_ADDR 80000     /* NT flag start address */

int main(int argc, char const *argv[])
{
    // int key = ftok(".", 34);
    int key = ftok("m_2", 34);
    int *arr;

    //sqlite3 /www/pages/iec104/db/iec104 "SELECT m_str.rowid,m_str.map,map.object_address FROM modbus_str as m_str LEFT OUTER JOIN map ON map.mapid = m_str.map ORDER BY m_str.rowid"
    int shmid = shmget(key, sizeof(signed short int) * 5, 0666 | IPC_EXCL);

    printf("SHMID : %d\n", shmid);
    arr = shmat(shmid, NULL, 0);

    int i;
    for (i = 0; i < 5; i++)
        printf("%d\n", arr[i]);

    // printf("\n%d", arr[i]);
    shmdt((void *)arr);
    // shmctl(shmid, IPC_RMID, NULL);
    return 0;
}
