#!/bin/sh
# $0 is the script name, $1 id the first ARG, $2 is second...

IP="$1"

arm-linux-gnueabihf-gcc modbus_tcp_thread.c modbusCommon.c -o modbus_tcp_thread -lpthread

arm-linux-gnueabihf-gcc modbus_serial1.c modbusCommon.c -o modbus_serial1

arm-linux-gnueabihf-gcc modbus_serial2.c modbusCommon.c -o modbus_serial2

arm-linux-gnueabihf-gcc modbus_serial3.c modbusCommon.c -o modbus_serial3

arm-linux-gnueabihf-gcc modbus_serial4.c modbusCommon.c -o modbus_serial4

arm-linux-gnueabihf-gcc connectionAndProgramStatus.c modbusIEC104Common.c -o connectionAndProgramStatus

arm-linux-gnueabihf-gcc digital_shm.c modbusIEC104Common.c -o digital_shm

arm-linux-gnueabihf-gcc clearShareMem.c modbusCommon.c -o clearShareMem

arm-linux-gnueabihf-gcc trafficMonitor.c modbusIEC104Common.c -o trafficMonitor

arm-linux-gnueabihf-gcc checking_cron.c -o checking_cron

make clean

make TARGET=LINUX-ARM

scp modbus_tcp_thread modbus_serial1 modbus_serial2 modbus_serial3 modbus_serial4 digital_shm  multi_server_shm connectionAndProgramStatus clearShareMem trafficMonitor checking_cron root@$IP:/home/root

scp -r ui/* root@$IP:/www/pages/iec104/

scp lighttpd.conf root@$IP:/etc/