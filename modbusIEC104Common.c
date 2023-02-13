#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include "modbusIEC104Common.h"

#pragma region datatype unions / structures

int createIEC104ClientConnStateShareMemAddress(int key)
{
    char keyName[20] = {0};
    int shmid;

    shmid = shmget(key, sizeof(unsigned char), 0666 | IPC_CREAT);
    // key = ftok(keyName, 34);
    if (shmid < 0)
    {
        perror("\nError creating shared memory of nt flag.\n ");
        return -1;
    }
    return shmid;
}

void setIPLIST()
{
    FILE *fip;
    fip = popen("sqlite3 /var/www/html/iec104/db/iec104 \'select ip1,ip2,ip3,ip4,ip5,ip6,ip7,ip8,p1 from iecConfig\'", "r");
    fscanf(fip, "%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]", IP_LIST[0], IP_LIST[1], IP_LIST[2], IP_LIST[3], IP_LIST[4], IP_LIST[5], IP_LIST[6], IP_LIST[7]);
    pclose(fip);

    /* Create shared memory block for holding each iec104 client ip connection status */
    createIEC104ClientConnStateShareMemAddress(IEC104_CLIENT1_SHEM_ADDR);
    createIEC104ClientConnStateShareMemAddress(IEC104_CLIENT2_SHEM_ADDR);
    createIEC104ClientConnStateShareMemAddress(IEC104_CLIENT3_SHEM_ADDR);
    createIEC104ClientConnStateShareMemAddress(IEC104_CLIENT4_SHEM_ADDR);
    createIEC104ClientConnStateShareMemAddress(IEC104_CLIENT5_SHEM_ADDR);
    createIEC104ClientConnStateShareMemAddress(IEC104_CLIENT6_SHEM_ADDR);
    createIEC104ClientConnStateShareMemAddress(IEC104_CLIENT7_SHEM_ADDR);
    createIEC104ClientConnStateShareMemAddress(IEC104_CLIENT8_SHEM_ADDR);
}

#pragma endregion
