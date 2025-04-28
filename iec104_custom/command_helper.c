#include "command_helper.h"
#include "do_operate.h"

cmdMapDetails *MAP_CMD_DETAILS_LIST_PTR;
int TOTAL_IEC104_COMMAND_MAPPINGS;
int SELECT_TIMEOUT; // in ms

void setCommandMappingDetails()
{
    printf("\nIn set Command mapping details\n");
    char res[100] = {0};

    unsigned int i = 0, mapid = -1;

    TOTAL_IEC104_COMMAND_MAPPINGS = getTotalCommandsMapped();

    MAP_CMD_DETAILS_LIST_PTR = (cmdMapDetails *)malloc(TOTAL_IEC104_COMMAND_MAPPINGS * sizeof(cmdMapDetails));
    // MAP_CMD_DETAILS_LIST_PTR = (cmdMapDetails *)malloc(TOTAL_IEC104_COMMAND_MAPPINGS * sizeof(cmdMapDetails));
    FILE *fsql;

    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'SELECT operate_p2,operate_p1,ip,device,mapid,slave_type,object_address,common_asdu,short_pulse,long_pulse,select_before_execute FROM map_for_command;\';", "r");
    // fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'SELECT mapid,slave_type,object_address,common_asdu,short_pulse,long_pulse,select_before_execute,device,operate_p1,operate_p2,ip FROM map_for_command;\';", "r");

    while (fgets(res, sizeof(res), fsql) != NULL)
    {
        printf("\n res = %s", res);
        sscanf(res, "%10[^|]|%10[^|]|%20[^|]|%10[^|]|%d|%d|%d|%d|%d|%d|%d", ((MAP_CMD_DETAILS_LIST_PTR + i)->operate_p2), ((MAP_CMD_DETAILS_LIST_PTR + i)->operate_p1), ((MAP_CMD_DETAILS_LIST_PTR + i)->ip), ((MAP_CMD_DETAILS_LIST_PTR + i)->device), &mapid, &((MAP_CMD_DETAILS_LIST_PTR + i)->asdu), &((MAP_CMD_DETAILS_LIST_PTR + i)->object_address), &((MAP_CMD_DETAILS_LIST_PTR + i)->common_asdu), &((MAP_CMD_DETAILS_LIST_PTR + i)->short_pulse), &((MAP_CMD_DETAILS_LIST_PTR + i)->long_pulse), &((MAP_CMD_DETAILS_LIST_PTR + i)->select_before_execute));

        printf("\r\n  operate p2 : %s, p1 : %s, ip : %s, device : %s, mapid : %d, asdu : %d, object_address = %d, common_asdu = %d, short_pulse = %d, long_pulse = %d, select-before-operate = %d", ((MAP_CMD_DETAILS_LIST_PTR + i)->operate_p2), ((MAP_CMD_DETAILS_LIST_PTR + i)->operate_p1), ((MAP_CMD_DETAILS_LIST_PTR + i)->ip), ((MAP_CMD_DETAILS_LIST_PTR + i)->device), mapid, ((MAP_CMD_DETAILS_LIST_PTR + i)->asdu), (MAP_CMD_DETAILS_LIST_PTR + i)->object_address, (MAP_CMD_DETAILS_LIST_PTR + i)->common_asdu, (MAP_CMD_DETAILS_LIST_PTR + i)->short_pulse, (MAP_CMD_DETAILS_LIST_PTR + i)->long_pulse, (MAP_CMD_DETAILS_LIST_PTR + i)->select_before_execute);
        // sscanf(res, "%d|%d|%d|%d|%d|%d|%d|%20[^|]|%10[^|]|%10[^|]|%20[^|]", &mapid, &((MAP_CMD_DETAILS_LIST_PTR + i)->asdu), &((MAP_CMD_DETAILS_LIST_PTR + i)->object_address), &((MAP_CMD_DETAILS_LIST_PTR + i)->common_asdu), &((MAP_CMD_DETAILS_LIST_PTR + i)->short_pulse), &((MAP_CMD_DETAILS_LIST_PTR + i)->long_pulse), &((MAP_CMD_DETAILS_LIST_PTR + i)->select_before_execute), ((MAP_CMD_DETAILS_LIST_PTR + i)->device), ((MAP_CMD_DETAILS_LIST_PTR + i)->operate_p1), ((MAP_CMD_DETAILS_LIST_PTR + i)->operate_p2), ((MAP_CMD_DETAILS_LIST_PTR + i)->ip));

        (MAP_CMD_DETAILS_LIST_PTR + i)->mapid = mapid;
        (MAP_CMD_DETAILS_LIST_PTR + i)->isSelectReceived = false;
        ((MAP_CMD_DETAILS_LIST_PTR + i)->select_received_time).tv_usec = 0;
        ((MAP_CMD_DETAILS_LIST_PTR + i)->select_received_time).tv_sec = 0;

        // printf("\ni=%d, mapid = %d , slave_type = %d , device = %s, ip = %s, object_address = %d, common_asdu = %d, short_pulse = %d, long_pulse = %d, select-before-operate = %d, operate_p1 = %s, operate_p2 = %s", i, (MAP_CMD_DETAILS_LIST_PTR + i)->mapid, (MAP_CMD_DETAILS_LIST_PTR + i)->asdu, (MAP_CMD_DETAILS_LIST_PTR + i)->device, (MAP_CMD_DETAILS_LIST_PTR + i)->ip, (MAP_CMD_DETAILS_LIST_PTR + i)->object_address, (MAP_CMD_DETAILS_LIST_PTR + i)->common_asdu, (MAP_CMD_DETAILS_LIST_PTR + i)->short_pulse, (MAP_CMD_DETAILS_LIST_PTR + i)->long_pulse, (MAP_CMD_DETAILS_LIST_PTR + i)->select_before_execute, ((MAP_CMD_DETAILS_LIST_PTR + i)->operate_p1), ((MAP_CMD_DETAILS_LIST_PTR + i)->operate_p2));

        i++;
        mapid = -1;
    }
    pclose(fsql);
}

