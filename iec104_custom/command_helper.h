#include <stdio.h>
#include <time.h>
#include <sys/time.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

/* iec104 inbuilt header files*/
#include "iec60870_slave.h"
#include "cs104_slave.h"

// #pragma pack(1)

typedef struct command_map_details
{
    unsigned char asdu;
    char device[20];
    char ip[20];
    char operate_p1[10];
    char operate_p2[10];
    unsigned short int common_asdu;
    unsigned short int mapid;
    unsigned int object_address;
    unsigned int short_pulse;
    unsigned int long_pulse;
    bool select_before_execute;
    bool isSelectReceived;
    struct timeval select_received_time;
} cmdMapDetails;

typedef struct select_timeout_thread_details
{
    IMasterConnection con;
    CS101_ASDU asdu;
    int *object_address;
    struct timespec start_time;
} selectTimeoutThreadDetails;

extern cmdMapDetails *MAP_CMD_DETAILS_LIST_PTR;
extern int TOTAL_IEC104_COMMAND_MAPPINGS;
extern int SELECT_TIMEOUT; // in ms
void setCommandMappingDetails();

/**
 * @brief Get the Total command mapping string present
 *
 * @return int
 */
int getTotalCommandsMapped();

bool isCmdCommonASDUAvailable(CS101_ASDU asdu);

/**
 * @brief returns true if object address available and requested type id matches with the mapping else false
 *
 * @param objectAddress
 * @return true
 * @return false
 */
bool isCommandObjectAddressAvailable(unsigned int objectAddress, int asduType);

/**
 * @brief
 *
 * @param objectAddress
 * @return
 * @return -1
 */

/**
 * @brief returns index if object address available and requested type id matches with the mapping else -1
 *
 * @param objectAddress information object address to search from mapped list.
 * @param asduType type id of the mapped command object address
 * @return int
 */
int getCommandObjectAddressIndex(unsigned int objectAddress, int asduType);

/**
 * @brief function to check if element at given index of the mapped command list select before operate option enabled
 *
 * @param index
 * @return true
 * @return false
 */
bool isObjectAddressSelectBeforeOperate(int index);

void setObjectAddressSelectOperationReceivedTime(int index);

bool isObjectAddressSelectReceived(int index);

bool isObjectAddressSelectTimeoutExceeded(int index);

void resetObjectAddressSelectOperation(int index);

void executeObjectAddressSingleCommand(int index, int qu, int value);

void executeObjectAddressDoubleCommand(int index, int qu, int value);

/* HELPER FUNCTIONS */
bool isNumber(char *str);

/// @brief ////////////////////////////
void printCmd();

void test();
