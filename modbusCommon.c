#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <signal.h>
#include "modbusCommon.h"

void setGlobalModbusRespDataStart()
{
    if (ModbusConnectionType == 1)
    {
        ModbusRespDataStart = 3;
    }
    else
    {
        ModbusRespDataStart = 9;
    }
}

void setSignalAlarmHandler()
{
    // Multiple signals
    signal(SIGINT, multiple_signals_callback_handler);
    signal(SIGSEGV, multiple_signals_callback_handler);
    signal(SIGTERM, multiple_signals_callback_handler);
}

void multiple_signals_callback_handler(int signum)
{

    printf("Caught Ctrl+C / Segmentation fault / Kill signal detected.\n");

    resetAllRowidConnectionStatus();
    // Terminate program
    exit(signum);
}

void resetAllRowidConnectionStatus()
{
    int rowid, mapid;
    char command[400] = {0}, mapSqlCommand[400] = {0}, res[10] = {0}, sqlRes[10] = {0};
    FILE *fsql, *fmapSql;
    datatypeUnion modbusResponseStatus, iec104ResponseStatus;

    modbusResponseStatus.uc = 0;
    iec104ResponseStatus.uc = 1; // FOr iec104 map NT Flag is set to 1 for data not available

    printf("\n ============================================>Resetting all rowid for connection type : %d\n", ModbusConnectionType);

    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT m_str.rowid FROM modbus_str as m_str where m_str.connection_type = %d ORDER BY m_str.rowid; \";", ModbusConnectionType);

    fsql = popen(command, "r");

    /* Iterating for all rowid for given connection type(Modbus TCP / Modbus Serial)*/
    while (fgets(res, sizeof(res), fsql) != NULL)
    {
        sscanf(res, "%d", &rowid);
        printf("\n Resetting rowid : %d", rowid);

        /* Setting 0 to current rowid connection state*/
        updateValueToShareMemory(MODBUS_STATUS_START_ADDR + rowid, &modbusResponseStatus, 0, TYPE_BINARY, 1);

        /* Get mapped rows for current rowid */
        sprintf(mapSqlCommand, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT mapid  FROM map WHERE map.device = '%d' ORDER BY mapid;\";", rowid);

        fmapSql = popen(mapSqlCommand, "r");

        while (fgets(sqlRes, sizeof(sqlRes), fmapSql) != NULL)
        {
            sscanf(sqlRes, "%d", &mapid);
            printf(", Resetting mapid : %d", mapid);
            /* Setting NT flag 1 to current mapid */
            updateValueToShareMemory(NT_SHMEM_START_ADDR + mapid, &iec104ResponseStatus, 0, TYPE_BINARY, 1);
        }

        rowid = 0;
        mapid = 0;
    }
}

int createModbusShareMemAddress(int rowid, int len, int dtype)
{
    char keyName[20] = {0};
    int key, shmid;
    sprintf(keyName, "m_%d", rowid);

    key = MODBUS_SHMEM_START_ADDR + rowid;

    printf("Inside createModbusShareMemAddress, rowid : %d , len : %d, data type : %d", rowid, len, dtype);

    /*For binary required byte is 1 else for other datatypes using 4 bytes*/
    if (dtype == 1)
    {
        if (len % 8 != 0)
        {
            len = len + (8 - (len % 8));
        }
        shmid = shmget(key, sizeof(unsigned char) * len, 0666 | IPC_CREAT);
    }
    else
    {
        shmid = shmget(key, 4 * len, 0666 | IPC_CREAT);
    }
    // switch (dtype)
    // {
    // case TYPE_BINARY: //Binary
    //     shmid = shmget(key, sizeof(unsigned char) * len, 0666 | IPC_CREAT);
    //     // return (unsigned char *)shmat(shmid, NULL, 0);
    //     break;
    // case TYPE_SIGN_INT16: //Signed Int16
    //     shmid = shmget(key, sizeof(signed short int) * len, 0666 | IPC_CREAT);
    //     // return (short int *)shmat(shmid, NULL, 0);
    //     break;
    // case TYPE_UNSIGN_INT16: //Unsigned Int16
    //     shmid = shmget(key, sizeof(unsigned short int) * len, 0666 | IPC_CREAT);
    //     // return (unsigned short int *)shmat(shmid, NULL, 0);
    //     break;
    // case TYPE_SIGN_INT32: //Signed Int32
    //     shmid = shmget(key, sizeof(signed int) * len, 0666 | IPC_CREAT);
    //     // return (int *)shmat(shmid, NULL, 0);

    //     break;
    // case TYPE_UNSIGN_INT32: //Unsigned Int32
    //     shmid = shmget(key, sizeof(unsigned int) * len, 0666 | IPC_CREAT);
    //     // return (unsigned int *)shmat(shmid, NULL, 0);
    //     break;
    // case TYPE_FLOAT: //Float
    //     shmid = shmget(key, sizeof(float) * len, 0666 | IPC_CREAT);
    //     // return (float *)shmat(shmid, NULL, 0);
    //     break;
    // case TYPE_FLOAT_INVERSE: //Float Inverse
    //     shmid = shmget(key, sizeof(float) * len, 0666 | IPC_CREAT);
    //     // return (float *)shmat(shmid, NULL, 0);
    //     break;
    // default:
    //     shmid = shmget(key, sizeof(int) * len, 0666 | IPC_CREAT);
    //     // return (int *)shmat(shmid, NULL, 0);
    //     break;
    // }
    if (shmid < 0)
    {
        perror("\nError creating error for row id :");
        printf("%d\n", rowid);
        return -1;
    }
    return shmid;
}

