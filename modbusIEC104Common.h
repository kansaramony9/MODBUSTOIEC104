#define MODBUS_SHMEM_START_ADDR 70000         /* Modbus start address */
#define NT_SHMEM_START_ADDR 80000             /* NT flag start address */
#define MODBUS_STATUS_START_ADDR 90000        /* Modbus string rowid wise status start address  */
#define DIGITAL_STATUS_SHEM_START_ADDR 100000 /* Digital Input shared memory start address */
#define ANALOG_STATUS_SHEM_START_ADDR 100100  /* Analog Input shared memory start address */
#define IEC104_CLIENT1_SHEM_ADDR 200001       /* iec104 client 1 connection status shared memory address  */
#define IEC104_CLIENT2_SHEM_ADDR 200002       /* iec104 client 2 connection status shared memory address  */
#define IEC104_CLIENT3_SHEM_ADDR 200003       /* iec104 client 3 connection status shared memory address  */
#define IEC104_CLIENT4_SHEM_ADDR 200004       /* iec104 client 4 connection status shared memory address  */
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

void setIPLIST()
{
    FILE *fip;
    fip = popen("sqlite3 /www/pages/iec104/db/iec104 \'select ip1,ip2,ip3,ip4,p1 from iecConfig\'", "r");
    fscanf(fip, "%20[^|]|%20[^|]|%20[^|]|%20[^|]", IP_LIST[0], IP_LIST[1], IP_LIST[2], IP_LIST[3]);
    pclose(fip);

    /* Create shared memory block for holding each iec104 client ip connection status */
    createIEC104ClientConnStateShareMemAddress(IEC104_CLIENT1_SHEM_ADDR);
    createIEC104ClientConnStateShareMemAddress(IEC104_CLIENT2_SHEM_ADDR);
    createIEC104ClientConnStateShareMemAddress(IEC104_CLIENT3_SHEM_ADDR);
    createIEC104ClientConnStateShareMemAddress(IEC104_CLIENT4_SHEM_ADDR);
}

int createIEC104ClientConnStateShareMemAddress(int key)
{
    char keyName[20] = {0};
    int shmid;

    shmid = shmget(key, sizeof(unsigned char), 0666 | IPC_CREAT);
    // key = ftok(keyName, 34);
    if (shmid < 0)
    {
        perror("\nError creating shared memory of nt flag.\n ");
        return -1;
    }
    return shmid;
}

#pragma endregion
