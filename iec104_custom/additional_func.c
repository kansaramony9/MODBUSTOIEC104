#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>

#include "../modbusIEC104Common.h"

// #include "modbusIEC104Common.h"
#include "shared_memory.h"
#include "additional_func.h"
#include "pthread.h"
#include "string.h"
#include "stdlib.h"

int SHM_IDLIST[100];

int NT_FLAG_SHM_IDLIST[100];

int TOTAL_IEC104_MAPPINGS;

mapDetailsStruct *MAP_DETAILS_LIST_PTR;

int getIEC104ConvertionASDUType(int asduType)
{
    int iec104ConvertionASDUType = -1;
    switch (asduType)
    {
    case 1: // single point with out time tag
        printf("\n ================M_SP_NA_1  : %d===================\n", M_SP_NA_1);
        iec104ConvertionASDUType = M_SP_NA_1;
        break;

    case 2: // single point with cp56time time tag
        iec104ConvertionASDUType = M_SP_TB_1;
        break;

    case 3: // single point with cp24time time tag
        iec104ConvertionASDUType = M_SP_TA_1;
        break;

    case 4: // double point with out time tag
        iec104ConvertionASDUType = M_DP_NA_1;
        break;

    case 5: // double point with cp56time time tag
        iec104ConvertionASDUType = M_DP_TB_1;
        break;

    case 6: // double point with cp24time time tag
        iec104ConvertionASDUType = M_DP_TA_1;
        break;

    case 7: // Mesasured scaled point with out time tag
        iec104ConvertionASDUType = M_ME_NB_1;
        break;

    case 8: // Mesasured scaled point with cp56time time tag
        iec104ConvertionASDUType = M_ME_TE_1;
        break;

    case 9: // Mesasured scaled point with cp24time time tag
        iec104ConvertionASDUType = M_ME_TB_1;
        break;

    case 10: // Mesasured short (float) point with out time tag
        iec104ConvertionASDUType = M_ME_NC_1;
        break;

    case 11: // Mesasured short (float) point with cp56time time tag
        iec104ConvertionASDUType = M_ME_TF_1;
        break;

    case 12: // Mesasured short (float) point with cp24time time tag
        iec104ConvertionASDUType = M_ME_TC_1;
        break;

    case 13: // Mesasured normalized point with out time tag
        iec104ConvertionASDUType = M_ME_NA_1;
        break;

    case 14: // Mesasured normalized point with cp56time time tag
        iec104ConvertionASDUType = M_ME_TD_1;
        break;

    case 15: // Mesasured normalized point with cp24time time tag
        iec104ConvertionASDUType = M_ME_TA_1;
        break;
    default:
        iec104ConvertionASDUType = 22;
        break;
    }
    return iec104ConvertionASDUType;
}

