# OLD_BOARD
#DI
echo 91 > /sys/class/gpio/export 
echo 92 > /sys/class/gpio/export 
echo 89 > /sys/class/gpio/export 
echo 90 > /sys/class/gpio/export 
echo 132 > /sys/class/gpio/export 
echo 10 > /sys/class/gpio/export 
echo 39 > /sys/class/gpio/export 
echo 15 > /sys/class/gpio/export 

echo in > /sys/class/gpio/gpio91/direction 
echo in > /sys/class/gpio/gpio92/direction 
echo in > /sys/class/gpio/gpio89/direction 
echo in > /sys/class/gpio/gpio90/direction 
echo in > /sys/class/gpio/gpio132/direction 
echo in > /sys/class/gpio/gpio10/direction 
echo in > /sys/class/gpio/gpio39/direction 
echo in > /sys/class/gpio/gpio15/direction 

#DO
echo 144 > /sys/class/gpio/export #DO2
echo 110 > /sys/class/gpio/export #DO1
echo 45 > /sys/class/gpio/export #DO3
echo 3 > /sys/class/gpio/export #DO4

echo out > /sys/class/gpio/gpio144/direction
echo out > /sys/class/gpio/gpio110/direction
echo out > /sys/class/gpio/gpio45/direction
echo out > /sys/class/gpio/gpio3/direction






# NEW_BOARD

# echo 85 > /sys/class/gpio/export 
# echo 72 > /sys/class/gpio/export 
# echo 71 > /sys/class/gpio/export 
# echo 32 > /sys/class/gpio/export 
# echo 76 > /sys/class/gpio/export 
# echo 78 > /sys/class/gpio/export 
# echo 80 > /sys/class/gpio/export 
# echo 81 > /sys/class/gpio/export 



# echo in > /sys/class/gpio/gpio85/direction 
# echo in > /sys/class/gpio/gpio72/direction 
# echo in > /sys/class/gpio/gpio71/direction 
# echo in > /sys/class/gpio/gpio32/direction 
# echo in > /sys/class/gpio/gpio76/direction 
# echo in > /sys/class/gpio/gpio78/direction 
# echo in > /sys/class/gpio/gpio80/direction 
# echo in > /sys/class/gpio/gpio81/direction 