/**
 * @brief Get the Total command mapping string present
 *
 * @return int
 */
int getTotalCommandsMapped()
{
    FILE *fsql;
    int count = 0;
    fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) FROM map_for_command\';", "r");
    fscanf(fsql, "%d", &count);
    fclose(fsql);
    printf("Total IEC104 Commands mapped string : %d \n", count);
    return count;
}

bool isCmdCommonASDUAvailable(CS101_ASDU asdu)
{
    uint16_t requestedCommonASDU = CS101_ASDU_getCA(asdu);
    uint_fast16_t mapDetailCtr = 0;
    cmdMapDetails mappingDetail;

    /* If common asdu received from IEC104 master is not in range of 1-65534 then return. For global Common ASDU 65535 also return false*/
    if (requestedCommonASDU < 1 || requestedCommonASDU > 65534)
    {
        return false;
    }

    printf("\r\n In isCmdCommonASDUAvailable(), ===> \r\n");
    for (mapDetailCtr = 0; mapDetailCtr < TOTAL_IEC104_COMMAND_MAPPINGS; mapDetailCtr++)
    {
        /* Getting mapping details reference */
        mappingDetail = *(MAP_CMD_DETAILS_LIST_PTR + mapDetailCtr);

        printf("\r\n Checking %d :  mapid : %d, device : %s, casdu : %d, ioa : %d, ip : %s", mapDetailCtr, mappingDetail.mapid, mappingDetail.device, mappingDetail.common_asdu, mappingDetail.object_address, mappingDetail.ip);
        /* Searching for matching common asdu with request common asdu. If found then return true*/
        if (mappingDetail.common_asdu == requestedCommonASDU)
        {
            printf("\r\n Matching CASDU Found ");
            return true;
        }

        sleep(1);
    }
    printf("\r\n Matching CASDU not Found! ");
    return false;
}