int getCustomTypeIDFromIEC104Standard(int asduType)
{
    int iec104ConvertionASDUType = -1;
    switch (asduType)
    {
    case M_SP_NA_1: // single point with out time tag
        printf("\n ================M_SP_NA_1  : %d===================\n", M_SP_NA_1);
        iec104ConvertionASDUType = 1;
        break;

    case M_SP_TB_1: // single point with cp56time time tag
        iec104ConvertionASDUType = 2;
        break;

    case M_SP_TA_1: // single point with cp24time time tag
        iec104ConvertionASDUType = 3;
        break;

    case M_DP_NA_1: // double point with out time tag
        iec104ConvertionASDUType = 4;
        break;

    case M_DP_TB_1: // double point with cp56time time tag
        iec104ConvertionASDUType = 5;
        break;

    case M_DP_TA_1: // double point with cp24time time tag
        iec104ConvertionASDUType = 6;
        break;

    case M_ME_NB_1: // Mesasured scaled point with out time tag
        iec104ConvertionASDUType = 7;
        break;

    case M_ME_TE_1: // Mesasured scaled point with cp56time time tag
        iec104ConvertionASDUType = 8;
        break;

    case M_ME_TB_1: // Mesasured scaled point with cp24time time tag
        iec104ConvertionASDUType = 9;
        break;

    case M_ME_NC_1: // Mesasured short (float) point with out time tag
        iec104ConvertionASDUType = 10;
        break;

    case M_ME_TF_1: // Mesasured short (float) point with cp56time time tag
        iec104ConvertionASDUType = 11;
        break;

    case M_ME_TC_1: // Mesasured short (float) point with cp24time time tag
        iec104ConvertionASDUType = 12;
        break;

    case M_ME_NA_1: // Mesasured normalized point with out time tag
        iec104ConvertionASDUType = 13;
        break;

    case M_ME_TD_1: // Mesasured normalized point with cp56time time tag
        iec104ConvertionASDUType = 14;
        break;

    case M_ME_TA_1: // Mesasured normalized point with cp24time time tag
        iec104ConvertionASDUType = 15;
        break;

    case C_SC_NA_1: // Single Command
        iec104ConvertionASDUType = 20;
        break;

    case C_SC_TA_1: // Single Command with time tag CP56Time2a
        iec104ConvertionASDUType = 21;
        break;

    case C_DC_NA_1: // Double Command
        iec104ConvertionASDUType = 22;
        break;
    case C_DC_TA_1: // Double Command with time tag CP56Time2a
        iec104ConvertionASDUType = 23;
        break;

    default:
        iec104ConvertionASDUType = -1;
        break;
    }
    return iec104ConvertionASDUType;
}

int getMAXAllowedPoints(int slaveType, int addressType)
{

    int iec104Points = 0;
    /* Single Point without time tag */
    if (slaveType == 1)
    {
        /* Structured */
        if (addressType == 1)
        {
            iec104Points = 127;
        }
        else
        {
            /* Unstructured */
            iec104Points = 81;
        }
    }
    else if (slaveType == 2)
    {
        /* single point with cp56time time tag */
        if (addressType == 1)
        {
            iec104Points = 30;
        }
        else
        {
            iec104Points = 22;
        }
    }
    else if (slaveType == 3)
    {
        /*single point with cp24time time tag */
        if (addressType == 1)
        {
            iec104Points = 30;
        }
        else
        {
            iec104Points = 22;
        }
    }
    else if (slaveType == 4)
    {
        /*double point with out time tag */
        if (addressType == 1)
        {
            iec104Points = 127;
        }
        else
        {
            iec104Points = 81;
        }
    }
    else if (slaveType == 5)
    {
        /*double point with cp56time time tag */
        if (addressType == 1)
        {
            iec104Points = 30;
        }
        else
        {
            iec104Points = 22;
        }
    }
    else if (slaveType == 6)
    {
        /*double point with cp24time time tag*/
        if (addressType == 1)
        {
            iec104Points = 30;
        }
        else
        {
            iec104Points = 22;
        }
    }
    else if (slaveType == 7)
    {
        /*Mesasured scaled point with out time tag*/
        if (addressType == 1)
        {
            iec104Points = 80;
        }
        else
        {
            iec104Points = 40;
        }
    }
    else if (slaveType == 8)
    {
        /*Mesasured scaled point with cp56time time tag*/
        if (addressType == 1)
        {
            iec104Points = 24;
        }
        else
        {
            iec104Points = 18;
        }
    }
    else if (slaveType == 9)
    {
        /*Mesasured scaled point with cp24time time tag */
        if (addressType == 1)
        {
            iec104Points = 24;
        }
        else
        {
            iec104Points = 18;
        }
    }
    else if (slaveType == 10)
    {
        /*Mesasured short (float) point with out time tag*/
        if (addressType == 1)
        {
            iec104Points = 48;
        }
        else
        {
            iec104Points = 30;
        }
    }
    else if (slaveType == 11)
    {
        /*Mesasured short (float) point with cp56time time tag*/
        if (addressType == 1)
        {
            iec104Points = 20;
        }
        else
        {
            iec104Points = 16;
        }
    }
    else if (slaveType == 12)
    {
        /*Mesasured short (float) point with cp24time time tag*/
        if (addressType == 1)
        {
            iec104Points = 20;
        }
        else
        {
            iec104Points = 16;
        }
    }
    else if (slaveType == 13)
    {
        /*Mesasured normalized point with out time tag*/
        if (addressType == 1)
        {
            iec104Points = 80;
        }
        else
        {
            iec104Points = 40;
        }
    }
    else if (slaveType == 14)
    {
        /*Mesasured normalized point with cp56time time tag*/
        if (addressType == 1)
        {
            iec104Points = 24;
        }
        else
        {
            iec104Points = 18;
        }
    }
    else if (slaveType == 15)
    {
        /*Mesasured normalized point with cp24time time tag*/
        if (addressType == 1)
        {
            iec104Points = 24;
        }
        else
        {
            iec104Points = 18;
        }
    }
    return iec104Points;
}

