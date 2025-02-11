/**
 * @file modbus_serial.c
 * @author digireach (you@domain.com)
 * @brief
 * @version 1.1
 * @date 2023-06-26
 *
 * @copyright Copyright (c) 2022
 *
 * Compile this program with user defined header 'modbusCommon.c' . Command : 'arm-linux-gnueabihf-gcc modbus_serial.c modbusCommon.c -o modbus_serial'
 * To remove shared memory using cli created use command 'ipcrm -M <keyInDecimal>'
 *
 */

 #include <stdio.h>
 #include <stdint.h>
 #include <netinet/in.h>
 #include <string.h>
 #include <arpa/inet.h>
 #include <stdlib.h>
 #include <fcntl.h>  // for open
 #include <unistd.h> // for close
 #include <time.h>
 #include <errno.h>
 #include <sys/ipc.h>
 #include <sys/shm.h>
 #include <termios.h> /* POSIX terminal control definitions */
 
 // #define MODBUS_CONNECTION_TYPE 1 /* 1 = Modbus Serial, 2 = Modbus TCP.This must be defined before modbusCommon.h */
 
 #include "modbusCommon.h"
 
 int fd;
 struct termios options;
 
 #pragma region function declarations
 
 int open_port();
 void modbusSerial(char *arg);
 void printResponseByte(unsigned char *buf, int size);
 int getModbusStrCount();
 int getTotalMappings();
 
 #pragma endregion
 
 int main()
 {
     FILE *fp, *fmapSql;
 
     int modStrCount = getModbusStrCount(), modbusStrCtr = 0, prevModbusAddress = -2, iec104StrCount = getTotalMappings(), iec104StrCtr = 0, unmappedModbusAddressCtr = 0;
     int modbusRowIdStatusSHMIdList[modStrCount], ntSHMIdList[iec104StrCount], rowidWiseMappedModbusCountList[modStrCount];
     char modbusSerialStrArr[modStrCount][SQLITE_RESULT_SIZE], iec104StrArr[iec104StrCount][SQLITE_RESULT_SIZE], iec104Str[SQLITE_RESULT_SIZE], res[SQLITE_RESULT_SIZE] = {0}, mapSqlCommand[400] = {0};
 
     int rowid = 0, sid = 0, ftype = 0, hadd = 0, ladd = 0, modbusDataPoints = 0, pointsHigherByte = 0, pointsLowerByte = 0, crc1 = 0, crc2, dtype = 0, sadd = 0, map = 0, totalModbusAddress = 0, totalMappedModbusAddress = 0, rowidTotalMappedModbusAddr = 0, serialWriteResp = 0, serialReadResp = 0;
 
     unsigned char writebuf[12] = {0};
     unsigned char readbuf[255] = {0};
     unsigned char temp[50] = {0};
 
     float slope, b_yintercept;
 
     /* Setting global value defined in modbusCommon.h.1 = Modbus Serial, 2 = Modbus TCP. */
     ModbusConnectionType = 1;
     setGlobalModbusRespDataStart();
 
     /* Setting signal alarm handler in case of segmentation fault or killed to reset all */
     setSignalAlarmHandler();
 
     if (modStrCount <= 0)
     {
         printf("\n No modbus mapping for modbus serial found!\n");
         return 0;
     }
 
     printf("Connection type : %d , response start byte index : %d", ModbusConnectionType, ModbusRespDataStart);
     char *command = "sqlite3 /www/pages/iec104/db/iec104 \'SELECT m_str.rowid,m_str.sid_hex,m_str.fun,m_str.sadd,m_str.sadd_H,m_str.sadd_L,m_str.len,m_str.points,m_str.data_format,m_str.crc_H,m_str.crc_L FROM modbus_str as m_str LEFT OUTER JOIN map ON map.mapid = m_str.map where m_str.connection_type = 1 \';";
 
     mapDetailsStruct *mappingDetails = (mapDetailsStruct *)malloc(iec104StrCount * sizeof(mapDetailsStruct));
 
     fp = popen(command, "r");
 
     printf("\nTotalModbus Serial Str = %d and mappings : %d\n", modStrCount, iec104StrCount);
 
     while (fgets(modbusSerialStrArr[modbusStrCtr], sizeof(modbusSerialStrArr[modbusStrCtr]), fp) != NULL)
     {
 
         /* Resetting b_yintercept and slope */
         b_yintercept = 0;
         slope = 0;
 
         printf("modbusStr %d = %s", modbusStrCtr + 1, modbusSerialStrArr[modbusStrCtr]);
 
         sscanf(modbusSerialStrArr[modbusStrCtr], "%d|%x|%x|%d|%x|%x|%d|%d|%d|%x|%x", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte, &modbusDataPoints, &dtype, &crc1, &crc2);
 
         /* Calculating total modbus address available for modbus serial connection */
         totalModbusAddress += modbusDataPoints;
 
         /*initializing shared memory pointers for current modbus serial rowid. For modbus data format of 32 bit points is twice so dividing by 2*/
         createModbusShareMemAddress(rowid, modbusDataPoints, dtype);
 
         /* Creating shared memory block for setting modbus string status for current rowid */
         modbusRowIdStatusSHMIdList[modbusStrCtr] = createModbusStringStatusShareMemAddress(rowid);
 
         /* Get mapped rows for current rowid */
         sprintf(mapSqlCommand, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT map.mapid,map.object_address,map.bit_masking,IFNULL(map.double_as_single,0),map.slave_type,map.address_type,map.points,mod_iec.modbus_addr,IFNULL(mod_iec.bit_no,-1) as bit_no,map.b_yintercept,map.slope FROM map INNER JOIN modbus_iec104_map as mod_iec ON mod_iec.mapid = map.mapid WHERE map.device = '%d' GROUP BY mod_iec.mapid HAVING mod_iec.modbus_addr=0 OR MIN(mod_iec.modbus_addr);\";", rowid);
 
         fmapSql = popen(mapSqlCommand, "r");
 
         while (fgets(iec104Str, sizeof(iec104Str), fmapSql) != NULL)
         {
             printf("\n Map SQL Result %d : %s\n", iec104StrCtr + 1, iec104Str);
 
             /* Float variable used to get data from string buffer and copy to structure members(b_yintercept and slope) due to bus error when set directly using structure member */
             float f1, f2;
 
             /* Setting data from mapping string by typecasting for given rowid to structure. For float type data, b_yintercept and slope, using external variable since it results into "Bus error (core dumped)" .*/
             sscanf(iec104Str, "%d|%d|%d|%d|%d|%d|%d|%d|%d|%f|%f", &map, &mappingDetails[iec104StrCtr].object_address, &mappingDetails[iec104StrCtr].bit_masking, &mappingDetails[iec104StrCtr].double_pt_as_single_pt, &mappingDetails[iec104StrCtr].asdu, &mappingDetails[iec104StrCtr].address_type, &mappingDetails[iec104StrCtr].points, &mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr, &mappingDetails[iec104StrCtr].bit_no, &b_yintercept, &slope);
 
             mappingDetails[iec104StrCtr].mapid = map;
             mappingDetails[iec104StrCtr].rowid = rowid;
             mappingDetails[iec104StrCtr].modbus_data_format = dtype;
             mappingDetails[iec104StrCtr].modbus_starting_address = sadd - 1;
             mappingDetails[iec104StrCtr].b_yintercept = b_yintercept;
             mappingDetails[iec104StrCtr].slope = slope;
 
             if (mappingDetails[iec104StrCtr].bit_masking == 1)
             {
 
                 printf("Bit masking is enabled for rowid : %d , mapping id : %d , previous Modbus AddresS: %d , current modbus address : %d", rowid, map, prevModbusAddress, (intptr_t)mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr);
                 if ((prevModbusAddress != (intptr_t)mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr))
                 {
                     /* If bitmasking enable then modbus address used is only 1. Calculating total modbus mapped for all rowids and for individual row id */
                     prevModbusAddress = (intptr_t)mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr;
                     totalMappedModbusAddress += 1;
                     rowidTotalMappedModbusAddr += 1;
                 }
                 printf("\ttotal mapped rows : %d\n", rowidTotalMappedModbusAddr);
             }
             else
             {
                 /* If bitmasking disable then adding current rowid to total modbus points and current row id available points. Calculating total modbus mapped for all rowids and for individual row id. */
 
                 totalMappedModbusAddress += (ftype <= 2) && (mappingDetails[iec104StrCtr].asdu >= 4 && mappingDetails[iec104StrCtr].asdu <= 6) ? mappingDetails[iec104StrCtr].points * 2 : mappingDetails[iec104StrCtr].points;
                 rowidTotalMappedModbusAddr += (ftype <= 2) && (mappingDetails[iec104StrCtr].asdu >= 4 && mappingDetails[iec104StrCtr].asdu <= 6) ? mappingDetails[iec104StrCtr].points * 2 : mappingDetails[iec104StrCtr].points;
             }
 
             if (mappingDetails[iec104StrCtr].address_type == 0)
             {
                 /**
                  * @brief Set the Unstructured Mapping Details object
                  * If Unstructured type , set mapping bit, modbus address & iec104 address list to given mappingDetails index
                  * Creates individual shared memory block for each object address.
                  */
 
                 setUnstructuredMappingDetails(&mappingDetails[iec104StrCtr]);
 
                 // if (mappingDetails[iec104StrCtr].address_type == 0 && mappingDetails[iec104StrCtr].bit_masking == 0)
                 // {
 
                 //     printf("\n*************(TESTING )************************");
                 //     for (size_t ik = 0; ik < mappingDetails[iec104StrCtr].points; ik++)
                 //     {
                 //         printf("\n %d : %d", ik, *(mappingDetails[iec104StrCtr].modbus_mapping_addr_ptr + ik));
                 //     }
 
                 //     printf("\n*************(TESTING ENDS)************************");
                 // }
             }
             else
             {
                 /* If structured type, as object address are in sequence creating shared memory block of size points with key same as object address*/
                 createIEC104ShareMemAddress((intptr_t)mappingDetails[iec104StrCtr].object_address, mappingDetails[iec104StrCtr].points, mappingDetails[iec104StrCtr].asdu);
             }
 
             /* Creating shared memory block for NT flag with mapid as its identifier. */
             ntSHMIdList[iec104StrCtr] = createNTFlagShareMemAddress(mappingDetails[iec104StrCtr].mapid);
 
             /* Clearing iec104 mapping string buffer */
             memset(iec104Str, 0, sizeof(iec104Str));
             iec104StrCtr++;
 
         } /* end of while, reading all mapped rows for given row id */
 
         printf("\n Rowid %d has total mapped points %d \n", rowid, rowidTotalMappedModbusAddr);
         /* Setting current row id mapped modbus address count */
         rowidWiseMappedModbusCountList[modbusStrCtr] = rowidTotalMappedModbusAddr;
 
         // printf("\n i = %d, Rowid = %d, modbus SHM = %d, Object Address = %d, iec104 SHM = %d, mapid = %d, ntflag SHM = %d\n", i, rowid, modbusSHMIdList[i], objAdd, iec104SHMIdList[i], map, ntSHMIdList[i]);
 
         /* Setting current row id modbus address to 0 to count next row id mapped modbus addres.*/
         rowidTotalMappedModbusAddr = 0;
 
         /* Setting previous modbus address to -ve since it used in comparison between two iec104 mapping string of same rowid where bit_masking is enabled and also since modbus address maybe 0 so assigning -ve value to avoid clash.*/
         prevModbusAddress = -2;
 
         /* modbus string counter */
         modbusStrCtr++;
 
         // printf("\n ^222Inside while Mapping row id : %d, data format : %d\n", mappingDetails[0].rowid, mappingDetails[0].modbus_data_format);
 
     } /* end of while, reading all rowids for given ip */
 
     pclose(fp);
 
     int unmappedModbusAddressList[totalModbusAddress - totalMappedModbusAddress];
 
     printf("\n Total modbus address : %d , Total mapped modbus address %d , Total unmapped modbus address : %d \n ", totalModbusAddress, totalMappedModbusAddress, totalModbusAddress - totalMappedModbusAddress);
     /* Setting all unmapped modbus address for all rowids into array */
     if ((totalModbusAddress - totalMappedModbusAddress) != 0)
     {
         setUnmappedModbusAddress(modbusSerialStrArr[0], modStrCount, unmappedModbusAddressList, mappingDetails, totalModbusAddress - totalMappedModbusAddress);
     }
 
     /*Connecting to serial port*/
     open_port();
     sleep(1);
     while (1)
     {
 
         // setting all mapping flag to 1;
         // resetNTFlagList(ntSHMIdList, iec104StrCount);
 
         // setting all modbus string flag to 0
         // resetAllModbusStatus(modbusRowIdStatusSHMIdList, modStrCount);
 
         while (1)
         {
 
             /* Resetting unmapped list modbus counter to be updated again */
             unmappedModbusAddressCtr = 0;
             modbusStrCtr = 0;
             iec104StrCtr = 0;
 
             /* Send/Received modbus over tcp for each row id */
             while (modbusStrCtr < modStrCount)
             {
                 /* Updating current modbus string rowid status to 1 indicating data received successfully to shared memory.*/
                 datatypeUnion modbusResponseStatus;
                 modbusResponseStatus.uc = 0;
 
                 serialReadResp = 0;
                 serialWriteResp = 0;
                 uint8_t expectedModbusBytes = 0;
 
                 printf("\n modbusSerialStrArr[%d] = %s", modbusStrCtr, modbusSerialStrArr[modbusStrCtr]);
 
                 sscanf(modbusSerialStrArr[modbusStrCtr], "%d|%x|%x|%d|%x|%x|%d|%d|%d|%x|%x", &rowid, &sid, &ftype, &sadd, &hadd, &ladd, &pointsLowerByte, &modbusDataPoints, &dtype, &crc1, &crc2);
 
                 sadd--;
 
                 if (ftype >= 3)
                 {
                     /**
                      * @brief Calculating total response bytes the slave device should return for holding (03)/ input register (04)
                      *  where 5 = slave Id (1 byte) + func. code (1 byte) + total bytes( 1 byte) + crc (2 bytes)
                      **/
                     expectedModbusBytes = 5 + (pointsLowerByte * 2);
                 }
                 else
                 {
                     /**
                      * @brief Calculating total response bytes the slave device should return for coil (01)/ input status (02)
                      *  where 5 = slave Id (1 byte) + func. code (1 byte) + total bytes( 1 byte) + crc (2 bytes)
                      **/
 
                     expectedModbusBytes = pointsLowerByte % 8 == 0 ? 5 + (pointsLowerByte / 8) : 5 + ((pointsLowerByte / 8) + 1);
                 }
 
                 writebuf[0] = sid;
                 writebuf[1] = ftype;
                 writebuf[2] = hadd;
                 writebuf[3] = ladd;
                 writebuf[4] = pointsHigherByte;
                 writebuf[5] = pointsLowerByte;
                 writebuf[6] = crc1;
                 writebuf[7] = crc2;
 
                 /* Sending modbus serial bytes to slave device */
                 serialWriteResp = write(fd, writebuf, 8);
 
                 usleep(350000); // Default 300000 (300 ms)
                 /* Reading bytes received from slave device */
                 serialReadResp = read(fd, readbuf, 255);
 
                 printf("\na.Write Respone %d : ", serialWriteResp);
                 printf("%x %x %x %x %x %x %x %x\n", writebuf[0], writebuf[1], writebuf[2], writebuf[3], writebuf[4], writebuf[5], writebuf[6], writebuf[7]);
 
                 // serialReadResp = read(fd, readbuf, 249);
 
                 /* Using strlen returns character received until null character and not entire length i.e. 255.Since read() function does not provide correct value of received bytes from slave device so using strlen() then reseting entire buffer. */
                 // serialReadResp = strlen(readbuf);
                 printf("b.Read Response %d , Expected Length %d : ", serialReadResp, expectedModbusBytes);
 
                 printf("\n Print the all byte \n");
                 printResponseByte(readbuf, serialReadResp);
 
                 if ((serialReadResp == ModbusRespDataStart && readbuf[ModbusRespDataStart - 1] == 0xb) || serialReadResp <= 0 || serialWriteResp <= 0 || !(readbuf[0] == writebuf[0] && readbuf[1] == writebuf[1] && expectedModbusBytes == serialReadResp))
                 {
                     // printf("Breaking from main send/receive while loop.\n");
                     printf("Incorrect data received !\n");
 
                     datatypeUnion ntData;
                     ntData.uc = 1;
                     while (iec104StrCtr < iec104StrCount)
                     {
                         printf("Inside if---while,::::::::::::::: iec104 str ctr : %d ::::::::::::::::::::::: \n", iec104StrCtr);
 
                         /* Breaking loop if mapping not found for current rowid.*/
                         if (mappingDetails[iec104StrCtr].rowid != rowid)
                         {
                             printf("Inside if---while, breaking before setting no matching rowid found (%d !=  %d)!", mappingDetails[iec104StrCtr].rowid, rowid);
                             break;
                         }
 
                         /* Resetting mapid NT Flag. No data found.*/
                         updateValueToShareMemory(NT_SHMEM_START_ADDR + mappingDetails[iec104StrCtr].mapid, &ntData, 0, TYPE_BINARY, 1);
 
                         iec104StrCtr++;
                     }
 
                     /* Setting modbusData for all unmapped modbus address for current rowid */
                     if ((modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]) != 0)
                     {
                         unmappedModbusAddressCtr = unmappedModbusAddressCtr + (modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]);
                     }
 
                     // break;
                 }
                 else
                 {
                     if (iec104StrCount != 0)
                     {
                         printf("Checking for mapping for current row id : %d, iec104 string counter : %d, total iec104 string : %d \n", rowid, iec104StrCtr, iec104StrCount);
 
                         while (iec104StrCtr < iec104StrCount)
                         // while (mappingDetails[iec104StrCtr].rowid == rowid)
                         {
                             /* looping through all mapped strings for current row id data to set Modbus & IEC104 Data to shared memory */
                             printf("Inside else---while,::::::::::::::: iec104 str ctr : %d ::::::::::::::::::::::: \n", iec104StrCtr);
                             if (mappingDetails[iec104StrCtr].rowid != rowid)
                             {
                                 printf("Inside else---while, breaking before setting no matching rowid found (%d !=  %d)!", mappingDetails[iec104StrCtr].rowid, rowid);
                                 break;
                             }
 
                             printf("\n Inside else---while, rowid : %d, mapid : %d", mappingDetails[iec104StrCtr].rowid, mappingDetails[iec104StrCtr].mapid);
 
                             /* Comparing received bytes with sent bytes to verify data */
                             // if ()
                             // {
                             modbusResponseStatus.uc = 1;
                             setMappingData(&mappingDetails[iec104StrCtr], readbuf, modbusDataPoints);
                             // }
 
                             iec104StrCtr++;
                         }
                     }
 
                     /* Setting modbusData for all unmapped modbus address for current rowid */
                     if ((modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]) != 0)
                     {
                         unmappedModbusAddressCtr = setUnmappedModbusAddressData(readbuf, rowid, dtype, sadd, modbusDataPoints, unmappedModbusAddressList, unmappedModbusAddressCtr, modbusDataPoints - rowidWiseMappedModbusCountList[modbusStrCtr]);
                     }
                 }
 
                 updateValueToShareMemory(MODBUS_STATUS_START_ADDR + rowid, &modbusResponseStatus, 0, TYPE_BINARY, 1);
 
                 /* Incrementing modbus string array index */
                 modbusStrCtr++;
 
                 rowid = 0;
                 sadd = 0;
                 b_yintercept = 0;
                 slope = 0;
 
                 memset(readbuf, 0, sizeof(readbuf));
                 memset(writebuf, 0, sizeof(writebuf));
             }
 
             if ((serialReadResp == ModbusRespDataStart && readbuf[ModbusRespDataStart - 1] == 0xb) || serialReadResp <= 0 || serialWriteResp <= 0)
             {
                 // reconnect with tcp so breaking loop
 
                 break;
             }
             sleep(1); // delay after sending all requests
         }
     }
     close(fd); /* Closing serial port */
 
     printf("\nExiting from main function. ");
     return 0;
 }
 
 int open_port()
 {
     int Baud_Rate, BAUD;
     int DATABITS, Data_Bits;
     int STOPBITS, Stop_Bits;
     int PARITYON, PARITY, Parity;
     unsigned char portPath[200] = {0};
     char port[50] = {0};
     FILE *fp = popen("sqlite3 /www/pages/iec104/db/iec104 \' select baudrate,databits,stopbits,parity,serial_port from modbusconfig_rtu\';", "r");
     fscanf(fp, "%d|%d|%d|%d|%s", &Baud_Rate, &Data_Bits, &Stop_Bits, &Parity, port);
     fclose(fp);
     printf("Connecting to serial port %s\n", port);
 
     sprintf(portPath, "/dev/%s", port);
     fd = open(portPath, O_RDWR | O_NOCTTY | O_NDELAY | O_EXCL);
     // fd = open(portPath, O_RDWR | O_NOCTTY | O_NDELAY | O_EXCL | O_);
     // fd = open("/dev/ttyLP3", O_RDWR | O_NOCTTY | O_EXCL);
     printf("Opening port %s\n", portPath);
     if (fd == -1)
     {
         perror("Cannot open \n");
     }
     else
         printf("Port Opened.\n");
 
     fcntl(fd, F_SETFL, 0);
 
     // struct termios options; //declared globally for setting read timeout on every read.
 
     // tcgetattr(fd, &options);
     memset(&options, 0, sizeof(struct termios));
 
     switch (Baud_Rate)
     {
 
     case 38400:
         BAUD = B38400;
         break;
     case 19200:
         BAUD = B19200;
         break;
     case 9600:
         BAUD = B9600;
         break;
     case 4800:
         BAUD = B4800;
         break;
     case 2400:
         BAUD = B2400;
         break;
     case 1800:
         BAUD = B1800;
         break;
     case 1200:
         BAUD = B1200;
         break;
     case 600:
         BAUD = B600;
         break;
     case 300:
         BAUD = B300;
         break;
     case 200:
         BAUD = B200;
         break;
     case 150:
         BAUD = B150;
         break;
     case 134:
         BAUD = B134;
         break;
     case 110:
         BAUD = B110;
         break;
     case 75:
         BAUD = B75;
         break;
     case 50:
         BAUD = B50;
         break;
     default:
         BAUD = B9600;
     }
 
     switch (Data_Bits)
     {
     case 8:
     default:
         DATABITS = CS8;
         break;
     case 7:
         DATABITS = CS7;
         break;
     case 6:
         DATABITS = CS6;
         break;
     case 5:
         DATABITS = CS5;
         break;
     }
 
     switch (Stop_Bits)
     {
     case 1:
     default:
         STOPBITS = 0;
         break;
     case 2:
         STOPBITS = CSTOPB;
         break;
     }
 
     cfsetispeed(&options, BAUD);
     cfsetospeed(&options, BAUD);
     switch (Parity)
     {
     case 0:
     default: // none
         printf("\n* NONE *");
         options.c_cflag &= ~PARENB;
         break;
     case 1: // odd
         printf("\n* ODD *");
 
         options.c_cflag |= (PARODD | PARENB);
         printf("\nPARITY ODD VALUE = %d\n", PARODD);
         break;
     case 2: // even
         printf("\n* EVEN *");
         options.c_cflag |= PARENB;
         options.c_cflag &= ~PARODD;
         PARITY = 0;
         break;
     }
     printf("\nPARITY = %d, PARENB = %d, PARITYON = %d\n", PARITY, PARENB, PARITYON);
 
     /*TEST*/
     options.c_cflag &= ~CSTOPB;        // Clear stop field, only one stop bit used in communication (most common)
     options.c_cflag &= ~CSIZE;         // Clear all bits that set the data size
     options.c_cflag |= CS8;            // 8 bits per byte (most common)
     options.c_cflag &= ~CRTSCTS;       // Disable RTS/CTS hardware flow control (most common)
     options.c_cflag |= CREAD | CLOCAL; // Turn on READ & ignore ctrl lines (CLOCAL = 1)
 
     options.c_lflag &= ~ICANON;
     options.c_lflag &= ~ECHO;                                                        // Disable echo
     options.c_lflag &= ~ECHOE;                                                       // Disable erasure
     options.c_lflag &= ~ECHONL;                                                      // Disable new-line echo
     options.c_lflag &= ~ISIG;                                                        // Disable interpretation of INTR, QUIT and SUSP
     options.c_iflag &= ~(IXON | IXOFF | IXANY);                                      // Turn off s/w flow ctrl
     options.c_iflag &= ~(IGNBRK | BRKINT | PARMRK | ISTRIP | INLCR | IGNCR | ICRNL); // Disable any special handling of received bytes
 
     options.c_oflag &= ~OPOST; // Prevent special interpretation of output bytes (e.g. newline chars)
     options.c_oflag &= ~ONLCR; // Prevent conversion of newline to carriage return/line feed
     // options.c_oflag &= ~OXTABS; // Prevent conversion of tabs to spaces (NOT PRESENT ON LINUX)
     // options.c_oflag &= ~ONOEOT; // Prevent removal of C-d chars (0x004) in output (NOT PRESENT ON LINUX)
 
     options.c_cc[VTIME] = 5; // Wait for up to 1s (10 deciseconds), returning as soon as any data is received. 5 deciseconds = 500 ms. For READ TIMEOUT.
     options.c_cc[VMIN] = 0;
     /* TEST ENDS */
 
     /* OLD */
     // options.c_cflag |= (CLOCAL | CREAD);
     // options.c_cflag &= ~CSIZE;
     // options.c_cflag |= CS8;
     // options.c_cflag &= ~CSTOPB;
     // // options.c_cflag &= ~PARENB;
     // options.c_iflag &= ICANON | ECHO | ECHOE | ISIG; /* Non Cannonical mode */
     // options.c_iflag &= ~INPCK;
     // options.c_iflag &= ~(IXON | IXOFF | IXANY);
     // options.c_cc[VMIN] = 0;
     // options.c_cc[VTIME] = 1;
     // // options.c_cflag |= BAUD | DATABITS | STOPBITS | PARITYON | PARITY | CLOCA| CREAD;
     // options.c_iflag |= IGNBRK; /* Disable XON/XOFF flow control both i/p and o/p */
     /*OLD ENDS */
     if (tcsetattr(fd, TCSANOW, &options) < 0)
     {
         return -1;
     }
 
     return fd;
 }
 
 // void modbusSerial(char *arg)
 // // void *modbusSerial(void *arg)
 // {
 //     printf("\n*Inside modbus Serial*\n ");
 //     char data[100], modbusStr[50] = {0}, tempStr[50] = {0};
 //     float slope, b_yintercept;
 //     int sid = 0, ftype = 0, hadd = 0, ladd = 0, crc1 = 0, crc2 = 0, pointsLowerByte = 0, pointsHigherByte = 0, dtype = 0, rowid = -1, map = 0, ab = 0, count = 0, port = 0, objAdd = 0, asdu = 0, point = 0, modStrCount = 0, i = 0, mReadFunStatus, prevRowId = -1, tcpWriteResp = 0, tcpReadRes;
 //     int sockfd, tempRowid, connectState;
 //     char command[300] = {0};
 //     FILE *fp;
 
 //     // strcpy(modbusStr, (char *)arg);
 //     strcpy(modbusStr, (char *)arg);
 //     strcpy(tempStr, modbusStr);
 
 //     /*Shared Memory IPC declaration*/
 
 //     int mdbusSHMId = 0, iec104SHMId, ntFlagSHMId;
 //     // int modbusSHMIdList[tcpStrCount], iec104SHMIdList[tcpStrCount], ntSHMIdList[tcpStrCount];
 
 //     unsigned char writebuf[12] = {0};
 //     unsigned char readbuf[255] = {0};
 //     unsigned char temp[50] = {0};
 
 //     sscanf(modbusStr, "%d|%x|%x|%x|%x|%d|%x|%x|%d", &rowid, &sid, &ftype, &hadd, &ladd, &pointsLowerByte, &crc1, &crc2, &dtype);
 
 //     /*initializing shared memory pointers*/
 //     mdbusSHMId = createModbusShareMemAddress(rowid, pointsLowerByte, dtype);
 //     if (map != 0)
 //     {
 //         iec104SHMId = createIEC104ShareMemAddress(objAdd, pointsLowerByte, dtype);
 //         ntFlagSHMId = createNTFlagShareMemAddress(map);
 //     }
 
 //     // setting all flag to 1;
 
 //     // resetNTFlagList(&ntFlagSHMId, 1);
 
 //     writebuf[0] = sid;
 //     writebuf[1] = ftype;
 //     writebuf[2] = hadd;
 //     writebuf[3] = ladd;
 //     writebuf[4] = pointsHigherByte;
 //     writebuf[5] = pointsLowerByte;
 //     writebuf[6] = crc1;
 //     writebuf[7] = crc2;
 
 //     // getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &so_error, &socketLen);
 //     // printf("Socket Error :: %d\n", so_error);
 
 //     tcpWriteResp = write(fd, writebuf, 8);
 //     printf("Write Respone %d \n", tcpWriteResp);
 
 //     // errno = 0;
 //     // perror("Error printed by request : ");
 //     // printf("%s\n", strerror(errno));
 
 //     // sleep(1);
 //     usleep(50000);
 //     tcpReadRes = read(fd, readbuf, 249);
 //     printf(" Read Response %d\n", tcpReadRes);
 //     // printf("%x %x %x", readbuf[0], readbuf[1], readbuf[2]);
 //     // printf("\n isequal =  %d \n", tcpReadRes == 9);
 //     // if ((tcpReadRes == 9 && readbuf[2] == 0xb) || tcpReadRes <= 0 || tcpWriteResp <= 0)
 //     // {
 //     //     // printf("Breaking from main send/receive while loop.\n");
 
 //     //     //reconnect with tcp so breaking loop
 //     //     break;
 //     // }
 
 //     // errno = 0;
 //     // perror("Error printed by response : ");
 //     // printf("%s\n", strerror(errno));
 
 //     // comparing only slave id([0]) and function code[1], BUT NOT NO. OF DATABYTES
 //     if (readbuf[0] == writebuf[0] && readbuf[1] == writebuf[1])
 //     {
 //         setModbusDataUSingIPC(readbuf, dtype, mdbusSHMId, iec104SHMId, ntFlagSHMId, map, asdu, b_yintercept, slope);
 //     }
 //     else
 //     {
 //         if (map != 0)
 //         {
 //             datatypeUnion u2;
 //             u2.short_data_signed = 1;
 //             updateValueToShareMemory(ntFlagSHMId, &u2, 0, TYPE_SIGN_INT16);
 //         }
 //     }
 //     // i++;
 
 //     objAdd = 0;
 //     asdu = 0;
 //     point = 0;
 //     b_yintercept = 0;
 //     slope = 0;
 
 //     memset(readbuf, 0, sizeof(readbuf));
 //     memset(writebuf, 0, sizeof(writebuf));
 //     // }
 
 //     if ((tcpReadRes == 3 && readbuf[2] == 0xb) || tcpReadRes <= 0 || tcpWriteResp <= 0)
 //     {
 //         // reconnect with tcp so breaking loop
 //         //  printf("%s:%d disconnected. So breaking from outer send/receive while loop.\n", ip, port);
 //         //  close(sockfd);
 
 //         // break;
 //     }
 //     // sleep(1); //delay after sending all requests
 //     // }
 //     // }
 //     // } while (so_error == -1);
 //     // close(fd);
 
 //     // usleep(100000);
 //     // printf("\nExiting from thread rowid (%d)\n", rowid);
 //     // pthread_exit(NULL);
 // }
 
 void printResponseByte(unsigned char *buf, int size)
 {
 
     //    for (int i = 0; *(buf + i) != '\0'; i++)
     for (int i = 0; i < size; i++)
     {
         printf("%02X ", *(buf + i));
     }
     printf("\n");
 }
 
 int getModbusStrCount()
 {
     FILE *fsql;
     int count = 0;
     fsql = popen("sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from modbus_str where connection_type = 1 \';", "r");
 
     fscanf(fsql, "%d", &count);
     fclose(fsql);
     return count;
 }
 
 /**
  * @brief Gets count of all mapping string for serial connection
  *
  * @return int
  */
 int getTotalMappings()
 {
     // printf("\n INSIDE getStrCountByIP %s", ip);
     FILE *fsql;
     int count = 0;
     char strCountCommand[220] = {0};
     sprintf(strCountCommand, "sqlite3 /www/pages/iec104/db/iec104 \'select COUNT(*) from modbus_str m_str INNER JOIN map ON m_str.rowid = map.device WHERE m_str.connection_type = 1 \';");
 
     fsql = popen(strCountCommand, "r");
     fscanf(fsql, "%d", &count);
     // printf("\n Total Modbus Strings : %d", count);
     pclose(fsql);
     return count;
 }