#define NT_SHMEM_START_ADDR 80000             /* NT flag start address */
#define IEC104_CLIENT1_SHEM_ADDR 90001        /* iec104 client 1 connection status shared memory address  */
#define IEC104_CLIENT2_SHEM_ADDR 90002        /* iec104 client 2 connection status shared memory address  */
#define IEC104_CLIENT3_SHEM_ADDR 90003        /* iec104 client 3 connection status shared memory address  */
#define IEC104_CLIENT4_SHEM_ADDR 90004        /* iec104 client 4 connection status shared memory address  */
#define DIGITAL_STATUS_SHEM_START_ADDR 100000 /* Digital Input shared memory start address */
#define ANALOG_STATUS_SHEM_START_ADDR 110000  /* Analog Input shared memory start address */
#define MODBUS_STATUS_START_ADDR 120000       /* Modbus string rowid wise status start address  */
#define DICARD_STATUS_START_ADDR 121000       /* Modbus string rowid wise status start address  */
#define MODBUS_SHMEM_START_ADDR 200000        /* Modbus start address */
#define DICARD_SHMEM_START_ADDR 210000        /* Modbus start address */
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

char IP_LIST[4][20];

int createIEC104ClientConnStateShareMemAddress(int key);

void setIPLIST();

#pragma endregion
