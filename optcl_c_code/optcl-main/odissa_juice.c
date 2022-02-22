#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
int main(int argc,char *argv[])
{
int d;
d = atoi(argv[1]);
d = d/1000;
				system("echo high > /sys/class/gpio/gpio34/direction");
				system("echo high > /sys/class/gpio/gpio15/direction");
				system("echo high > /sys/class/gpio/gpio35/direction");
				system("echo high > /sys/class/gpio/gpio52/direction");
				system("echo high > /sys/class/gpio/gpio53/direction");
				system("echo high > /sys/class/gpio/gpio50/direction");
				system("echo high > /sys/class/gpio/gpio166/direction");
				system("echo high > /sys/class/gpio/gpio51/direction");
				system("echo high > /sys/class/gpio/gpio7/direction");
				system("echo high > /sys/class/gpio/gpio8/direction");
				sleep(d);
				system("echo low > /sys/class/gpio/gpio34/direction");
				system("echo low > /sys/class/gpio/gpio15/direction");
				system("echo low > /sys/class/gpio/gpio35/direction");
				system("echo low > /sys/class/gpio/gpio52/direction");
				system("echo low > /sys/class/gpio/gpio53/direction");
				system("echo low > /sys/class/gpio/gpio50/direction");
				system("echo low > /sys/class/gpio/gpio166/direction");
				system("echo low > /sys/class/gpio/gpio51/direction");
				system("echo low > /sys/class/gpio/gpio7/direction");
				system("echo low > /sys/class/gpio/gpio8/direction");
return(0);
}

