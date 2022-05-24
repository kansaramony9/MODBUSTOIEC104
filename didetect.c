#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int main()
{
    FILE *fp,*fp1;

    int i=0,j=0;
    char buffer[200],temp[10],newbuf[200],command[300] = {0};
    int gpioValue = 0;

    for(i=0;i<200;i++)
	{
        
        sprintf(command,"echo %d > /sys/class/gpio/export",i);
        system(command);

        sprintf(newbuf,"cat /sys/class/gpio/gpio%d/value",i);
        fp1= popen(newbuf,"r");
        fscanf(fp1,"%d",&gpioValue);

        if(gpioValue == 1){
            printf("\ngpio%d is %d",i,gpioValue);
        }
	    memset(newbuf,0,sizeof(newbuf));
	    memset(command,0,sizeof(command));

    }
    return 0;

}