/**
 * @brief Sets all mapped modbus address or bit no mapped
 * with respect to iec104 address in given struct.
 * This struct consists rowid, mapid and other required mapping information.
 * @param mappingDetail struct containing all mapping details whose unstructured iec14 mapping is to be set
 */
void setUnstructuredMappingDetails(mapDetailsStruct *mappingDetail)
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

void setSHMIdList()
{
    FILE *fp;
    char dataBuf[150] = {0};

    int mapid, masdu, objadd, points, grp, period, rowid, i = 0;
    int key;

    fp = fopen("/www/pages/iec104/data_text/iec104string.txt", "r");
    if (fp == NULL)
    {
        printf("data fetching is not done..\n");
        fclose(fp);
        // pclose(fintero1);
    }
    else
    {
        while (fgets(dataBuf, sizeof(dataBuf), fp) != 0)
        {
            sscanf(dataBuf, "%d|%d|%d|%d|%d|%d", &mapid, &masdu, &objadd, &points, &grp, &period);
            key = objadd;
            if (masdu >= 1 && masdu <= 6)
            {
                SHM_IDLIST[i] = shmget(key, sizeof(unsigned char) * points, 0666 | IPC_EXCL);
            }
            else
            {
                SHM_IDLIST[i] = shmget(key, 4 * points, 0666 | IPC_EXCL);
            }

            NT_FLAG_SHM_IDLIST[i] = shmget(NT_SHMEM_START_ADDR + mapid, sizeof(signed short int) * 5, 0666 | IPC_EXCL);
        }
    }
}

bool isCommonASDUAvailable(CS101_ASDU asdu)
{
    uint16_t requestedCommonASDU = CS101_ASDU_getCA(asdu);
    uint_fast16_t mapDetailCtr = 0;
    mapDetailsStruct mappingDetail;

    /* If common asdu received from IEC104 master is not in range of 1-65534 then return. For global Common ASDU 65535 also return false*/
    if (requestedCommonASDU < 1 || requestedCommonASDU > 65534)
    {
        return false;
    }

    for (mapDetailCtr = 0; mapDetailCtr < TOTAL_IEC104_MAPPINGS; mapDetailCtr++)
    {
        /* Getting mapping details reference */
        mappingDetail = *(MAP_DETAILS_LIST_PTR + mapDetailCtr);

        /* Searching for matching common asdu with request common asdu. If found then return true*/
        if (mappingDetail.common_asdu == requestedCommonASDU)
        {
            return true;
        }
    }
    return false;
}

