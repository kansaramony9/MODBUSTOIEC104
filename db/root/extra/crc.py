import os
import sys

msg = bytes.fromhex('01040064000a')

crc = 0xffff
 
for byte in msg:
    crc ^= byte
    i = 8
    		
       #while (i <= 0): 
	#   if (crc & 0001) != 0 :
	#	crc >>= 1
	#	crc ^=A001
	 #  else:
	#	crc >>=1

print(crc) 	