int createIEC104ShareMemAddress(int addr, int len, int asdu)
{
    char keyName[20] = {0};
    int key, shmid;

    // key = ftok(keyName, 34);
    key = addr;

    // printf("\n In createIEC104ShareMemAddress, key : %d , points : %d, asdu : %d", addr, len, asdu);
    /*For Single/Double ASDU type required byte is 1 */
    if (asdu >= 1 && asdu <= 6)
    {
        shmid = shmget(key, sizeof(unsigned char) * len, 0666 | IPC_CREAT);
    }
    else
    {
        /* for other datatypes than Single/Double type using 4 bytes */
        shmid = shmget(key, 4 * len, 0666 | IPC_CREAT);
    }

    if (shmid < 0)
    {
        perror("\nError creating shared memory for asdu object address ");
        printf(" %d\n", addr);
        return -1;
    }
    return shmid;
}

int createNTFlagShareMemAddress(int map)
{
    char keyName[20] = {0};
    int key, shmid;

    key = NT_SHMEM_START_ADDR + map;
    shmid = shmget(key, sizeof(unsigned char), 0666 | IPC_CREAT);
    // key = ftok(keyName, 34);
    if (shmid < 0)
    {
        perror("\nError creating shared memory of nt flag.\n ");
        return -1;
    }
    return shmid;
}

int createModbusStringStatusShareMemAddress(int rowid)
{
    char keyName[20] = {0};
    int key, shmid;

    key = MODBUS_STATUS_START_ADDR + rowid;
    shmid = shmget(key, sizeof(unsigned char), 0666 | IPC_CREAT);
    // key = ftok(keyName, 34);
    if (shmid < 0)
    {
        perror("\nError creating shared memory of nt flag.\n ");
        return -1;
    }
    return shmid;
}

int resetAllModbusStatus(int *idListPtr, int len)
{
    int resetSHMId;
    unsigned char *ptr;
    for (int i = 0; i < len; i++)
    {
        resetSHMId = *(idListPtr + i);
        printf("\n In resetAllModbusStatus, Modbus Status FLAG SHMid : %d ", resetSHMId);
        ptr = shmat(resetSHMId, NULL, 0);
        if (ptr == (unsigned char *)-1)
        {
            perror("\nNo ptr found.");
            printf("SHM Id : %d\n", resetSHMId);
            continue;
        }
        *ptr = 0;
        shmdt((void *)ptr);
    }
}

int resetNTFlagList(int *idListPtr, int len)
{
    int resetSHMId;
    unsigned char *ptr;
    for (int i = 0; i < len; i++)
    {
        resetSHMId = *(idListPtr + i);
        printf("\n In resetNTFlagList, NT FLAG SHMid : %d ", resetSHMId);
        ptr = shmat(resetSHMId, NULL, 0);
        if (ptr == (unsigned char *)-1)
        {
            perror("\nNo ptr found.");
            printf("SHM Id : %d\n", resetSHMId);
            continue;
        }
        *ptr = 1;
        shmdt((void *)ptr);
    }
}