bool searchAndSetObjectAddressVal(CS101_ASDU asdu)
{

    FILE *fsql;
    char command[500] = {0}, res1[20] = {0};

    int mapid = -1, mappedObjectAddress = -1, mappedASDUType = -1, mappedPoints = -1, mappedAddressType = -1, mappedCommonASDU = -1, ntValue = -1;
    int requestedOjectAddress = InformationObject_getObjectAddress(CS101_ASDU_getElement(asdu, 0));
    uint16_t requestedCommonASDU = CS101_ASDU_getCA(asdu);
    InformationObject io;
    QualityDescriptor qualityDesc = IEC60870_QUALITY_NON_TOPICAL;

    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT map.mapid, CASE WHEN mod_iec.mapid IS NULL THEN map.object_address ELSE mod_iec.object_address END, map.slave_type, map.points, map.common_asdu, map.address_type FROM map INNER JOIN modbus_iec104_map as mod_iec ON mod_iec.mapid = map.mapid AND mod_iec.mapid = (SELECT mapid FROM modbus_iec104_map WHERE object_address=%d) GROUP BY map.mapid HAVING MIN(mod_iec.object_address) OR MIN(map.object_address) ORDER BY map.address_type DESC,map.slave_type\"", requestedOjectAddress);

    printf("\n sql cmd : %s", command);
    fsql = popen(command, "r");

    if (fgets(res1, sizeof(res1), fsql) != NULL)
    {
        /* Clearing previously added all information object to send new information object otherwise error will be thrown, since only 1 asdu is expected.*/
        CS101_ASDU_removeAllElements(asdu);

        printf("\nIn searchAndSetObjectAddressVal, sql res = %s\n", res1);
        sscanf(res1, "%d|%d|%d|%d|%d|%d", &mapid, &mappedObjectAddress, &mappedASDUType, &mappedPoints, &mappedCommonASDU, &mappedAddressType);
        pclose(fsql);
        printf("\nIn searchAndSetObjectAddressVal, mapid = %d, obj addre : %d, asdu type : %d, points : %d, common asdu = %d, address type : %d, requestedOjectAddress : %d\n", mapid, mappedObjectAddress, mappedASDUType, mappedPoints, mappedAddressType, mappedCommonASDU, requestedOjectAddress);

        if (requestedCommonASDU != mappedCommonASDU)
        {
            return false;
        }

        printf("\n 1 \n");
        /* Reading NT Value for given mapid */
        ntValue = readNTFlag(mapid);

        // printf("\n 1.1 %d", ntValue);

        /* Setting Quality descriptor as per NT value received */
        if (ntValue == 0)
        {
            qualityDesc = IEC60870_QUALITY_GOOD;
        }
        else
        {
            qualityDesc = IEC60870_QUALITY_NON_TOPICAL;
        }

        if (mappedAddressType == 1)
        {
            printf("\n In searchAndSetObjectAddressVal, structured , position : %d \n", requestedOjectAddress - mappedObjectAddress);

            io = getMappedInformationObject(mappedObjectAddress, requestedOjectAddress - mappedObjectAddress, mappedPoints, requestedOjectAddress, mappedASDUType, qualityDesc, mappedAddressType);
        }
        else
        {
            io = getMappedInformationObject(requestedOjectAddress, 0, 1, requestedOjectAddress, mappedASDUType, qualityDesc, mappedAddressType);
        }

        CS101_ASDU_addInformationObject(asdu, io);

        printf("\n In searchAndSetObjectAddressVal, user asdu type : %d , iec104 asdu type : %d \n", mappedASDUType, getIEC104ConvertionASDUType(mappedASDUType));
        /* Setting type identification to Inform IEC104 Master about the type of data */
        CS101_ASDU_setTypeID(asdu, getIEC104ConvertionASDUType(mappedASDUType));

        return true;
    }
    pclose(fsql);

    memset(command, '\0', sizeof(command));
    memset(res1, '\0', sizeof(res1));

    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT mapid,object_address,slave_type,map.points,common_asdu,address_type FROM map WHERE object_address = %d \"", requestedOjectAddress);

    printf("\n sql cmd 111: %s", command);
    fsql = popen(command, "r");

    if (fgets(res1, sizeof(res1), fsql) != NULL)
    {
        /* Clearing previously added all information object to send new information object otherwise error will be thrown, since only 1 asdu is expected.*/
        CS101_ASDU_removeAllElements(asdu);

        printf("\nIn searchAndSetObjectAddressVal, sql res = %s\n", res1);
        sscanf(res1, "%d|%d|%d|%d|%d|%d", &mapid, &mappedObjectAddress, &mappedASDUType, &mappedPoints, &mappedCommonASDU, &mappedAddressType);
        pclose(fsql);
        printf("\nIn searchAndSetObjectAddressVal, mapid = %d, obj addre : %d, asdu type : %d, points : %d, common asdu = %d, address type : %d, requestedOjectAddress : %d\n", mapid, mappedObjectAddress, mappedASDUType, mappedPoints, mappedAddressType, mappedCommonASDU, requestedOjectAddress);

        if (requestedCommonASDU != mappedCommonASDU)
        {
            return false;
        }

        printf("\n 1 \n");
        /* Reading NT Value for given mapid */
        ntValue = readNTFlag(mapid);

        // printf("\n 1.1 %d", ntValue);

        /* Setting Quality descriptor as per NT value received */
        if (ntValue == 0)
        {
            qualityDesc = IEC60870_QUALITY_GOOD;
        }
        else
        {
            qualityDesc = IEC60870_QUALITY_NON_TOPICAL;
        }

        if (mappedAddressType == 1)
        {
            io = getMappedInformationObject(mappedObjectAddress, requestedOjectAddress - mappedObjectAddress, mappedPoints, requestedOjectAddress, mappedASDUType, qualityDesc, mappedAddressType);
        }
        else
        {
            io = getMappedInformationObject(requestedOjectAddress, 0, 1, requestedOjectAddress, mappedASDUType, qualityDesc, mappedAddressType);
        }

        CS101_ASDU_addInformationObject(asdu, io);

        printf("\n In searchAndSetObjectAddressVal, user asdu type : %d , iec104 asdu type : %d \n", mappedASDUType, getIEC104ConvertionASDUType(mappedASDUType));
        /* Setting type identification to Inform IEC104 Master about the type of data */
        CS101_ASDU_setTypeID(asdu, getIEC104ConvertionASDUType(mappedASDUType));

        return true;
    }

    pclose(fsql);

    return false;
}

