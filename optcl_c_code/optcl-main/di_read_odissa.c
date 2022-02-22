#include<stdio.h>
#include<string.h>
#include<stdlib.h>
int main(int argc,char *argv[])
{
char command[100],buffer[25],out_buffer[25],file_write[250];
int c,i,j;
int di_value;
char t1,t2;
FILE *fp;  
sprintf(command,"i2cget -y 2 0x%s 0x10 w",argv[1]);
fp=popen(command,"r");
fscanf(fp,"%x",&di_value);
pclose(fp);	
for (c = 15,i=0; c >= 0; c--,i++)
{
	sprintf(&buffer[i],"%d",(di_value >> c)&1);				
}
//printf("%s",buffer);
for(c=0,i=0,j=0;c<8;c++,j++)
{
t1=buffer[i];
t2= buffer[++i];
++i;
	if(t1=='0' &&t2=='0')
	{
		out_buffer[j]='0';
		j++;
		out_buffer[j]=',';
	}
	else if(t1=='1' &&t2=='0')
	{
		out_buffer[j]='2';
		j++;
		out_buffer[j]=',';
	}
	else if(t1=='0' && t2=='1')
	{
		out_buffer[j]='1';
		j++;
		out_buffer[j]=',';
	}
	else
	{
		out_buffer[j]=',';
		j++;
		out_buffer[j]=',';
	}
}
out_buffer[j]='\0';
sprintf(file_write,"echo -n \"%s\" > /home/root/%s.txt",out_buffer,argv[1]);
system(file_write);
return 0;
}