int setMappingData(mapDetailsStruct *mappingDetail, unsigned char *readbuf, int rowidModbusCount)
{
    datatypeUnion modbusData1, modbusData0, bitMaskingModbusData, ntData;
    unsigned short int points = 0, modbusRowStartAddr, modbusMapStartAddr = 0, bitMapStartNo = 0, currentModbusAddress = 0, iec104CurrentObjectAddress = 0, dtype = mappingDetail->modbus_data_format, iec104ObjectAddressCtr = 0, temp = 0;
    bool isDoublePoint = false;
    modbusRowStartAddr = mappingDetail->modbus_starting_address;

    // int t1 = *(mappingDetail->modbus_mapping_addr_ptr + 2);

    printf("\na.1\n");
    points = mappingDetail->points;
    modbusMapStartAddr = (int)mappingDetail->modbus_mapping_addr_ptr;
    /* If address type is Structured */
    if (mappingDetail->address_type == 1)
    {
        /* Getting current modbus & iec104 mapped start address insequence */
        iec104CurrentObjectAddress = (int)mappingDetail->object_address;
    }
    printf("\na.2\n");
    /* If bit masking is enabled */
    if (mappingDetail->bit_masking == 1)
    {

        /* Getting current bit masked address value and updating to shared memory */
        bitMaskingModbusData = getModbusData(readbuf, mappingDetail->modbus_data_format, modbusRowStartAddr, modbusMapStartAddr, mappingDetail->bit_masking);

        int updateShareMemPosition = dtype > 3 ? (modbusMapStartAddr - modbusRowStartAddr) / 2 : (modbusMapStartAddr - modbusRowStartAddr);

        printf("\na.2.1\n", bitMaskingModbusData.short_data_unsigned);

        updateValueToShareMemory(MODBUS_SHMEM_START_ADDR + mappingDetail->rowid, &bitMaskingModbusData, updateShareMemPosition, dtype, rowidModbusCount);
        printf("\na.2.2\n");
        /* Setting modbus data of current mapped bit masked modbus address byte to readbuf */
        readbuf = bitMaskingModbusData.c;
        modbusRowStartAddr = 0;
        bitMapStartNo = (int)mappingDetail->bit_no;
        printf("\na.2.3 | %x %x\n", readbuf[0], readbuf[1]);
        dtype = TYPE_BINARY;
    }

    /* Checking if ASDU type is Double point . Returns true if ASDU type is between 4 and 6*/
    isDoublePoint = (mappingDetail->asdu >= 4) && (mappingDetail->asdu <= 6) && mappingDetail->double_pt_as_single_pt != 1;

    /* For Double point, modbus points is 2x*/
    if (isDoublePoint)
    {

        points = mappingDetail->points * 2;
    }

    printf("\na.3\n");
    // printf("\n In setMappingdata, modbus start address : %d, iec104 start address : %d, datatype : %d\n", mappingDetail->modbus_mapping_addr_ptr, mappingDetail->object_address, mappingDetail->modbus_data_format);

    for (int i = 0; i < points; i++)
    {
        printf("\n In setMappingData, i : %d , points : %d", i, points);
        if (mappingDetail->address_type == 1)
        {
            /* If Structured Type */

            if (mappingDetail->bit_masking == 1)
            {
                /* If bitmasking enabled so getting current bit no  by adding offset value as it is in seq */
                currentModbusAddress = bitMapStartNo + i;
            }
            else
            {
                /* modbus address in sequence so adding start address with offset value to get current modbus address */
                currentModbusAddress = mappingDetail->modbus_data_format > 3 ? modbusMapStartAddr + (i * 2) : modbusMapStartAddr + i;
            }
            /* Getting IEC104 Object Address */

            /* Setting index number for value of object address to be added in shared memory block at key same as iec104 starting object address. E.g. Object address = 3001 and total points = 12 then for 3003 location in shared memory will be address of 3001 + 2 (value of i)  */
            /* Also if ASDU type is double point then total mapping structures  would be half of current points that is used for this loop(for double point it is already multiplied by 2 before for loop) so indexing will be half of current index.*/
            iec104ObjectAddressCtr = isDoublePoint ? (i / 2) : i;
        }
        else
        {
            /* If Unstructured Type */

            if (mappingDetail->bit_masking == 1)
            {
                /* Bitmasking is enabled and bit no is not in sequence so getting bit no from array by adding array address with offset value. */
                currentModbusAddress = *(mappingDetail->bit_no + i);
            }
            else
            {
                /* Here modbus address is not in sequence so getting address from array by adding array's address with offset value */

                currentModbusAddress = *(mappingDetail->modbus_mapping_addr_ptr + i);
                printf("\n %d modbus addr : %d", i, mappingDetail->modbus_mapping_addr_ptr[i]);
            }

            /* Getting iec104 object address from array by getting value of address added with index value*/
            /* Also if ASDU type is double point then total mapping structures  would be half of current points that is used for this loop(for double point it is already multiplied by 2 before for loop) so indexing will be half of current index.*/
            iec104CurrentObjectAddress = isDoublePoint ? *(mappingDetail->object_address + (i / 2)) : *(mappingDetail->object_address + i);

            /* As object address are not in sequence for Unstructured type, each object address has its own unique key location in shared memory address by its address */
            iec104ObjectAddressCtr = 0;
        }

        /* Getting Modbus Data */
        modbusData1 = getModbusData(readbuf, dtype, modbusRowStartAddr, currentModbusAddress, mappingDetail->bit_masking);

        printf("\n %d : value : %d , address type : %d , modbus address : %d, iec104 address : %d \n", i, modbusData1.uc, mappingDetail->address_type, currentModbusAddress, iec104CurrentObjectAddress);

        /* Updating modbus value to shared memory if bitmasking not available as in this loop modbus data contains bit value of single modbus address that is updated already before for loop */
        if (mappingDetail->bit_masking != 1)
        {
            /* For modbus data format of 32-bit type difference between two addresses are in multiples of 2 as data if formed of 2 modbus register address.*/
            int modbusPosition = mappingDetail->modbus_data_format > 3 ? (currentModbusAddress - modbusRowStartAddr) / 2 : currentModbusAddress - modbusRowStartAddr;

            updateValueToShareMemory(MODBUS_SHMEM_START_ADDR + mappingDetail->rowid, &modbusData1, modbusPosition, dtype, rowidModbusCount);
        }

        if (isDoublePoint && (i % 2 == 0))
        {
            /* If double point and reading first point then skip and get 2nd point value then set IEC104 value */
            modbusData0 = modbusData1;
            continue;
        }

        /* Setting iec104 value */
        spanConversation(mappingDetail, iec104CurrentObjectAddress, iec104ObjectAddressCtr, &modbusData1, &modbusData0);
        printf("\n-----\n");

        /* Clearing modbus data old values */
        memset(modbusData1.c, 0, sizeof(modbusData1.c));
        memset(modbusData0.c, 0, sizeof(modbusData0.c));
    }

    /* Updating nt flag for current mapping string to shared memory */
    ntData.uc = 0;
    updateValueToShareMemory(NT_SHMEM_START_ADDR + mappingDetail->mapid, &ntData, 0, TYPE_BINARY, 1);
}
// int setMappingData(mapDetailsStruct *mappingDetail, unsigned char *readbuf, int rowidModbusCount)
// {
//     datatypeUnion modbusData1, modbusData0, bitMaskingModbusData, ntData;
//     short unsigned int points = 0, modbusRowStartAddr, modbusMapStartAddr = 0, bitMapStartNo = 0, currentModbusAddress = 0, iec104CurrentObjectAddress = 0, dtype = mappingDetail->modbus_data_format, iec104ObjectAddressCtr = 0, temp = 0;
//     bool isDoublePoint = false;
//     modbusRowStartAddr = mappingDetail->modbus_starting_address;

//     int t1 = *(mappingDetail->modbus_mapping_addr_ptr + 2);
//     printf("\n In setMappingdata, modbus start address : %d \t value %d, iec104 start address : %d, datatype : %d", mappingDetail->modbus_mapping_addr_ptr, t1, mappingDetail->object_address, mappingDetail->modbus_data_format);

//     return;
//     /* If address type is Structured */
//     if (mappingDetail->address_type == 1)
//     {
//         /* Getting current modbus & iec104 mapped start address insequence */
//         modbusMapStartAddr = (int)mappingDetail->modbus_mapping_addr_ptr;
//         iec104CurrentObjectAddress = (int)mappingDetail->object_address;
//     }
//     /* If bit masking is enabled */
//     if (mappingDetail->bit_masking == 1)
//     {
//         /* Getting current bit masked address value and updating to shared memory */
//         bitMaskingModbusData = getModbusData(readbuf, mappingDetail->modbus_data_format, modbusRowStartAddr, modbusMapStartAddr);
//         updateValueToShareMemory(MODBUS_SHMEM_START_ADDR + mappingDetail->rowid, &bitMaskingModbusData, modbusMapStartAddr - modbusRowStartAddr, dtype, rowidModbusCount);