bool isCommandObjectAddressAvailable(unsigned int searchObjectAddress, int requestedASDUType)
{
    int i = 0;

    for (i = 0; i < TOTAL_IEC104_COMMAND_MAPPINGS; i++)
    {
        cmdMapDetails mappingDetails = *(MAP_CMD_DETAILS_LIST_PTR + i);

        if (mappingDetails.object_address == searchObjectAddress && mappingDetails.asdu == requestedASDUType)
        {
            return true;
        }
    }
    return false;
}

int getCommandObjectAddressIndex(unsigned int searchObjectAddress, int requestedASDUType)
{
    int i = 0;

    for (i = 0; i < TOTAL_IEC104_COMMAND_MAPPINGS; i++)
    {
        cmdMapDetails mappingDetails = *(MAP_CMD_DETAILS_LIST_PTR + i);

        if (mappingDetails.object_address == searchObjectAddress && mappingDetails.asdu == requestedASDUType)
        {
            printf("\n FOUND !");
            return i;
        }
    }
    return -1;
}

bool isObjectAddressSelectBeforeOperate(int index)
{
    return (MAP_CMD_DETAILS_LIST_PTR + index)->select_before_execute;
}

void setObjectAddressSelectOperationReceivedTime(int index)
{

    gettimeofday(&(MAP_CMD_DETAILS_LIST_PTR + index)->select_received_time, NULL);
    // clock_gettime(CLOCK_REALTIME, &(MAP_CMD_DETAILS_LIST_PTR + index)->select_received_time);

    (MAP_CMD_DETAILS_LIST_PTR + index)->isSelectReceived = true;
}

bool isObjectAddressSelectReceived(int index)
{
    return (MAP_CMD_DETAILS_LIST_PTR + index)->isSelectReceived;
}

bool isObjectAddressSelectTimeoutExceeded(int index)
{
    struct timeval currentTime;
    cmdMapDetails mappingDetail = *(MAP_CMD_DETAILS_LIST_PTR + index);
    int diff;
    if (!isObjectAddressSelectBeforeOperate(index) && !isObjectAddressSelectReceived(index))
    {
        return true;
    }

    // clock_gettime(CLOCK_REALTIME, &currentTime);
    gettimeofday(&currentTime, NULL);

    /* Calculating difference of received with current time and converting to milliseconds*/
    diff = (currentTime.tv_sec - mappingDetail.select_received_time.tv_sec) * 1000000 + currentTime.tv_usec - mappingDetail.select_received_time.tv_usec;

    // diff = currentTime.tv_nsec - ((MAP_CMD_DETAILS_LIST_PTR + index)->select_received_time).tv_nsec;

    // printf("\n Current seconds : %d , prvous seconds : %d , diff : %d , SELECT_TIMEOUT : %d", currentTime.tv_sec, ((MAP_CMD_DETAILS_LIST_PTR + index)->select_received_time).tv_sec, diff * 1000 * 1000, SELECT_TIMEOUT);

    if (diff > SELECT_TIMEOUT * 1000)
    {
        return true;
    }

    return false;
}

void resetObjectAddressSelectOperation(int index)
{
    (MAP_CMD_DETAILS_LIST_PTR + index)->select_received_time.tv_usec = 0;
    (MAP_CMD_DETAILS_LIST_PTR + index)->select_received_time.tv_sec = 0;
    (MAP_CMD_DETAILS_LIST_PTR + index)->isSelectReceived = false;
}

