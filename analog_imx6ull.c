#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>

int main()
{
	FILE *fp;
	char command[300];
	float x1[160];
	int i=0;
	float slope,xmin,xmax,b_in,ymin,ymax,result,result1,x=0,cry=0.0;
	//4-20mA
	// xmin=2657.85;
	// xmax=1063.00;

	//0-5V
	xmin=2920.5;
	xmax=1190.5;
	fp=popen("cat /home/root/ai1.txt","r");
	fscanf(fp,"%f|%f",&ymin,&ymax);
	pclose(fp);
	printf("ymin=%f,ymax=%f\n",ymin,ymax);
	slope=(ymax-ymin)/(xmax-xmin);
	b_in=ymin-(xmin*slope);
	printf("slope=%f b_in %f\n",slope,b_in);
	for(i=0;i<150;i++)
	{
		fp=popen(" cat /sys/bus/iio/devices/iio\\:device0/in_voltage0_raw ","r");//analog2	AI-2
		fscanf(fp,"%f",&x1[i]);
		pclose(fp);
		x=x+x1[i];	
	}
	x=(x/150);
	printf("X=%f\n",x);
	result1=x*slope+b_in +cry ;
	printf("%.2f \n",result1);
	fp=popen("cat /home/root/ai.txt","r");
	fscanf(fp,"%f|%f",&ymin,&ymax);
	pclose(fp);
	printf("ymin=%f,ymax=%f\n",ymin,ymax);
	slope=(ymax-ymin)/(xmax-xmin);
	b_in=ymin-(xmin*slope);
	printf("slope=%f b_in %f\n",slope,b_in);
	for(i=0;i<150;i++)
	{
		fp=popen(" cat /sys/bus/iio/devices/iio\\:device0/in_voltage9_raw ","r");//analog1	AI-1
		fscanf(fp,"%f",&x1[i]);
		pclose(fp);
		x=x+x1[i];	
	}
	x=(x/150);
	printf("X=%f\n",x);
	result=x*slope+b_in +cry ;
	printf("%.2f \n",result);
	sprintf(command,"echo -n \"%.2f|%.2f\" > /home/root/andata.txt",result,result1);
	system(command);
	sleep(1);
	
}
