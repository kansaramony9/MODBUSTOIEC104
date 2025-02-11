/* iec104 inbuilt header files*/
#include "iec60870_slave.h"
#include "cs104_slave.h"
#include "hal_thread.h"
#include "hal_time.h"

extern int SHM_IDLIST[100];

extern int NT_FLAG_SHM_IDLIST[100];

extern int TOTAL_IEC104_MAPPINGS;

#pragma pack(1)

typedef struct mapping_details
{
    unsigned char bit_masking;
    unsigned char asdu;
    unsigned char address_type;
    unsigned char points;
    unsigned char group;
    unsigned char periodic_interval;
    bool event_log;
    unsigned short int common_asdu;
    unsigned short int mapid;
    float percentage_of_Change;
    int *object_address;

} mapDetailsStruct;

extern mapDetailsStruct *MAP_DETAILS_LIST_PTR;

int getIEC104ConvertionASDUType(int asduType);

int getCustomTypeIDFromIEC104Standard(int asduType);

int getMAXAllowedPoints(int slaveType, int addressType);

/**
 * @brief Sets all mapped modbus address or bit no mapped
 * with respect to iec104 address in given struct.
 * This struct consists rowid, mapid and other required mapping information.
 * @param mappingDetail struct containing all mapping details whose unstructured iec14 mapping is to be set
 */
void setUnstructuredMappingDetails(mapDetailsStruct *mappingDetail);

void setSHMIdList();

bool isCommonASDUAvailable(CS101_ASDU asdu);

bool searchAndSetObjectAddressVal(CS101_ASDU asdu);

bool isDatetimeSetToNew(CP56Time2a newTime);

bool getNTPStatus();

/**
 * @brief Get the Total mapping string present
 *
 * @return int
 */
int getTotalIEC104Str();

/**
 * @brief Get the Total 104 tags present
 *
 * @return int
 */
int getTotal104Tags();

void print1(void *ptr);

InformationObject getMappedInformationObject(uint_fast16_t objAddrKey, uint_fast16_t position, uint_fast16_t points, uint_fast16_t attachInfoObjectAddr, uint_fast16_t asdu, QualityDescriptor qualityDesc, uint_fast16_t addressType);