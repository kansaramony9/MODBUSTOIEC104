// Online C compiler to run C program online
#include <stdio.h>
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
    unsigned short int *modbus_addr;
    unsigned char *bit_no;
    unsigned short int *object_address;
    float slope;
    float b_yintercept;
} md;

// typedef union modbus_dataType_union
// {
//     unsigned char c[4];
//     signed short int short_data_signed;
//     unsigned short int short_data_unsigned;
//     signed int big_data_signed;
//     unsigned int big_data_unsigned;
//     float f;
//     unsigned char uc;
// };

int main()
{
    md mappingDetails;
    printf("size : %d\n", sizeof(md));
    int iec104StrCtr = 0;
    unsigned char bit_no_arr[] = {1, 5, 6, 7, 9};
    //     char temp[100] = "1|3000|1|1|1|12|0.0|0.0|3|0";

    //               sscanf(temp, "%d|%d|%d|%d|%d|%d|%f|%f|%d", &mappingDetails[iec104StrCtr].mapid, &mappingDetails[iec104StrCtr].object_address, &mappingDetails[iec104StrCtr].bit_masking, &mappingDetails[iec104StrCtr].asdu, &mappingDetails[iec104StrCtr].address_type, &mappingDetails[iec104StrCtr].points, &mappingDetails[iec104StrCtr].b_yintercept, &mappingDetails[iec104StrCtr].slope, &mappingDetails[iec104StrCtr].modbus_addr);

    //       printf( "%d|%d|%d|%d|%d|%d|%f|%f|%d", mappingDetails[iec104StrCtr].mapid, mappingDetails[iec104StrCtr].object_address, mappingDetails[iec104StrCtr].bit_masking, mappingDetails[iec104StrCtr].asdu, mappingDetails[iec104StrCtr].address_type, mappingDetails[iec104StrCtr].points, mappingDetails[iec104StrCtr].b_yintercept, mappingDetails[iec104StrCtr].slope, mappingDetails[iec104StrCtr].modbus_addr);

    //      mappingDetails[iec104StrCtr].bit_no = &bit_no_arr;

    // //   printf("\nOrgi : %p, dupli : %p",bit_no_arr,mappingDetails[iec104StrCtr].bit_no);
    // //   printf("\n Orig Value 1: %d ",bit_no_arr[0]);
    //   for(int i =0 ;i < 5;i++){
    //     //   printf("\n %d", i));
    //       printf("\n %d",*(mappingDetails[iec104StrCtr].bit_no + i));
    //   }
    // printf("Before %x\t%x\t%x\t%x\t\n",u2.c[0],u2.c[1],u2.c[2],u2.c[3]);

    // u2.short_data_signed = 247;

    // printf("Before %x\t%x\t%x\t%x\t\n",u2.c[0],u2.c[1],u2.c[2],u2.c[3]);

    // u2.f = (float)u2.short_data_signed;

    // printf("After %x\t%x\t%x\t%x\t\n",u2.c[0],u2.c[1],u2.c[2],u2.c[3]);

    // printf("\ndecimal : %d, float : %f",u2.short_data_signed,u2.f);

    return 0;
}