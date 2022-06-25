#!/bin/sh
a1=`cat /www/pages/iec104/data_text/id6.txt | cut -d  ',' -f1 | tr -d '\n'`
a2=`cat /www/pages/iec104/data_text/id6.txt | cut -d  ',' -f2 | tr -d '\n'`

curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=21'&'rtuid=1'&'p0=$a1'&'p1=$a2'&'p2=0'&'p3=0