void executeObjectAddressSingleCommand(int index, int qu, int value)
{
    cmdMapDetails mappingDetail = *(MAP_CMD_DETAILS_LIST_PTR + index);
    printf("\n 2.1 : %s , qu = %d , value = %d", mappingDetail.device, qu, value);
    // // if (strstr(mappingDetail.device, "DO-"))
    // // {
    //     /* Digital Output Execute Command*/
    //     printf("\n In executeObjectAddressCommand DO found!");
    //     if (qu == 1)
    //     {
    //         /* SHORT PULSE */
    //         printf("\n2.2");
    //         // toggleSingleDO(mappingDetail.device, qu, mappingDetail.short_pulse, value);
    //         toggleSingleDO_HTTPCall(atoi(mappingDetail.operate_p1), qu, mappingDetail.short_pulse, value, mappingDetail.ip);
    //     }
    //     else if (qu == 2)
    //     {
    //         /* LONG PULSE */
    //         printf("\n2.3");
    //         // toggleSingleDO(mappingDetail.device, qu, mappingDetail.long_pulse, value);
    //         toggleSingleDO_HTTPCall(atoi(mappingDetail.operate_p1), qu, mappingDetail.short_pulse, value, mappingDetail.ip);
    //     }
    //     else if (qu == 3)
    //     {
    //         printf("\n2.4");
    //         /* PERSISTENT */
    //         // toggleSingleDO(mappingDetail.device, qu, 0, value);
    //         toggleSingleDO_HTTPCall(atoi(mappingDetail.operate_p1), qu, mappingDetail.short_pulse, value, mappingDetail.ip);
    //     }
    //     else
    //     {
    //         printf("\n2.5");
    //         /* UNSPECIFIED */
    //         // toggleDO(mappingDetail.device,qu,0,value);
    //     }
    // }
    // else
    if (isNumber(mappingDetail.operate_p1))
    {
        /* Modbus Execute Command*/
        printf("\n In executeObjectAddressCommand DO found!");
        if (qu == 1)
        {
            /* SHORT PULSE */
            printf("\n2.2");
            // toggleSingleDO(mappingDetail.device, qu, mappingDetail.short_pulse, value);
            toggleSingleDO_HTTPCall(atoi(mappingDetail.operate_p1), qu, mappingDetail.short_pulse, value, mappingDetail.ip);
        }
        else if (qu == 2)
        {
            /* LONG PULSE */
            printf("\n2.3");
            // toggleSingleDO(mappingDetail.device, qu, mappingDetail.long_pulse, value);
            toggleSingleDO_HTTPCall(atoi(mappingDetail.operate_p1), qu, mappingDetail.short_pulse, value, mappingDetail.ip);
        }
        else if (qu == 3)
        {
            printf("\n2.4");
            /* PERSISTENT */
            // toggleSingleDO(mappingDetail.device, qu, 0, value);
            toggleSingleDO_HTTPCall(atoi(mappingDetail.operate_p1), qu, mappingDetail.short_pulse, value, mappingDetail.ip);
        }
        else
        {
            printf("\n2.5");
            /* UNSPECIFIED */
            // toggleDO(mappingDetail.device,qu,0,value);
        }
    }
}

