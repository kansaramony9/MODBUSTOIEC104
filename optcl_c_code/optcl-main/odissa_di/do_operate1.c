#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
int main(char argc,char *argv[])
{
FILE  *fp;
char command[250]={0};
int gpio=0,short_pulse=0;
sprintf(command,"sqlite3 /www/pages/iec104/db/iec104 \'select gpio from do_card where rowid=%s\'",argv[1]);
fp=popen(command,"r");
fscanf(fp,"%d",&gpio);
pclose(fp);
fp=popen("sqlite3 /www/pages/iec104/db/iec104 'select outtime from iecConfig'","r");
fscanf(fp,"%d",&short_pulse);
pclose(fp);
printf("gpio=%d pulse%d\n",gpio,short_pulse);
short_pulse = short_pulse * 1000;
sprintf(command,"echo high > /sys/class/gpio/gpio%d/direction",gpio);
system(command);
usleep(short_pulse);
sprintf(command,"echo low > /sys/class/gpio/gpio%d/direction",gpio);
system(command);

return(0);
}