//         /* Setting modbus data of current mapped bit masked modbus address byte to readbuf */
//         readbuf = bitMaskingModbusData.c;
//         modbusRowStartAddr = 0;
//         bitMapStartNo = (int)mappingDetail->bit_no;
//         dtype = TYPE_BINARY;
//         isDoublePoint = mappingDetail->asdu >= 4 && mappingDetail->asdu <= 6;
//     }

//     for (size_t i = 0; i < mappingDetail->points; i++)
//     {

//         if (mappingDetail->address_type == 1)
//         {
//             /* If Structured Type */

//             if (mappingDetail->bit_masking == 1)
//             {
//                 /* If bitmasking enabled so getting current bit no  by adding offset value as it is in seq */
//                 currentModbusAddress = bitMapStartNo + i;
//             }
//             else
//             {
//                 /* modbus address in sequence so adding start address with offset value to get current modbus address */
//                 currentModbusAddress = modbusMapStartAddr + i;
//             }
//             /* Getting IEC104 Object Address */

//             /* Increment object address as it is in sequence */
//             // iec104CurrentObjectAddress++;

//             /* Setting index number for value of object address to be added in shared memory block at key same as iec104 starting object address. E.g. Object address = 3001 and total points = 12 then for 3003 location in shared memory will be address of 3001 + 2 (value of i)  */
//             iec104ObjectAddressCtr = i;
//         }
//         else
//         {
//             /* If Unstructured Type */

//             if (mappingDetail->bit_masking == 1)
//             {
//                 /* Bitmasking is enabled and bit no is not in sequence so getting bit no from array by adding array address with offset value*/
//                 currentModbusAddress = *(mappingDetail->bit_no + i);
//             }
//             else
//             {
//                 /* Here modbus address is not in sequence so getting address from array by adding array's address with offset value */
//                 currentModbusAddress = *(mappingDetail->modbus_mapping_addr_ptr + i);
//             }
//             printf("\n %d : ptr addr : %d , value : %d , address type : %d , modbus address : %d", i, mappingDetail->modbus_mapping_addr_ptr, *(mappingDetail->modbus_mapping_addr_ptr + i), mappingDetail->address_type, currentModbusAddress);
//             continue;
//             /* Getting iec104 object address from array by getting value of address added with index value*/
//             iec104CurrentObjectAddress = *(mappingDetail->modbus_mapping_addr_ptr + i);

//             /* As object address are not in sequence for Unstructured type, each object address has its own unique key location in shared memory address by its address */
//             iec104ObjectAddressCtr = 0;
//         }

//         /* Getting Modbus Data */
//         modbusData1 = getModbusData(readbuf, dtype, modbusRowStartAddr, currentModbusAddress);

//         /* Updating modbus value to shared memory if bitmasking not available as in this loop modbus data contains bit value of single modbus address that is updated already before for loop */
//         if (mappingDetail->bit_masking != 1)
//         {
//             updateValueToShareMemory(MODBUS_SHMEM_START_ADDR + mappingDetail->rowid, &modbusData1, currentModbusAddress - modbusRowStartAddr, dtype, rowidModbusCount);
//         }

//         if (isDoublePoint && (i % 2 == 0))
//         {
//             /* If double point and reading first point then skip and get 2nd point value then set IEC104 value */
//             modbusData0 = modbusData1;
//             continue;
//         }
//         /* Setting iec104 value */
//         spanConversation(mappingDetail, iec104CurrentObjectAddress, iec104ObjectAddressCtr, &modbusData1, &modbusData0);

//         /* Clearing modbus data old values */
//         memset(modbusData1.c, 0, sizeof(modbusData1.c));
//         memset(modbusData0.c, 0, sizeof(modbusData0.c));
//     }

//     /* Updating nt flag for current mapping string to shared memory */
//     ntData.uc = 0;
//     updateValueToShareMemory(NT_SHMEM_START_ADDR + mappingDetail->mapid, &ntData, 0, TYPE_BINARY, 1);
// }

