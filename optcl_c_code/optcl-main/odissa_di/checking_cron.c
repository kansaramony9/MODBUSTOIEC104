#include<stdio.h>
#include<stdlib.h>
int main()
{
FILE *fp;
int response=0,mid,sid;
char command[100];
fp= popen("pidof odissa_104","r");
fscanf(fp,"%d",&response);
pclose(fp);
printf("pid=%d\n",response);
if(response > 2)
{
	printf("its running..\n");
	fp=popen("cat /home/root/runnning.txt","r");
	fscanf(fp,"%d",&mid);
	pclose(fp);
	printf("mid=%d\n",mid);
	if(mid == 0)
	{
		sprintf(command,"kill -9 %d",response);
		system(command);
		system("killall odissa_104");
		sleep(2);
		system("/home/root/odissa_104 &");
	}
	else
	{
		system("echo \"0\" > /home/root/runnning.txt");
	}
} 
else
{
system("/home/root/odissa_104 &");
}
response=0;
sleep(1);
fp= popen("pidof odissa_newscreen","r");
fscanf(fp,"%d",&response);
pclose(fp);
printf("pid=%d\n",response);
if(response > 2)
{
	printf("its running..\n");
	printf("its running..\n");
	fp=popen("cat /home/root/screenrun.txt","r");
	fscanf(fp,"%d",&sid);
	pclose(fp);
	printf("mid=%d\n",sid);
	if(sid == 0)
	{
		sprintf(command,"kill -9 %d",response);
		system(command);
		system("killall odissa_newscreen");
		sleep(2);
		system("/home/root/odissa_newscreen &");
	}
	else
	{
		system("echo \"0\" > /home/root/screenrun.txt");
	}
}
else
{
system("/home/root/odissa_newscreen &");
}
}
