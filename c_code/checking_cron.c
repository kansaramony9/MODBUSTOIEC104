#include<stdio.h>
#include<stdlib.h>
int main()
{
FILE *fp;
int response,mid;
char command[100];
fp= popen("pgrep multi_server","r");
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
		system("killall multi_server");
		sleep(2);
		system("/home/root/multi_server &");
	}
	else
	{
		system("echo \"0\" > /home/root/runnning.txt");
	}
} 
else
{
system("/home/root/multi_server &");
}
response=0;
/////////////////////////////////////////////////
fp= popen("pgrep sqlite_modbus","r");
fscanf(fp,"%d",&response);
pclose(fp);
printf("pid=%d\n",response);
if(response > 2)
{
	printf("its running..\n");	
} 
else
{
system("/home/root/sqlite_modbus &");
}
response=0;
////////////////////////////////////////////////
fp= popen("pgrep didata","r");
fscanf(fp,"%d",&response);
pclose(fp);
printf("pid=%d\n",response);
if(response > 2)
{
	printf("its running..\n");	
} 
else
{
system("/home/root/didata &");
}
response =0;
///////////////////////////////////////////
fp= popen("pgrep airead","r");
fscanf(fp,"%d",&response);
pclose(fp);
printf("pid=%d\n",response);
if(response > 2)
{
	printf("its running..\n");	
} 
else
{
system("/home/root/airead &");
}
}
