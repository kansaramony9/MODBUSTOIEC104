#ifndef MODBUS_IEC104_COMMON_H // Check if the macro is not defined
#define MODBUS_IEC104_COMMON_H // Define the macro to prevent future inclusion

/* Maximum Object address identifier 16777215 which will be occupied IEC104 Slave*/
#define IEC104_CLIENT1_SHEM_ADDR 17000001          /* iec104 client 1 connection status shared memory address  */
#define IEC104_CLIENT2_SHEM_ADDR 17000002          /* iec104 client 2 connection status shared memory address  */
#define IEC104_CLIENT3_SHEM_ADDR 17000003          /* iec104 client 3 connection status shared memory address  */
#define IEC104_CLIENT4_SHEM_ADDR 17000004          /* iec104 client 4 connection status shared memory address  */
#define NT_SHMEM_START_ADDR 17010000               /* NT flag start address */
#define DIGITAL_STATUS_SHEM_START_ADDR 17020000    /* Digital Input shared memory start address */
#define ANALOG_STATUS_SHEM_START_ADDR 17030000     /* Analog Input shared memory start address */
#define MODBUS_STATUS_START_ADDR 17040000          /* Modbus string rowid wise status start address  */
#define DICARD_STATUS_START_ADDR 17050000          /* Modbus string rowid wise status start address  */
#define MODBUS_SHMEM_START_ADDR 17060000           /* Modbus start address */
#define DICARD_SHMEM_START_ADDR 17070000           /* DI Card start address */
#define MODBUS_TIMESTAMP_SHMEM_START_ADDR 17080000 /* Modbus data Timestamp start address */
#define SQLITE_RESULT_SIZE 100

// #pragma region datatype unions / structures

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

extern char IP_LIST[4][20];

int createIEC104ClientConnStateShareMemAddress(int key);

void setIPLIST();

// #pragma endregion
#endif