/******************************************************************************

                            Online C Compiler.
                Code, Compile, Run and Debug C program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h> //Header file for sleep(). man 3 sleep for details.

#pragma pack(1)

typedef struct mapping_details
{
    unsigned char modbus_data_format;
    unsigned char bit_masking;
    unsigned char asdu;
    unsigned char address_type;
    unsigned char points;
    unsigned short int rowid;
    unsigned short int mapid;
    int modbus_starting_address;
    float slope;
    float b_yintercept;
    int *modbus_mapping_addr_ptr;
    unsigned char *bit_no;
    int *object_address;
} mapDetailsStruct;

mapDetailsStruct **ALL_MAP_DETAILS;

void setUnstructuredAddress(mapDetailsStruct *mappingDetail)
{
    int a[5] = {301, 308, 304, 309, 410};
    int addr[mappingDetail->points];
    mappingDetail->modbus_mapping_addr_ptr = (int *)malloc(mappingDetail->points * sizeof(int));
    for (int i = 0; i < mappingDetail->points; i++)
    {
        *(mappingDetail->modbus_mapping_addr_ptr + i) = a[i];
    }
}
void print1(mapDetailsStruct *mappingDetail)
{
    int modbus_addr;

    printf("\n In print1,Address of  array %d and first value : %d", mappingDetail->modbus_mapping_addr_ptr, *(mappingDetail->modbus_mapping_addr_ptr + 2));
    printf("\n In print1,Address of  array %d and first value : %d", mappingDetail->modbus_mapping_addr_ptr, *(mappingDetail->modbus_mapping_addr_ptr + 2));
    for (int i = 0; i < mappingDetail->points; i++)
    {
        modbus_addr = *(mappingDetail->modbus_mapping_addr_ptr + i);
        printf("\n %d : %d", i, modbus_addr);
    }
}
mapDetailsStruct *MAP_DETAILS;
int main()
{
    

    mapDetailsStruct mdd[2], mdd2[1];
    int i = 0;
    mdd[0].points = 5;
    mdd[1].points = 7;
    MAP_DETAILS = mdd;
    while ((MAP_DETAILS + i)->points != '\0')
    {
        printf("\n11 : %d", (MAP_DETAILS + i)->points);
        i++;
    }
    *ALL_MAP_DETAILS = mdd;

    setUnstructuredAddress(&mdd[0]);
    setUnstructuredAddress(&mdd[1]);
    setUnstructuredAddress(&mdd1[0]);

    printf("Hello World\n");
    // while (1)
    // {
    print1(&mdd[0]);
    sleep(1);
    // }

    free(MAP_DETAILS->modbus_mapping_addr_ptr);
    MAP_DETAILS->modbus_mapping_addr_ptr = NULL;
    print1(&mdd[0]);
    sleep(1);

    print1(&mdd[0]);
    // print1(&mdd[1]);
    printf("\n %d", sizeof(mapDetailsStruct));
    return 0;
}
