
#include "modbusIEC104Common.h"

// set to 0 for no echo in RS485 responce , set to 8 for RS485
extern int RS485_ECHO_ON;

// #pragma pack(1)

typedef struct mapping_details
{
    unsigned char modbus_data_format;
    unsigned char bit_masking;
    unsigned char double_pt_as_single_pt;
    unsigned char asdu;
    unsigned char address_type;
    unsigned char points;
    unsigned short int rowid;
    unsigned short int mapid;
    int modbus_starting_address;
    int *modbus_mapping_addr_ptr;
    unsigned char *bit_no;
    int *object_address;
    float slope;
    float b_yintercept;
} mapDetailsStruct;

int ModbusConnectionType, ModbusRespDataStart;

// #if (ModbusConnectionType == 1)
// #define MODBUS_RESP_DATA_START 3
// #else
// #define MODBUS_RESP_DATA_START 9
// #endif

/**
 * @brief  Checking Connection type defined with ModbusConnectionType value
 * 1= Modbus Serial
 * 2 = Modbus TCP
 */
void setGlobalModbusRespDataStart();

/**
 * @brief Setting signal alarm handler callback to handle Ctrl+C / Segmentation fault / killed signal and reset all rowids for selected connection type. Requires global 'ModbusConnectionType' to be set
 *
 */
void setSignalAlarmHandler();

/**
 * @brief signal handler callback to be handler in case of signal received for given signum.
 * signum may be SIGINT = handling Ctrl+C signal, SIGSEGV = Segmentation fault signal, ....
 * @param signum signal flag
 */
void multiple_signals_callback_handler(int signum);

/**
 * @brief resets all rowid for given Modbus connection and its related mapping.
 *
 */
void resetAllRowidConnectionStatus();

/**
 * @brief Create a Modbus Share Mem Address object
 *
 * @param rowid rowid for which
 * @param len number of points
 * @param dtype data format of the data received
 * @return int
 */
int createModbusShareMemAddress(int rowid, int len, int dtype);

int createIEC104ShareMemAddress(int addr, int len, int dtype);

int createNTFlagShareMemAddress(int map);

/**
 * @brief Create a 1 byte Share Mem Address object for modbus string response status
 *
 * @param rowid
 * @return int shared memory identifier
 */
int createModbusStringStatusShareMemAddress(int rowid);

/**
 * @brief Calculates spanning value from modbus value for iec104
 * for given slope and b_yintercept. Writes this converted value to
 * shared memory.
 * @param mappingDetails struct containing all mapping details for given modbus address and iec104 address
 * @param iec104ObjectAddress object address acts as key to which the iec104 value is to be written in shared memory block. If Address type is Structured then object address will be the start address or Unstructured then actual object address.
 * @param position Position at which the value is to be placed in shared memory block. For Structured only it will be different else for Unstructured it will be 0 as each object address in this case will act as single shared memory location.
 * @param mdbusData1 Modbus value that is to be converted. For ASDU type Double Point it will be the value of bit 1.
 * @param mdbusData0 Modbus value in case of ASDU type Double Point only for bit 0.
 */
void spanConversation(mapDetailsStruct *mappingDetails, int iec104ObjectAddress, int position, datatypeUnion *mdbusData1, datatypeUnion *mdbusData0);

/**
 * @brief Sets all modbus string rowid status to 0 indicating data is not available
 * from slave device/ wrong response received
 * @param idListPtr address of array consisting shared memory identifier list of all mapping string for the given ip in which this function is called.
 * @param len Total mappings of the ip
 * @return int
 */
int resetAllModbusStatus(int *idListPtr, int len);

/**
 * @brief Sets all nt flag to 1 indicating data is not available
 * from slave device
 * @param idListPtr address of array consisting shared memory identifier list of all mapping string for the given ip in which this function is called.
 * @param len Total mappings of the ip
 * @return int
 */
int resetNTFlagList(int *idListPtr, int len);

/**
 * @brief Writes value to shared memory block for given key.
 *
 * @param key key will be the modbus address,object address or nt flag id
 * @param val union holding value to be converted to given data format and store to shared memory.
 * @param position position at which given value is to be stored in shared memory block.
 * @param dtype data format to which the given value is to be converted.
 * @param points Number of points a given key contains.
 * @return int
 */
