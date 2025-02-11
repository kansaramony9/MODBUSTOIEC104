#!/bin/sh
# $0 is the script name, $1 id the first ARG, $2 is second...

IP="$1"

gcc remote_ifd_iec104_conversion.c modbusCommon.c -o remote_ifd_iec104_conversion -lpthread

gcc modbus_tcp_thread.c modbusCommon.c -o modbus_tcp_thread -lpthread

gcc modbus_serial.c modbusCommon.c -o modbus_serial

gcc di_card.c modbusCommon.c -o di_card

gcc connectionAndProgramStatus.c modbusIEC104Common.c -o connectionAndProgramStatus

gcc digital_shm.c modbusIEC104Common.c -o digital_shm

gcc analog_shm.c modbusCommon.c -o analog_shm -lm

gcc clearShareMem.c modbusCommon.c -o clearShareMem

gcc trafficMonitor.c modbusIEC104Common.c -o trafficMonitor

gcc checking_cron.c -o checking_cron

make clean

make TARGET=LINUX-ARM

scp remote_ifd_iec104_conversion modbus_tcp_thread modbus_serial di_card analog_shm digital_shm multi_server_shm connectionAndProgramStatus clearShareMem trafficMonitor checking_cron root@$IP:/home/root

scp -r ui/* root@$IP:/www/pages/iec104/

scp lighttpd.conf root@$IP:/etc/