void setUnmappedModbusAddress(char *modbusStrArr, int totalModbusStr, int *unmappedModbusAddressList, mapDetailsStruct *mappingDetailsList, int totalUnmappedModbusAddress)
{
    int modStrCtr = 0, modbusDataPoints = 0, unmappedModbusAddressCtr = 0, prevRowId = -1, modbusStartAddress = 0, modbusEndAddress = 0, currentModbusMappedAddr = -1, dtype = 0;
    char command[200] = {0}, res[5] = {0};
    FILE *fsql, *fmapSql;

    int rowid, sid, ftype, sadd, hadd, ladd, pointsLowerByte;
    printf("\n6.3\n");

    /* Iterating through all modbus string for each rowid*/
    while (modStrCtr < totalModbusStr)
    // while (*(modbusStrArr + (modStrCtr * SQLITE_RESULT_SIZE)) != '\0')
    {
        // printf("\nIn setUnmappedModbusAddress,  %d : '%s'\n", modStrCtr, (modbusStrArr + (modStrCtr * SQLITE_RESULT_SIZE)));
        sscanf((modbusStrArr + (modStrCtr * SQLITE_RESULT_SIZE)), "%d|%x|%x|%d|%x|%x|%d|%d|%d", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte, &modbusDataPoints, &dtype);

        /* Setting modbus start address and end address equal to adding total points to start address */
        sadd--;
        modbusStartAddress = sadd;

        printf("\n In setUnmappedModbusAddress, rowid : %d, start address : %d, end address : %d ", rowid, modbusStartAddress, modbusEndAddress);

        /* Getting all mapped modbus address for given rowid */
        sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT modbus_addr FROM modbus_iec104_map WHERE rowid = '%d' GROUP BY modbus_addr ORDER BY modbus_addr;\"", rowid);
        // printf("\n-----====== setUnmappedModbusAddress() command : %s", command);

        fmapSql = popen(command, "r");

        for (int i = modbusStartAddress, j = 0; j < modbusDataPoints; i++, j++)
        {
            printf("\n&& i = %d , modbusStartAddress = %d\n", i, modbusStartAddress);
            /* for 32 bit type data format skipping the next address except the start address.E.g. for start address 101 and total points 5, the 1st address will 101(it will not be incremented), 2nd will be 103,... */
            if (dtype > 3 && j != 0)
            {
                i++;
            }

            /* iterating to each mapped modbus address */
            while ((currentModbusMappedAddr < 0 || i > currentModbusMappedAddr) && fgets(res, sizeof(res), fmapSql) != NULL)
            {
                printf("\n mapped addr : %s`", res);
                sscanf(res, "%d", &currentModbusMappedAddr);
            }

            printf("\n i : %d, checkModbusaddress : %d, current mapped modbus : %d", i, unmappedModbusAddressCtr, currentModbusMappedAddr);

            /* Copying all unmapped modbus address to array which are less than currently mapped modbus address. */
            if (i != currentModbusMappedAddr)
            {
                printf("\n --if i : %d, unmapped modbus address : %d", unmappedModbusAddressCtr, i);

                *(unmappedModbusAddressList + unmappedModbusAddressCtr) = i;
                unmappedModbusAddressCtr++;
            }
        }
        memset(command, 0, sizeof(command));
        memset(res, 0, sizeof(res));

        modStrCtr++;
        currentModbusMappedAddr = -1;
    }
}

int setUnmappedModbusAddressData(unsigned char *readbuf, int rowid, int dtype, int modbusStartAddress, int totalModbusPoints, int *unmappedModbusListPtr, int unmappedModbusListCtr, int unmappedCount)
{

    printf("\n Inside setUnmappedModbusAddressData, rowid = %d, data-format = %d, modbus start address: %d, total modbus points : %d, current unmapped counter : %d, unmapped modbus count : %d", rowid, dtype, modbusStartAddress, totalModbusPoints, unmappedModbusListCtr, unmappedCount);
    int i = 0, currentModbusAddress, j = 0;
    datatypeUnion modbusData;

    for (i = unmappedModbusListCtr, j = 0; i < (unmappedModbusListCtr + unmappedCount); i++, j++)
    {

        printf("\n i = %d, unmapped modbus address %d ,", i, *(unmappedModbusListPtr + i));

        currentModbusAddress = *(unmappedModbusListPtr + i);

        /* Getting modbus data from received data . Passing bit masking 0 as it is used in case of iec104.*/
        modbusData = getModbusData(readbuf, dtype, modbusStartAddress, currentModbusAddress, 0);

        int position = dtype > 3 ? (currentModbusAddress - modbusStartAddress) / 2 : currentModbusAddress - modbusStartAddress;
        int sharedMemPoints = dtype > 3 ? (totalModbusPoints / 2) : totalModbusPoints;
        // printf("\n Position : %d : sharedMemPoints : %d\n", position, sharedMemPoints);
        updateValueToShareMemory(MODBUS_SHMEM_START_ADDR + rowid, &modbusData, position, dtype, sharedMemPoints);
    }
    // printf("\n Unmapped modbus last index : %d", unmappedModbusListCtr);
    return i;
}