bool isDatetimeSetToNew(CP56Time2a newTime)
{
    char cmd[200] = {0};
    FILE *fsql;
    int minutes = 0;
    // sprintf(cmd, "echo $((($(date \"+%%s\") - $(date -d \"20%02i-%02i-%02i %02i:%02i:%02i\" \"+%%s\"))/60))", CP56Time2a_getYear(newTime), CP56Time2a_getMonth(newTime), CP56Time2a_getDayOfMonth(newTime), 07, 34, 45);
    sprintf(cmd, "echo $((($(date \"+%%s\") - $(date -d \"20%02i-%02i-%02i %02i:%02i:%02i\" \"+%%s\"))/60))", CP56Time2a_getYear(newTime), CP56Time2a_getMonth(newTime), CP56Time2a_getDayOfMonth(newTime), CP56Time2a_getHour(newTime), CP56Time2a_getMinute(newTime), CP56Time2a_getSecond(newTime));

    // printf("\n In isDatetimeSetToNew cmd : \n%s \n", cmd);

    fsql = popen(cmd, "r");
    fscanf(fsql, "%d", &minutes);
    pclose(fsql);

    // printf("\n minutes diff : %d\n", minutes);
    if (minutes == 0)
    {
        return true;
    }
    return false;
}

bool getNTPStatus()
{
    FILE *fsql;
    char status[50];

    fsql = popen("timedatectl | grep \"NTP service\" | xargs", "r");
    fscanf(fsql, "%50[^|]|", status);
    pclose(fsql);

    printf("\n NTP Status : %s \n", status);

    if (strstr(status, "inactive") != NULL)
    {
        return false;
    }
    return true;
}

