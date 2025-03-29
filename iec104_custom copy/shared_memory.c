#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <string.h>

#include "shared_memory.h"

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
        // printf(", data %d\n", data.uc);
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