datatypeUnion getModbusData(unsigned char *readbuf, int dtype, int modbusStartAddress, int currentModbusAddress, int bit_masking)
{
    int i = 0, dataByteCtr = 0;

    /* diff is the difference between the modbus start address and modbus address whose value is to be found*/
    int diff = currentModbusAddress - modbusStartAddress;
    int start, bit_no, dataByte = 0;

    printf("\n ** S.Id : %d , Data Format : %d, F.Code : %d ,To.Bytes : %d, modbusStartAddress : %d , current modbus address : %d, ModbusRespDataStart : %d ", *(readbuf + ModbusRespDataStart - 3), dtype, *(readbuf + (ModbusRespDataStart - 3 + 1)), *(readbuf + (ModbusRespDataStart - 3 + 2)), modbusStartAddress, currentModbusAddress, ModbusRespDataStart);

    datatypeUnion modbusData;

    memset(modbusData.c, '\0', sizeof(modbusData.c));
    // printf("\n Slave id : %d", readbuf + 6);
    switch (dtype)
    {
    case TYPE_BINARY: // Binary
        if (bit_masking == 1)
        {

            /* start is the index number of databyte. For Bitmasking index number will be out of 2 byte since bit masking is done on single register of 2-bytes.Here, 1 byte consists of 8 individual coil status, so dividing diff by 8 gives index position of data byte in which current bit value is present  */
            start = diff / 8;
        }
        else
        {
            /* start is the index number of databyte. ModbusRespDataStart contains the position at which data byte starts in received buffer.For coil, 1 byte consists of 8 individual coil status, so dividing diff by 8 gives index position of data byte in which current modbus address coil value is present  */
            start = ModbusRespDataStart + (diff / 8);
        }
        /* Getting remaining from difference gets actual bit position at which coil status is present */
        bit_no = diff % 8;
        dataByte = *(readbuf + start);
        modbusData.uc = dataByte >> bit_no & 1;
        printf(", start = %d, bit_no %d, databyte %x, data %d\n", start, bit_no, dataByte, modbusData.uc);
        break;

    case TYPE_SIGN_INT16: // Signed Int16
        start = ModbusRespDataStart + (diff * 2);
        for (i = 1; i >= 0; i--, start++)
        {
            modbusData.c[i] = *(readbuf + start);
        }

        break;
    case TYPE_UNSIGN_INT16: // Unsigned Int16
        start = ModbusRespDataStart + (diff * 2);
        for (i = 1; i >= 0; i--, start++)
        {
            // printf("%d \t", *(readbuf + i));
            modbusData.c[i] = *(readbuf + start);
        }
        // printf("\t TYPE UINT 16 : %d | %x %x | ", modbusData.big_data_unsigned, modbusData.c[0], modbusData.c[1]);
        break;
    case TYPE_SIGN_INT32: // Signed Int32
        /* Satec Config*/
        start = ModbusRespDataStart + (diff * 2);
        modbusData.c[1] = *(readbuf + start++);
        modbusData.c[0] = *(readbuf + start++);
        modbusData.c[3] = *(readbuf + start++);
        modbusData.c[2] = *(readbuf + start++);

        printf("\n => Signed Int32 |  diff: %d | %x %x %x %x |  %d \n", diff, modbusData.c[0], modbusData.c[1], modbusData.c[2], modbusData.c[3], modbusData.big_data_signed);

        /* Original */
        // start = ModbusRespDataStart + (diff * 2);
        // for (i = 3; i >= 0; i--, start++)
        // {
        //     // printf("%d \t", *(readbuf + i));
        //     modbusData.c[i] = *(readbuf + start);
        // }
        // printf("\n Signed Int32 |  diff: %d | %x %x %x %x |  %d \n", diff, modbusData.c[0], modbusData.c[1], modbusData.c[2], modbusData.c[3], modbusData.big_data_signed);

        break;
    case TYPE_UNSIGN_INT32: // Unsigned Int32
        /* Satec Config*/
        start = ModbusRespDataStart + (diff * 2);
        modbusData.c[1] = *(readbuf + start++);
        modbusData.c[0] = *(readbuf + start++);
        modbusData.c[3] = *(readbuf + start++);
        modbusData.c[2] = *(readbuf + start++);

        /* original */
        // start = ModbusRespDataStart + (diff * 2);
        // for (i = 3; i >= 0; i--, start++)
        // {
        //     // printf("%d \t", *(readbuf + i));
        //     modbusData.c[i] = *(readbuf + start);
        // }
        printf("\n Unsigned Int32 |  diff: %d | %x %x %x %x |  %d \n", diff, modbusData.c[0], modbusData.c[1], modbusData.c[2], modbusData.c[3], modbusData.big_data_unsigned);

        break;
    case TYPE_FLOAT: // Float
        start = ModbusRespDataStart + (diff * 2);
        for (i = 3; i >= 0; i--, start++)
        {
            // printf("%d \t", *(readbuf + i));
            modbusData.c[i] = *(readbuf + start);
        }
        printf(" \t TYPE_FLOAT diff: %d | %x %x %x %x |  %f", diff, modbusData.c[0], modbusData.c[1], modbusData.c[2], modbusData.c[3], modbusData.f);
        break;
    case TYPE_FLOAT_INVERSE: // Float Inverse Mid-Big Endian (BADC)
        start = ModbusRespDataStart + (diff * 2);
        // printf("\n Float Inverse start : %d , difference : %d \n", start, diff);
        for (i = 1; i >= 0; i--, start++)
        {
            modbusData.c[i] = *(readbuf + start);
            // printf("%x %x\t", *(readbuf + start), modbusData.c[i]);
        }
        for (i = 3; i >= 2; i--, start++)
        {
            modbusData.c[i] = *(readbuf + start);
            // printf("\n%x %x\t", *(readbuf + start), modbusData.c[i]);
        }

        printf("\t diff: %d | %x %x %x %x |  %f \n", diff, modbusData.c[0], modbusData.c[1], modbusData.c[2], modbusData.c[3], modbusData.f);
        break;
    default:
        printf("No matching data format found!\n");
        break;
    }

    return modbusData;
}

