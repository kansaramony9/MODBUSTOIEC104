#!/bin/sh
# $0 is the script name, $1 id the first ARG, $2 is second...

IP="$1"

arm-linux-gnueabihf-gcc modbus_tcp_thread.c modbusCommon.c -o modbus_tcp_thread -lpthread

arm-linux-gnueabihf-gcc modbus_serial.c modbusCommon.c -o modbus_serial

arm-linux-gnueabihf-gcc connectionAndProgramStatus.c modbusIEC104Common.c -o connectionAndProgramStatus

arm-linux-gnueabihf-gcc digital_shm.c modbusIEC104Common.c -o digital_shm

arm-linux-gnueabihf-gcc analog_shm.c modbusIEC104Common.c -o analog_shm

arm-linux-gnueabihf-gcc clearShareMem.c modbusCommon.c -o clearShareMem

arm-linux-gnueabihf-gcc trafficMonitor.c modbusIEC104Common.c -o trafficMonitor

arm-linux-gnueabihf-gcc checking_cron.c -o checking_cron

make clean

make TARGET=LINUX-ARM

scp modbus_tcp_thread modbus_serial digital_shm analog_shm multi_server_shm connectionAndProgramStatus clearShareMem trafficMonitor checking_cron root@$IP:/home/root

scp -r ui/* root@$IP:/www/pages/iec104/

scp lighttpd.conf root@$IP:/etc/