/**
 * @brief Get the Total mapping string present
 *
 * @return int
 */
int getTotalIEC104Str()
{

    FILE *fsql;
    int count = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) FROM map\';", "r");
    fscanf(fsql, "%d", &count);
    fclose(fsql);
    printf("Total 104 string : %d \n", count);
    return count;
}

/**
 * @brief Get the Total 104 tags present
 *
 * @return int
 */
int getTotal104Tags()
{
    FILE *fsql;
    int count = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select SUM(points) FROM map\';", "r");
    fscanf(fsql, "%d", &count);
    fclose(fsql);
    printf("Total 104 tags : %d \n", count);
    return count;
}

void print1(void *ptr)
{
    int i = 0;
    printf("\nInside print1\n");
    // printf("%s\n", *((char *)ptr));
    // for (int i = 0; *((char *)ptr + (i * 50)) != '\0'; i++)

    for (i = 0; i < TOTAL_IEC104_MAPPINGS; i++)
    {
        mapDetailsStruct mappingDetail = *(MAP_DETAILS_LIST_PTR + i);
        printf("\ni= %d \t mapid = %d , object address : %d , percentage of change : %f \n", i, mappingDetail.mapid, mappingDetail.object_address, mappingDetail.percentage_of_Change);
        // printf("\ni= %d \t mapid = %d , object address : %d , percentage of change : %f \n", i, ((mapDetailsStruct *)ptr + i)->mapid, ((mapDetailsStruct *)ptr + i)->object_address, ((mapDetailsStruct *)ptr + i)->percentage_of_Change);
        // printf("\ni= %d \t val = %s\n", i, (char *)ptr + (i * 50));
    }
}