int updateValueToShareMemory(int key, datatypeUnion *val, int position, int dtype, int points)
{
    void *ptr;

    int shmid;

    printf("\n In updateValueToShareMemory, Key : %d , position : %d , points : %d , dtype : %d", key, position, points, dtype);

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

void spanConversation(mapDetailsStruct *mappingDetails, int iec104ObjectAddress, int position, datatypeUnion *mdbusData1, datatypeUnion *mdbusData0)
// void spanConversation(int iec104DataShMId, datatypeUnion *mdbusData, int position, int asdu, float b_yintercept, float slope, int dtype)
{
    int doublePointvalue = 0, points = 1;
    datatypeUnion iec104Data = modbusToIEC104ValueConversion(mdbusData1, mappingDetails->asdu, mappingDetails->modbus_data_format);

    /* If Address type is Structured then only set points */
    if (mappingDetails->address_type == 1)
    {
        points = mappingDetails->points;
    }

    if (mappingDetails->asdu >= 1 && mappingDetails->asdu <= 3) // SINGLE POINT
    {
        updateValueToShareMemory(iec104ObjectAddress, mdbusData1, position, TYPE_BINARY, points);
    }
    else if (mappingDetails->asdu >= 4 && mappingDetails->asdu <= 6) // DOUBLE POINT
    {
        /**
         * @brief Considering single point as double point
         *
         */
        if (mappingDetails->double_pt_as_single_pt == 1)
        {

            if (mdbusData1->uc == 0)
            {
                /* For single point value 0(OFF) = Double point 1 (OFF) */
                iec104Data.uc = 1;
            }
            else if (mdbusData1->uc == 1)
            {
                /* For single point value 1(ON) = Double point 2 (ON) */
                iec104Data.uc = 2;
            }
            else
            {
                iec104Data.uc = 0;
            }
        }
        else
        {

            iec104Data.uc = getDoublePointValue(mdbusData0->uc, mdbusData1->uc);
        }
        // printf("\nIn spanconversation, Double point 4/5/6 point0 Val = %d, point1 Val = %d, iec104 Val = %d\n", mdbusData0->uc, mdbusData1->uc, iec104Data.uc);
        updateValueToShareMemory(iec104ObjectAddress, &iec104Data, position, TYPE_BINARY, points);
    }
    else if (mappingDetails->asdu >= 7 && mappingDetails->asdu <= 9) // MEASURED SCALED
    {
        iec104Data.big_data_signed = (mappingDetails->slope * iec104Data.big_data_signed) + mappingDetails->b_yintercept;
        updateValueToShareMemory(iec104ObjectAddress, &iec104Data, position, TYPE_SIGN_INT16, points);
    }
    else if (mappingDetails->asdu >= 10 && mappingDetails->asdu <= 12) /// FLOAT
    {

        iec104Data.f = (mappingDetails->slope * iec104Data.f) + mappingDetails->b_yintercept;
        printf("\nIn spanconversation, original : %f, span value : %f , SPAN HEX : %x %x %x %x , slope : %f , b_yintercept : %f\n", mdbusData1->f, iec104Data.f, iec104Data.c[0], iec104Data.c[1], iec104Data.c[2], iec104Data.c[3], mappingDetails->slope, mappingDetails->b_yintercept);

        /*------------- Checking MW Response string to solve -0.05 value issue ----------------- */
        if (iec104ObjectAddress == 3018)
        {

            char logcmd[400] = {0}, data[200] = {0};

            sprintf(logcmd, "echo \"`date` : object address : %d original : %f, span value : %f , SPAN HEX : %x %x %x %x , slope : %f , b_yintercept : %f \" >> datalog.txt", iec104ObjectAddress, mdbusData1->f, iec104Data.f, iec104Data.c[0], iec104Data.c[1], iec104Data.c[2], iec104Data.c[3], mappingDetails->slope, mappingDetails->b_yintercept);

            system(logcmd);
            // printf("\n%s\n", logcmd);

            memset(data, '\0', sizeof(data));
            memset(logcmd, '\0', sizeof(logcmd));
        }
        /*------------- Checking MW Response string to solve -0.05 value issue  ends----------------- */

        updateValueToShareMemory(iec104ObjectAddress, &iec104Data, position, TYPE_FLOAT, points);
    }
    else if (mappingDetails->asdu >= 13 && mappingDetails->asdu <= 15) // MEASURED NORMALIZED POINT
    {
        iec104Data.f = (mappingDetails->slope * iec104Data.f) + mappingDetails->b_yintercept;
        updateValueToShareMemory(iec104ObjectAddress, &iec104Data, position, TYPE_FLOAT, points);
    }
}

void setUnstructuredMappingDetails(mapDetailsStruct *mappingDetail)
{
    printf("\n In setUnstructuredMappingDetails,");

    FILE *fsql;
    int i = 0, objectAddressIndex = 0, count = 0, mapid = mappingDetail->mapid, object_address, modbusPoints = mappingDetail->points;
    int bit_no, modbusAddr;

    char command[220] = {0}, res[50] = {0};
    /* If ASDU type is Double point and not to be considered as single point then assigns true else assigns false*/
    bool isDoublePoint = mappingDetail->asdu >= 4 && mappingDetail->asdu <= 6 && mappingDetail->double_pt_as_single_pt != 1;

    /* If ASDU type is double point then total rows will be 2X of points */
    if (isDoublePoint)
    {
        modbusPoints = mappingDetail->points * 2;
    }
    printf("\n In setUnstructuredMappingDetails is double point  %d , modbus points : %d ", isDoublePoint, modbusPoints);

    /* Declaring unstructured array list with size equal to points */
    mappingDetail->object_address = (int *)calloc(mappingDetail->points, sizeof(int));
    // mappingDetail->object_address = (int *)malloc(mappingDetail->points * sizeof(int));
    if (mappingDetail->bit_masking == 1)
    {
        /* If bitmasking is enabled then setting bit array list only with pointer, as modbus address is already assigned while setting modbus address.  */
        mappingDetail->bit_no = (unsigned char *)calloc(modbusPoints, sizeof(unsigned char));
        // mappingDetail->bit_no = (unsigned char *)malloc(modbusPoints * sizeof(unsigned char));
    }
    else
    {
        /* If not bitmasking then setting modbus array list with pointer */
        mappingDetail->modbus_mapping_addr_ptr = (int *)calloc(modbusPoints, sizeof(int));
        // mappingDetail->modbus_mapping_addr_ptr = (int *)malloc(modbusPoints * sizeof(int));
    }
    // int modbusAddrList[points], objectAddressList[points / 2];
    // unsigned char bitNoList[points];

    /* Getting unstructured rows of modbus to iec104 object address mapping for given mapid */
    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \'SELECT modbus_addr,IFNULL(bit_no,-1),object_address FROM modbus_iec104_map as mod_iec WHERE mod_iec.mapid = '%d' ORDER BY  mod_iec.srno;\';", mapid);
    // sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \'SELECT modbus_addr,IFNULL(bit_no,-1),object_address FROM modbus_iec104_map as mod_iec WHERE mod_iec.mapid = '%d' ORDER BY mod_iec.modbus_addr, mod_iec.object_address;\';", mapid);
    fsql = popen(command, "r");

    // printf("\n In setUnstructuredMappingDetails, sql : %s \n", command);

    /* Iterating to each row for getting mapped modbus address, its bit_no and object address */
    while (fgets(res, sizeof(res), fsql) != NULL)
    {
        modbusAddr = 0;
        bit_no = 0;
        object_address = 0;
        // printf("\n res :  %s\n", res);

        sscanf(res, "%d|%d|%d", &modbusAddr, &bit_no, &object_address);

        printf("\n modbus addr : %d , bit no : %d , object address : %d\n", modbusAddr, bit_no, object_address);

        if (mappingDetail->bit_masking == 1)
        {
            /* If bit masking available then set bit no . Setting bit no only since modbus address is same for each bit no and is already set.*/
            *(mappingDetail->bit_no + i) = bit_no;
        }
        else
        {

            *(mappingDetail->modbus_mapping_addr_ptr + i) = modbusAddr;
            // printf("\n modbus addr : %d ", *(mappingDetail->modbus_mapping_addr_ptr + i));
        }
        // sscanf(res, "%d|%d|%d", &modbusAddrList[i], &bitNoList[i], &object_address);

        // if ((isDoublePoint) && (i % 2 != 0))
        // {
        //     *(mappingDetail->object_address + objectAddressIndex) = object_address;
        //     /* Creating individual shared memory block with object address as key and length is 1 */
        //     createIEC104ShareMemAddress(object_address, 1, mappingDetail->asdu);

        // }
        /* If current mapping has ASDU of type Other than Double point OR if it is Double point then only allow for odd index(As for previous and current iteration will have same object address). */
        if (!isDoublePoint || ((isDoublePoint) && (i % 2 != 0)))
        {

            *(mappingDetail->object_address + objectAddressIndex) = object_address;
            /* Creating individual shared memory block with object address as key and length is 1 */
            createIEC104ShareMemAddress(mappingDetail->object_address[objectAddressIndex], 1, mappingDetail->asdu);
            objectAddressIndex++;
        }
        // printf("\nIn setUnstructuredMappingDetails, modbus address : %d\t, bit_no : %d\t, object address : %d\n", mappingDetail->modbus_mapping_addr_ptr[i], mappingDetail->bit_no[i], mappingDetail->object_address[i]);
        // printf("\n modbus addr : %d  \n", *(mappingDetail->modbus_mapping_addr_ptr + i));
        i++;
        memset(res, 0, sizeof(res));
    }

    // mappingDetail->object_address = objectAddressList;
    // if (mappingDetail->bit_masking == 1)
    // {
    //     /* If bitmasking is enabled then setting bit array list only with pointer, as modbus address is already assigned while setting modbus address.  */
    //     mappingDetail->bit_no = bitNoList;
    // }
    // else
    // {
    //     /* If not bitmasking then setting modbus array list with pointer */
    //     mappingDetail->modbus_mapping_addr_ptr = modbusAddrList;
    // }

    // printf("\n In setUnstructuredMappingDetails, modbus array address : %d \t Value : %d, bit_no address: %d, object array address : %d", modbusAddrList, mappingDetail->modbus_mapping_addr_ptr + 2, bitNoList, object_address);
    // fscanf(fsql, "%d", &count);
    pclose(fsql);
}

int getDoublePointValue(int point0, int point1)
{
    int doublePointValue;
    if (point1 == 0 && point0 == 0)
    {
        /*  00 = INDETERMINATE */
        doublePointValue = 0;
    }
    else if (point1 == 0 && point0 == 1)
    {
        /*  01 = OFF */
        doublePointValue = 1;
    }
    else if (point1 == 1 && point0 == 0)
    {
        /*  10 = ON */
        doublePointValue = 2;
    }
    else if (point1 == 1 && point0 == 1)
    {
        /* 11 = INDETERMINATE */
        doublePointValue = 3;
    }
    return doublePointValue;
}

datatypeUnion modbusToIEC104ValueConversion(datatypeUnion *modbusVal, int asdu, int modbusDataFormat)
{
    int iec104DataFormat;
    datatypeUnion iec104Data;
    memset(iec104Data.c, '\0', sizeof(iec104Data.c));

    if (asdu >= 7 && asdu <= 8)
    {
        /* Mesasurd scaled point requires signed int 32 bit value */

        switch (modbusDataFormat)
        {
        case TYPE_SIGN_INT16:
            iec104Data.big_data_signed = (signed int)modbusVal->short_data_signed;
            break;
        case TYPE_UNSIGN_INT16:
            iec104Data.big_data_signed = (signed int)modbusVal->short_data_unsigned;
            break;
        case TYPE_UNSIGN_INT32:
            iec104Data.big_data_signed = (signed int)modbusVal->big_data_unsigned;
            break;
        case TYPE_FLOAT:
            iec104Data.big_data_signed = (signed int)modbusVal->f;
            break;
        case TYPE_FLOAT_INVERSE:
            iec104Data.big_data_signed = (signed int)modbusVal->f;
            break;
        default:
            iec104Data.big_data_signed = modbusVal->big_data_signed;
        }
    }
    else if (asdu >= 10 && asdu <= 15)
    {
        /* Mesasurd short (float) point (10 - 12) && Mesasurd normalized point (13 - 15) both require float value*/

        switch (modbusDataFormat)
        {
        case TYPE_SIGN_INT16:
            iec104Data.f = (float)modbusVal->short_data_signed;
            break;
        case TYPE_UNSIGN_INT16:
            iec104Data.f = (float)modbusVal->short_data_unsigned;
            printf("\n Modbus to iec104 value, modbus val : %d , iec104 val : %f \n", modbusVal->short_data_unsigned, iec104Data.f);
            break;
        case TYPE_SIGN_INT32:
            iec104Data.f = (float)modbusVal->big_data_signed;
            break;
        case TYPE_UNSIGN_INT32:
            iec104Data.f = (float)modbusVal->big_data_unsigned;
            break;
        default:
            iec104Data.f = modbusVal->f;
        }
    }
    return iec104Data;
}
