data1 = [0x01,0x03,0x00,0x64,0x00,0x08] 
data = bytearray(data1)
poly = 0xA001
crc = 0xFFFF
for b in data:
    crc ^= (0xFF & b)
    for _ in range(0, 8):
            if (crc & 0x0001):
                crc = ((crc >> 1) & 0xFFFF) ^ poly
            else:
                crc = ((crc >> 1) & 0xFFFF)

s = hex(crc)
s1 = str(s)
print(s1)
s2 = s1[4] + s1[5] + s1[2] +s1[3]
print(s2)
print( s1[0], s1[1], s1[2], s1[3], s1[4], s1[5])
print(hex(crc))
    
    

