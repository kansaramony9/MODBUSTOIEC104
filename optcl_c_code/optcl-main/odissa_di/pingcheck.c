#include<stdio.h>
int main()
{
char buffer[200]={0};
FILE *fp;
fp=popen("ping 172.16.16.145","r");
while(fgets(buffer,sizeof(buffer),fp)!=0)
{
printf("buffer=%s\n",buffer);
}
pclose(fp);
}