int updateValueToShareMemory(int key, datatypeUnion *val, int position, int dtype, int points);

/**
 * @brief Get the Modbus Data from buffer received from the slave device for given  modbus address.
 *
 * @param readbuf address of array consisting of bytes received from slave device.
 * @param dtype data format in which the data is to be converted.
 * @param modbusStartAddress modbus starting address to which the data is requested to be read from.
 * @param currentModbusAddress current modbus address whose value is to be fetched from received buffer and returned.
 * @param bit_masking bit masking value 1 means Enabled / 0 means disabled
 * @return datatypeUnion
 */
datatypeUnion getModbusData(unsigned char *readbuf, int dtype, int modbusStartAddress, int currentModbusAddress, int bit_masking);

/**
 * @brief Sets all mapped modbus address or bit no mapped
 * with respect to iec104 address in given struct.
 * This struct consists rowid, mapid and other required mapping information.
 * @param mappingDetail struct containing all mapping details whose unstructured iec14 mapping is to be set
 */
void setUnstructuredMappingDetails(mapDetailsStruct *mappingDetail);

/**
 * @brief Set the Unmapped Modbus Address object
 *
 * @param modbusTCPStrArr all modbus tcp string
 * @param unmappedModbusAddressList pointer requiring address of array initialized with count same as sum of all unmapped modbus address of each rowid
 * @param mappingDetailsList mapping details pointer pointing to all mapped struct
 * @param totalUnmappedModbusAddress unmapped modbus count
 */
void setUnmappedModbusAddress(char *modbusTCPStrArr, int totalModbusStr, int *unmappedModbusAddressList, mapDetailsStruct *mappingDetailsList, int totalUnmappedModbusAddress);

/**
 * @brief Set the Unmapped Modbus Address Data to shared memory block
 *
 * @param readbuf modbus data buffer in bytes read from slave
 * @param rowid rowid whose modbus data is to be updated
 * @param dtype data type in which data is to be set
 * @param modbusStartAddress current row id modbus starting address
 * @param totalModbusPoints current row id total available modbus points
 * @param unmappedModbusListPtr all unmapped list for given ip array pointer
 * @param unmappedModbusListCtr all unmapped list counter. It will be the starting index indicating start of current rowid unmapped data incremented by previous rowid unmapped modbus count.
 * @param unmappedCount current rowid unmapped modbus address count
 * @return int
 */
int setUnmappedModbusAddressData(unsigned char *readbuf, int rowid, int dtype, int modbusStartAddress, int totalModbusPoints, int *unmappedModbusListPtr, int unmappedModbusListCtr, int unmappedCount);

/**
 * @brief Set the modbus address to shared memory as well as to its mapped modbus address.
 *
 * @param mappingDetail current row id's iec104 mapped details
 * @param readbuf received buffer from slave device
 * @param rowidModbusCount total modbus count for given rowid.
 * @return int
 */
int setMappingData(mapDetailsStruct *mappingDetail, unsigned char *readbuf, int rowidModbusCount);

/**
 * @brief Get the Double Point Value
 *
 * @param point0 Bit 0 Value.
 * @param point1 Bit 1 Value
 * @return int 0 if bit-0 is 0 & bit-1 is 0 = INDETERMINATE
 * 1 if bit-0 is 1 & bit-1 is 0 = OFF
 * 2 if bit-0 is 0 & bit-1 is 1 = ON
 * 3 if bit-0 is 1 & bit-1 is 1 = INDETERMINATE
 */
int getDoublePointValue(int point0, int point1);

/**
 * @brief Converts Modbus value in given IEC104 Data format iec104.
 *
 * @param modbusVal Address of modbus value stored in union
 * @param asdu IEC104 ASDU type to which data is to be converted to.
 * @param modbusDataFormat Modbus Data Format to which data is set.
 * @return datatypeUnion
 */
datatypeUnion modbusToIEC104ValueConversion(datatypeUnion *modbusVal, int asdu, int modbusDataFormat);