void executeObjectAddressDoubleCommand(int index, int qu, int value)
{
    cmdMapDetails mappingDetail = *(MAP_CMD_DETAILS_LIST_PTR + index);
    printf("\n 3.1 : %s , qu = %d , value = %d", mappingDetail.device, qu, value);
    // if (strstr(mappingDetail.device, "DO-"))
    // {
    //     /* Digital Output Execute Command*/
    //     printf("\n In executeObjectAddressCommand DO found!");
    //     if (qu == 1)
    //     {
    //         /* SHORT PULSE */
    //         printf("\n2.2");
    //         toggleDoubleDO(mappingDetail.object_address, qu, mappingDetail.short_pulse, value);
    //     }
    //     else if (qu == 2)
    //     {
    //         /* LONG PULSE */
    //         printf("\n2.3");
    //         toggleDoubleDO(mappingDetail.object_address, qu, mappingDetail.long_pulse, value);
    //     }
    //     else if (qu == 3)
    //     {
    //         printf("\n2.4");
    //         /* PERSISTENT */
    //         toggleDoubleDO(mappingDetail.object_address, qu, 0, value);
    //     }
    //     else
    //     {
    //         printf("\n2.5");
    //         /* UNSPECIFIED */
    //         // toggleDO(mappingDetail.device,qu,0,value);
    //     }
    // }
    // else if (isNumber(mappingDetail.device))
    // {
    //     /* Modbus Execute Command*/
    // }

    if (isNumber(mappingDetail.operate_p1))
    {
        /* Modbus Execute Command*/
        printf("\n In executeObjectAddressCommand DO found!");
        if (qu == 1)
        {
            /* SHORT PULSE */
            printf("\n2.2");
            // toggleSingleDO(mappingDetail.device, qu, mappingDetail.short_pulse, value);
            /* For ON command operate_p1 is used and OFF command operate_p2 */
            toggleDoubleDO_HTTPCall(atoi(mappingDetail.operate_p1), atoi(mappingDetail.operate_p2), qu, mappingDetail.short_pulse, value, mappingDetail.ip);
        }
        else if (qu == 2)
        {
            /* LONG PULSE */
            printf("\n2.3");
            // toggleSingleDO(mappingDetail.device, qu, mappingDetail.long_pulse, value);
            /* For ON command operate_p1 is used and OFF command operate_p2 */
            toggleDoubleDO_HTTPCall(atoi(mappingDetail.operate_p1), atoi(mappingDetail.operate_p2), qu, mappingDetail.short_pulse, value, mappingDetail.ip);
        }
        else if (qu == 3)
        {
            printf("\n2.4");
            /* PERSISTENT */
            // toggleSingleDO(mappingDetail.device, qu, 0, value);
            /* For ON command operate_p1 is used and OFF command operate_p2 */
            toggleDoubleDO_HTTPCall(atoi(mappingDetail.operate_p1), atoi(mappingDetail.operate_p2), qu, mappingDetail.short_pulse, value, mappingDetail.ip);
        }
        else
        {
            printf("\n2.5");
            /* UNSPECIFIED */
            // toggleDO(mappingDetail.device,qu,0,value);
        }
    }
}

/* HELPER FUNCTIONS */
bool isNumber(char *str)
{
    bool isNumber = false;
    for (int i = 0; i < strlen(str); i++)
    {
        if (isdigit(str[i]))
        {
            printf("\n IT IS DIGIT\n");
            isNumber = true;
        }
        else
        {
            isNumber = false;
            printf("\n IT IS NOT a DIGIT\n");
        }
    }

    return isNumber;
}

/* -------------------------- TESTING ------------------------------- */
void test()
{
    int t = getCommandObjectAddressIndex(3020, 20);

    if (t != -1)
    {
        printf("\n ====== %d %d\n", (MAP_CMD_DETAILS_LIST_PTR + t)->object_address, isObjectAddressSelectBeforeOperate(t));

        setObjectAddressSelectOperationReceivedTime(t);

        usleep(2900 * 1000);

        if (isObjectAddressSelectBeforeOperate(t) && isObjectAddressSelectTimeoutExceeded(t))
        {
            printf("\n Timeout Exceeded");
        }
        else
        {
            printf("\n Timeout Not Exceeded");
        }
    }
    else
    {
        printf("\n Object address not found");
    }
    return;
}
void printCmd()
{
    int i = 0;
    printf("\nInside print1\n");
    // printf("%s\n", *((char *)ptr));
    // for (int i = 0; *((char *)ptr + (i * 50)) != '\0'; i++)

    for (i = 0; i < TOTAL_IEC104_COMMAND_MAPPINGS; i++)
    {
        cmdMapDetails mappingDetails = *(MAP_CMD_DETAILS_LIST_PTR + i);
        // printf("i=%d, mapid = %d, device = %p, slave_type = %p, object_address = %p, common_asdu = %p, short_pulse = %p, long_pulse = %p\n", i, (MAP_CMD_DETAILS_LIST_PTR + i)->mapid, &mappingDetails.device, &mappingDetails.asdu, &mappingDetails.object_address, &mappingDetails.common_asdu, &mappingDetails.short_pulse, &mappingDetails.long_pulse);
        printf("i=%d, mapid = %d, device = %s, slave_type = %d, object_address = %d, common_asdu = %d, short_pulse = %d, long_pulse = %d\n", i, mappingDetails.mapid, mappingDetails.device, mappingDetails.asdu, mappingDetails.object_address, mappingDetails.common_asdu, mappingDetails.short_pulse, mappingDetails.long_pulse);
    }
}
