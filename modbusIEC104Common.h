#define MODBUS_SHMEM_START_ADDR 70000 /* Modbus start address */
#define NT_SHMEM_START_ADDR 80000     /* NT flag start address */
#define SQLITE_RESULT_SIZE 100

#pragma region datatype unions / structures

typedef union dataType_union
{
    unsigned char c[4];
    signed short int short_data_signed;
    unsigned short int short_data_unsigned;
    signed int big_data_signed;
    unsigned int big_data_unsigned;
    float f;
    unsigned char uc;
} datatypeUnion;

/* Modbus Datatype sequence number starting from 1. Also applied same sequence in UI  configuration*/
enum modbusDataTypeIndex
{
    TYPE_BINARY = 1,
    TYPE_SIGN_INT16,
    TYPE_UNSIGN_INT16,
    TYPE_SIGN_INT32,
    TYPE_UNSIGN_INT32,
    TYPE_FLOAT,
    TYPE_FLOAT_INVERSE
};

#pragma endregion

/**
 * @brief Returns maximum allowed iec104 points for a given ASDU Type & Address Type
 * 
 * @param slaveType 
 * @param addressType 
 * @return int 
 */