InformationObject getMappedInformationObject(uint_fast16_t objAddrKey, uint_fast16_t position, uint_fast16_t points, uint_fast16_t attachInfoObjectAddr, uint_fast16_t asdu, QualityDescriptor qualityDesc, uint_fast16_t addressType)
{
    /* If Address type is Structured i.e. 1 then only set points. Since for address type Unstructured, there are individual memory blocks. */
    uint_fast16_t sharedMemPoints = addressType == 1 ? points : 1;

    /* If Address type is Structured i.e. 1 then only set position. Since for address type Unstructured, there are individual memory blocks for each information object address and index starts from 0 so assigning 0. */
    position = addressType == 1 ? position : 0;
    InformationObject io;
    struct sCP56Time2a newTime;
    struct sCP24Time2a newTime1;

    CP56Time2a_createFromMsTimestamp(&newTime, Hal_getTimeInMs());

    /* CP56 Time tag calculation */
    newTime.encodedValue[2] = newTime.encodedValue[2] + 30;
    if (newTime.encodedValue[2] >= 60)
    {
        newTime.encodedValue[2] = newTime.encodedValue[2] - 60;
        newTime.encodedValue[3] = newTime.encodedValue[3] + 1;
    }
    newTime.encodedValue[3] = newTime.encodedValue[3] + 5;
    if (newTime.encodedValue[3] >= 24)
    {
        newTime.encodedValue[3] = newTime.encodedValue[3] - 24;
        newTime.encodedValue[4] = newTime.encodedValue[4] + 1;
    }

    /* CP24 Time tag calculation */
    newTime1.encodedValue[0] = newTime.encodedValue[0];
    newTime1.encodedValue[1] = newTime.encodedValue[1];
    newTime1.encodedValue[2] = newTime.encodedValue[2];

    printf("\n In getMappedInformationObject, asdu : %d, key : %d, position : %d, points : %d, actual object addr : %d\n", asdu, objAddrKey, position, points, attachInfoObjectAddr);

    datatypeUnion iec104Data = getValueFromShareMemory(objAddrKey, position, asdu, sharedMemPoints);

    switch (asdu)
    {
    case 1: // single point with out time tag
        io = (InformationObject)SinglePointInformation_create(NULL, attachInfoObjectAddr, iec104Data.uc, qualityDesc);

        // printf("\n Single Command QU %d for address : %d\n", SinglePointInformation_getQuality((SinglePointInformation)io), attachInfoObjectAddr);
        break;

    case 2: // single point with cp56time time tag
        io = (InformationObject)SinglePointWithCP56Time2a_create(NULL, attachInfoObjectAddr, iec104Data.uc, qualityDesc, &newTime);

        break;

    case 3: // single point with cp24time time tag
        io = (InformationObject)SinglePointWithCP24Time2a_create(NULL, attachInfoObjectAddr, iec104Data.uc, qualityDesc, &newTime1);
        break;

    case 4: // double point with out time tag
        // printf("\n In interrogation, double point with out time tag addr = %d , value = %d", attachInfoObjectAddr, iec104Data.uc);
        io = (InformationObject)DoublePointInformation_create(NULL, attachInfoObjectAddr, iec104Data.uc, qualityDesc);
        // printf("\n Double Command QU %d for address : %d\n", DoublePointInformation_getQuality((DoublePointInformation)io), attachInfoObjectAddr);

        break;

    case 5: // double point with cp56time time tag
        io = (InformationObject)DoublePointWithCP56Time2a_create(NULL, attachInfoObjectAddr, iec104Data.uc, qualityDesc, &newTime);
        break;

    case 6: // double point with cp24time time tag
        io = (InformationObject)DoublePointWithCP24Time2a_create(NULL, attachInfoObjectAddr, iec104Data.uc, qualityDesc, &newTime1);
        break;

    case 7: // Mesasured scaled point with out time tag
        io = (InformationObject)MeasuredValueScaled_create(NULL, attachInfoObjectAddr, iec104Data.big_data_signed, qualityDesc);
        break;

    case 8: // Mesasured scaled point with cp56time time tag
        io = (InformationObject)MeasuredValueScaledWithCP56Time2a_create(NULL, attachInfoObjectAddr, iec104Data.big_data_signed, qualityDesc, &newTime);
        break;

    case 9: // Mesasured scaled point with cp24time time tag
        io = (InformationObject)MeasuredValueScaledWithCP24Time2a_create(NULL, attachInfoObjectAddr, iec104Data.big_data_signed, qualityDesc, &newTime1);
        break;

    case 10: // Mesasured short (float) point with out time tag
        // printf("\t Value : %f", iec104Data.f);
        io = (InformationObject)MeasuredValueShort_create(NULL, attachInfoObjectAddr, iec104Data.f, qualityDesc);
        break;

    case 11: // Mesasured short (float) point with cp56time time tag
        io = (InformationObject)MeasuredValueShortWithCP56Time2a_create(NULL, attachInfoObjectAddr, iec104Data.f, qualityDesc, &newTime);
        break;

    case 12: // Mesasured short (float) point with cp24time time tag
        io = (InformationObject)MeasuredValueShortWithCP24Time2a_create(NULL, attachInfoObjectAddr, iec104Data.f, qualityDesc, &newTime1);
        break;

    case 13: // Mesasured normalized point with out time tag
        io = (InformationObject)MeasuredValueNormalized_create(NULL, attachInfoObjectAddr, iec104Data.f, qualityDesc);
        break;

    case 14: // Mesasured normalized point with cp56time time tag
        io = (InformationObject)MeasuredValueNormalizedWithCP56Time2a_create(NULL, attachInfoObjectAddr, iec104Data.f, qualityDesc, &newTime);
        break;

    case 15: // Mesasured normalized point with cp24time time tag
        io = (InformationObject)MeasuredValueNormalizedWithCP24Time2a_create(NULL, attachInfoObjectAddr, iec104Data.f, qualityDesc, &newTime1);

    default:

        break;
    }
    return io;
}
