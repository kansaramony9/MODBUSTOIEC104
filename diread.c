#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int main()
{
	FILE *fp,*fp1;
	int i=0,j=0;;
	char buffer[200],temp[10],newbuf[200];
	char data[100];
	char gpio[][5]={"0","0","130","85","86","92","53","50","166","51","7","8"};//old board and  imx6
	//char gpio[][5]={"0","0","0","0","0","84","85","86","87","53","50","166","51","7","8"};//vf 50 old board
	//char gpio[][4]={"0","0","0","0","0","34","15","35","52","53","50","166","51","7","8"};//imx6 on telit or direct viola board
	int rowid,mapid,count=0,dble,dble1,mapidold;
	int gpiovalue=0,gpiovalue1=0;
	fp= popen("sqlite3 /www/pages/iec104/db/iec104 'select rowid,map from card where map>0 and rowid>=3'","r");
	while(fgets(temp,sizeof(temp),fp)!=0)
	{
		strcat(data,temp);
	}	
	pclose(fp);




	
	//data[strlen(data)-1]='\0';
	printf("data=%s\n",data);
	while(1)
	{
		for(i=0;data[i]!='\0';i++,j++)
		{	
			temp[j] = data[i];
			//printf("data[i]=%c\n",data[i]);
			if(temp[j]== '\n')
			{				
				temp[j]='\0';	
				printf("\n========================\n");
				printf("Str %d = %s\n",i,temp);	
				sscanf(temp,"%d|%d",&rowid,&mapid);
				sprintf(buffer,"sqlite3 /www/pages/iec104/db/iec104 \'select count(*) from card where map=%d\'",mapid);
				fp1= popen(buffer,"r");
				fscanf(fp1,"%d",&count);
				pclose(fp1);
				printf("count=%d\n",count);
				if(count==1)
				{
					sprintf(newbuf,"cat /sys/class/gpio/gpio%s/value",gpio[rowid]);
					fp1= popen(newbuf,"r");
					fscanf(fp1,"%d",&gpiovalue);
					pclose(fp1);
					printf("single=%d\n",gpiovalue);
					if(gpiovalue==1)
					{
						sprintf(newbuf,"echo  -n \"0\" > /www/pages/iec104/data_text/%d.txt",mapid);
						system(newbuf);
					}
					else
					{
						sprintf(newbuf,"echo  -n \"1\" > /www/pages/iec104/data_text/%d.txt",mapid);
						system(newbuf);	
					}
					sprintf(newbuf,"echo  -n \"0\" > /home/root/nt%d.txt",mapid);
					system(newbuf);	
				}	
				else if(count == 2 )
				{
					sprintf(buffer,"sqlite3 /www/pages/iec104/db/iec104 \'select rowid from card where map=%d order by rowid asc limit 1\'",mapid);
					fp1= popen(buffer,"r");
					fscanf(fp1,"%d",&dble);
					pclose(fp1);
					sprintf(buffer,"sqlite3 /www/pages/iec104/db/iec104 \'select rowid from card where map=%d order by rowid desc limit 1\'",mapid);
					fp1= popen(buffer,"r");
					fscanf(fp1,"%d",&dble1);
					pclose(fp1);
					printf("%d %d\n",dble,dble1);
					sprintf(newbuf,"cat /sys/class/gpio/gpio%s/value",gpio[dble]);
					fp1= popen(newbuf,"r");
					fscanf(fp1,"%d",&gpiovalue);
					pclose(fp1);
					sprintf(newbuf,"cat /sys/class/gpio/gpio%s/value",gpio[dble1]);
					fp1= popen(newbuf,"r");
					fscanf(fp1,"%d",&gpiovalue1);
					pclose(fp1);
					if(gpiovalue ==1 && gpiovalue1 ==1)
					{
						dble=0;
					}
					else if(gpiovalue==1 && gpiovalue1==0)
					{
						dble=2;
					}
					else if(gpiovalue==0 && gpiovalue1==1)
					{
						dble=1;
					}
					else if(gpiovalue == 0 && gpiovalue1 ==0)
					{
						dble=3;
					}	
					printf("double=%d\n",dble);
					sprintf(newbuf,"echo  -n \"%d\" > /www/pages/iec104/data_text/%d.txt",dble,mapid);
					system(newbuf);
					sprintf(newbuf,"echo  -n \"0\" > /home/root/nt%d.txt",mapid);
					system(newbuf);	
				}	
				j=-1;
				memset(temp,0,sizeof(temp));		
			}
		
		}
		printf("for loop end..\n");
		sleep(1);
	}

}
