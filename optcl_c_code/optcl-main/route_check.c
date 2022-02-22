#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<string.h>
int main()
{
FILE *fp;
char buf[100]={0};
fp= popen(" route | awk \'/^default/ { print $8 }\'","r");
fscanf(fp,"%s",buf);
pclose(fp);
printf("%s\n",buf);
if(strcmp(buf,"eth0")==0)
{
printf("default route is eth0\n");
}
else
{
printf("default route is eth1\n");
system("ip link set eth1 down"); 
system("ip link set eth1 up");
}
}
