#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include "iec60870_slave.h"
#include "cs104_slave.h"
#include "hal_thread.h"
#include "hal_time.h"
static bool running = true;
//unsigned short	int dinew[5],diold[5];
uint16_t periodicAlert,periodicData,Activeconnection;
static CS101_AppLayerParameters appLayerParameters;
static CS104_APCIParameters conParameters;
static CS104_Slave slave;
void
sigint_handler(int signalId)
{
    running = false;
}
void sigalarm_handler(int sig)
{
FILE *fperiodic,*fperiodic1;
float value;
signed short int svalue;
char buf[600],temp[50],command2[150],data[250];
short unsigned int i = 0 ,j = 0,k = 0;
int mapid = 0,masdu = 0,objadd = 0,points = 0,grp = 0,device=0,period=0,dvalue=0;
CS101_ASDU newAsdu ;
InformationObject io ;
struct sCP56Time2a newTime;
struct sCP24Time2a  newTime1;
        CP56Time2a_createFromMsTimestamp(&newTime, Hal_getTimeInMs());
		newTime.encodedValue[2]=newTime.encodedValue[2]+30;
		if(newTime.encodedValue[2]>=60)
		{
		newTime.encodedValue[2]=newTime.encodedValue[2]-60;
		newTime.encodedValue[3]=newTime.encodedValue[3]+1;
		}
		newTime.encodedValue[3]=newTime.encodedValue[3]+5;
		if(newTime.encodedValue[3]>=24)
		{
		newTime.encodedValue[3]=newTime.encodedValue[3]-24;
		newTime.encodedValue[4]=newTime.encodedValue[4]+1;
		}
		// printf("%02i %02i %02i %02i %02i %02i %02i \n",newTime.encodedValue[0],newTime.encodedValue[1],newTime.encodedValue[2],newTime.encodedValue[3],newTime.encodedValue[4],newTime.encodedValue[5],newTime.encodedValue[6]);
		newTime1.encodedValue[0]=newTime.encodedValue[0];
		newTime1.encodedValue[1]=newTime.encodedValue[1];
		newTime1.encodedValue[2]=newTime.encodedValue[2];
		fperiodic1 = fopen("/www/pages/iec104/data_text/iec104string.txt","r");
		if(fperiodic1 == NULL)
		{
			// printf("data is not fetching..\n");
		}
		else
		{
		while(fgets(data,sizeof(data),fperiodic1) != 0)
		{
		io=0;
		// printf("data=%s\n",data);
		sscanf(data,"%d|%d|%d|%d|%d|%d|%d",&mapid,&masdu,&objadd,&points,&grp,&device,&period);
		// printf("%d|%d|%d|%d|%d|%d|%d\n",mapid,masdu,objadd,points,grp,device,period);
    	sprintf(command2,"/www/pages/iec104/data_text/nt%d.txt",mapid);
    	fperiodic = fopen(command2,"r");
    	fscanf(fperiodic,"%d",&dvalue);
    	fclose(fperiodic);
    	// // printf("period=%d \n",period);
		switch(masdu)
			{
			case 1://single point with out time tag

					sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
					fperiodic = popen(command2,"r");
					if(fperiodic == NULL)
					{
                    // printf("data not fetched from map point = %d",mapid);
                    pclose(fperiodic);
                    }
                    else
                    {
                    	fgets(buf,sizeof(buf),fperiodic);
                    	pclose(fperiodic);
                    	// printf("single =%s\n",buf);
                    	k=0;
                    	if(strlen(buf) >= 1 && period==1)
                    	{
                    		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                    		buf[strlen(buf)]=',';
                    		for(i=0,j=0;buf[i]!='\0';i++,j++)
                    		{
                    			temp[j]=buf[i];
                    			if(temp[j]==',')
                    			{
                    				temp[j]='\0';
                    				sscanf(temp,"%hd",&svalue);
                    				if(k==0)
                    				{
                    					io = (InformationObject) SinglePointInformation_create(NULL, objadd, svalue, IEC60870_QUALITY_GOOD);
                    					objadd++;
                    					CS101_ASDU_addInformationObject(newAsdu, io);
                    				}
                    				else
                    				{
                    					//CS101_ASDU_addInformationObject(newAsdu, io);
                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointInformation_create(( SinglePointInformation) io, objadd,svalue, IEC60870_QUALITY_GOOD));
                    					objadd++;
                    				}
                    				j=-1;
                    				k++;
                    			}
                    		}
                    		InformationObject_destroy(io);
                    		CS104_Slave_enqueueASDU(slave, newAsdu);
                    		CS101_ASDU_destroy(newAsdu);
                    	}
                    }
				break;
			case 2://single point with cp56time time tag

					sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
					fperiodic=popen(command2,"r");
					if(fperiodic == NULL)
					{
                    // printf("data not fetched from map point = %d",mapid);
                    pclose(fperiodic);
                    }
                    else
                    {
                    	fgets(buf,sizeof(buf),fperiodic);
                    	pclose(fperiodic);
                    	// printf("single =%s\n",buf);
                    	k=0;
                    	if(strlen(buf) >= 1 && period==1)
                    	{
                    		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                    		buf[strlen(buf)]=',';
                    		for(i=0,j=0;buf[i]!='\0';i++,j++)
                    		{
                    			temp[j]=buf[i];
                    			if(temp[j]==',')
                    			{
                    				temp[j]='\0';
                    				sscanf(temp,"%hd",&svalue);
                    				if(k==0)
                    				{
                    					io = (InformationObject) SinglePointWithCP56Time2a_create(NULL, objadd, svalue, IEC60870_QUALITY_GOOD,&newTime);
                    					objadd++;
                    					CS101_ASDU_addInformationObject(newAsdu, io);
                    				}
                    				else
                    				{
                    					//CS101_ASDU_addInformationObject(newAsdu, io);
                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointWithCP56Time2a_create(( SinglePointWithCP56Time2a) io, objadd,svalue, IEC60870_QUALITY_GOOD,&newTime));
                    					objadd++;
                    				}
                    				j=-1;
                    				k++;
                    			}
                    		}
                    		InformationObject_destroy(io);
                    		CS104_Slave_enqueueASDU(slave, newAsdu);
                    		CS101_ASDU_destroy(newAsdu);
                    	}
                    }
				break;
			case 3://single point with cp24time time tag
                    sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
					fperiodic = popen(command2,"r");
					if(fperiodic == NULL)
					{
                    // printf("data not fetched from map point = %d",mapid);
                    pclose(fperiodic);
                    }
                    else
                    {
                    	fgets(buf,sizeof(buf),fperiodic);
                    	pclose(fperiodic);
                    	// printf("single =%s\n",buf);
                    	k=0;
                    	if(strlen(buf) >= 1 && period==1)

                    	{
                    		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                    		buf[strlen(buf)]=',';
                    		for(i=0,j=0;buf[i]!='\0';i++,j++)
                    		{
                    			temp[j]=buf[i];
                    			if(temp[j]==',')
                    			{
                    				temp[j]='\0';
                    				sscanf(temp,"%hd",&svalue);
                    				if(k==0)
                    				{
                    					io = (InformationObject) SinglePointWithCP24Time2a_create(NULL, objadd, svalue, IEC60870_QUALITY_GOOD,&newTime1);
                    					objadd++;
                    					CS101_ASDU_addInformationObject(newAsdu, io);
                    				}
                    				else
                    				{
                    					//CS101_ASDU_addInformationObject(newAsdu, io);
                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointWithCP24Time2a_create(( SinglePointWithCP24Time2a) io, objadd,svalue, IEC60870_QUALITY_GOOD,&newTime1));
                    					objadd++;
                    				}
                    				j=-1;
                    				k++;
                    			}
                    		}
                    		InformationObject_destroy(io);
                    		CS104_Slave_enqueueASDU(slave, newAsdu);
                    		CS101_ASDU_destroy(newAsdu);
                    	}
                    }
				break;
			case 4://double point with out time tag
					sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
					fperiodic = popen(command2,"r");
					if(fperiodic == NULL)
					{
                    // printf("data not fetched from map point = %d",mapid);
                    pclose(fperiodic);
                    }
                    else
                    {
                    	fgets(buf,sizeof(buf),fperiodic);
                    	pclose(fperiodic);
                    	// printf("single =%s\n",buf);
                    	k=0;
                    	if(strlen(buf) >= 1&& period==1)
                    	{
                    		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                    		buf[strlen(buf)]=',';
                    		for(i=0,j=0;buf[i]!='\0';i++,j++)
                    		{
                    			temp[j]=buf[i];
                    			if(temp[j]==',')
                    			{
                    				temp[j]='\0';
                    				sscanf(temp,"%hd",&svalue);
                    				if(k==0)
                    				{
                    					io = (InformationObject) DoublePointInformation_create(NULL, objadd, svalue, IEC60870_QUALITY_GOOD);
                    					objadd++;
                    					CS101_ASDU_addInformationObject(newAsdu, io);
                    				}
                    				else
                    				{
                    					//CS101_ASDU_addInformationObject(newAsdu, io);
                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)DoublePointInformation_create(( DoublePointInformation) io, objadd,svalue, IEC60870_QUALITY_GOOD));
                    					objadd++;
                    				}
                    				j=-1;
                    				k++;
                    			}
                    		}
                    		InformationObject_destroy(io);
                    		CS104_Slave_enqueueASDU(slave, newAsdu);
                    		CS101_ASDU_destroy(newAsdu);
                    	}
                    }
				break;
			case 5://double point with cp56time time tag
					sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
					fperiodic = popen(command2,"r");
					if(fperiodic == NULL)
					{
                    // printf("data not fetched from map point = %d",mapid);
                    pclose(fperiodic);
                    }
                    else
                    {
                    	fgets(buf,sizeof(buf),fperiodic);
                    	pclose(fperiodic);
                    	// printf("single =%s\n",buf);
                    	k=0;
                    	if(strlen(buf) >= 1&& period==1)
                    	{
                    		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                    		buf[strlen(buf)]=',';
                    		for(i=0,j=0;buf[i]!='\0';i++,j++)
                    		{
                    			temp[j]=buf[i];
                    			if(temp[j]==',')
                        		{
                        			temp[j]='\0';
                        			sscanf(temp,"%hd",&svalue);
                        			if(k==0)
                        			{
                        				io = (InformationObject) DoublePointWithCP56Time2a_create(NULL, objadd, svalue, IEC60870_QUALITY_GOOD,&newTime);
                        				objadd++;
                        				CS101_ASDU_addInformationObject(newAsdu, io);
                        			}
                        			else
                        			{
                        				//CS101_ASDU_addInformationObject(newAsdu, io);
                        				CS101_ASDU_addInformationObject(newAsdu, (InformationObject)DoublePointWithCP56Time2a_create(( DoublePointWithCP56Time2a) io, objadd,svalue, IEC60870_QUALITY_GOOD,&newTime));

                        				objadd++;
                        			}
                        			j=-1;
                        			k++;
                        		}
                    		}
                    		InformationObject_destroy(io);
                    		CS104_Slave_enqueueASDU(slave, newAsdu);
                    		CS101_ASDU_destroy(newAsdu);
                    	}
                    }
				break;
			case 6://double point with cp24time time tag
					sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
					fperiodic = popen(command2,"r");
					if(fperiodic == NULL)
					{
                    // printf("data not fetched from map point = %d",mapid);
                    pclose(fperiodic);
                    }
                    else
                    {
                    	fgets(buf,sizeof(buf),fperiodic);
                    	pclose(fperiodic);
                    	// printf("single =%s\n",buf);
                    	k=0;
                    	if(strlen(buf) >= 1&& period==1)
                    	{
                    		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                    		buf[strlen(buf)]=',';
                    		for(i=0,j=0;buf[i]!='\0';i++,j++)
                    		{
                    			temp[j]=buf[i];
                    			if(temp[j]==',')
                    			{
                    				temp[j]='\0';
                    				sscanf(temp,"%hd",&svalue);
                    				if(k==0)
                    				{
                    					io = (InformationObject) DoublePointWithCP24Time2a_create(NULL, objadd, svalue, IEC60870_QUALITY_GOOD,&newTime1);
                    					objadd++;
                    					CS101_ASDU_addInformationObject(newAsdu, io);
                    				}
                    				else
                    				{
                    					//CS101_ASDU_addInformationObject(newAsdu, io);
                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)DoublePointWithCP24Time2a_create(( DoublePointWithCP24Time2a) io, objadd,svalue, IEC60870_QUALITY_GOOD,&newTime1));
                    					objadd++;
                    				}
                    				j=-1;
                    				k++;
                    			}
                    		}
                    		InformationObject_destroy(io);
                    		CS104_Slave_enqueueASDU(slave, newAsdu);
                    		CS101_ASDU_destroy(newAsdu);
                    	}
                    }

				break;
			case 7://Mesasurd scaled point with out time tag
				sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
				fperiodic = popen(command2,"r");
				if(fperiodic == NULL)
				{
                // printf("data not fetched from map point = %d",mapid);
                pclose(fperiodic);
                }
                else
                {
                	fgets(buf,sizeof(buf),fperiodic);
                	pclose(fperiodic);
                	// printf("single =%s\n",buf);
                	k=0;
                	if(strlen(buf) >= 1&& period==1)
                	{
                		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                		buf[strlen(buf)-1]=',';
                		for(i=0,j=0;buf[i]!='\0';i++,j++)
                		{
                			temp[j]=buf[i];
                			if(temp[j]==',')
                			{
                				temp[j]='\0';
                				sscanf(temp,"%f",&value);
                				if(k==0)
                				{
                					if(dvalue ==0)
                						io = (InformationObject) MeasuredValueScaled_create(NULL, objadd, value, IEC60870_QUALITY_GOOD);
                					else if(dvalue ==1)
                						io = (InformationObject) MeasuredValueScaled_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL);

                					objadd++;
                					CS101_ASDU_addInformationObject(newAsdu, io);

                				}
                				else
                				{
                					if(dvalue==0)
                					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueScaled_create(( MeasuredValueScaled) io, objadd,value, IEC60870_QUALITY_GOOD));
                					else if(dvalue ==1)
                    				CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueScaled_create(( MeasuredValueScaled) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL));
                					objadd++;
                				}
                				j=-1;
                				k++;
                			}
                		}
                		InformationObject_destroy(io);
                		CS104_Slave_enqueueASDU(slave, newAsdu);
                		CS101_ASDU_destroy(newAsdu);
                	}
                }
				break;
			case 8://Mesasurd scaled point with cp56time time tag
				sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
				fperiodic = popen(command2,"r");
				if(fperiodic == NULL)
				{
                // printf("data not fetched from map point = %d",mapid);
                pclose(fperiodic);
                }
                else
                {
                	fgets(buf,sizeof(buf),fperiodic);
                	pclose(fperiodic);
                	// printf("single =%s\n",buf);
                	k=0;
                	if(strlen(buf) >= 1&& period==1)
                	{
                		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                		buf[strlen(buf)-1]=',';
                		for(i=0,j=0;buf[i]!='\0';i++,j++)
                		{
                			temp[j]=buf[i];
                    		if(temp[j]==',')
                    		{
                    			temp[j]='\0';
                    			sscanf(temp,"%f",&value);
                    			if(k==0)
                    			{
                    				if(dvalue == 0)
                    					io = (InformationObject) MeasuredValueScaledWithCP56Time2a_create(NULL, objadd, value, IEC60870_QUALITY_GOOD,&newTime);
                    				else if(dvalue == 1)
                    					io = (InformationObject) MeasuredValueScaledWithCP56Time2a_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL,&newTime);

                    				objadd++;
                    				CS101_ASDU_addInformationObject(newAsdu, io);
                    			}
                    			else
                    			{
                    				if(dvalue == 0)
                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueScaledWithCP56Time2a_create(( MeasuredValueScaledWithCP56Time2a) io, objadd,value, IEC60870_QUALITY_GOOD,&newTime));
                    				else if(dvalue ==1)
                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueScaledWithCP56Time2a_create(( MeasuredValueScaledWithCP56Time2a) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL,&newTime));
                    				objadd++;
                    			}
                    			j=-1;
                    			k++;
                    		}
                		}
                		InformationObject_destroy(io);
                		CS104_Slave_enqueueASDU(slave, newAsdu);
                		CS101_ASDU_destroy(newAsdu);
                	}
                }
				break;
			case 9://Mesasurd scaled point with cp24time time tag
				sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
				fperiodic = popen(command2,"r");
				if(fperiodic == NULL)
				{
					// printf("data not fetched from map point = %d",mapid);
					pclose(fperiodic);
                }
                else
                {
                	fgets(buf,sizeof(buf),fperiodic);
                	pclose(fperiodic);
                	// printf("single =%s\n",buf);
                	k=0;
                	if(strlen(buf) >= 1&& period==1)
                	{
                		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                		buf[strlen(buf)-1]=',';
                		for(i=0,j=0;buf[i]!='\0';i++,j++)
                		{
                			temp[j]=buf[i];
                			if(temp[j]==',')
                			{
                				temp[j]='\0';
                				sscanf(temp,"%f",&value);
                				if(k==0)
                				{
                					if(dvalue == 0)
                						io = (InformationObject) MeasuredValueScaledWithCP24Time2a_create(NULL, objadd, value, IEC60870_QUALITY_GOOD,&newTime1);
                					else if(dvalue == 1)
                						io = (InformationObject) MeasuredValueScaledWithCP24Time2a_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL,&newTime1);
                					objadd++;
                					CS101_ASDU_addInformationObject(newAsdu, io);
                				}
                				else
                				{
                					if(dvalue == 0)
                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueScaledWithCP24Time2a_create(( MeasuredValueScaledWithCP24Time2a) io, objadd,value, IEC60870_QUALITY_GOOD,&newTime1));
                					else if(dvalue == 1)
                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueScaledWithCP24Time2a_create(( MeasuredValueScaledWithCP24Time2a) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL,&newTime1));

                					objadd++;
                				}
                				j=-1;
                				k++;
                			}
                		}
                		InformationObject_destroy(io);
                		CS104_Slave_enqueueASDU(slave, newAsdu);
                		CS101_ASDU_destroy(newAsdu);
                	}
                }
               	break;
			case 10	://Mesasurd short (float) point with out time tag
				// printf("10.\n");
				sprintf(command2,"cat /www/pages/iec104/data_text/%d.txt",objadd);
				fperiodic = popen(command2,"r");
				if(fperiodic == NULL)
				{
					// printf("data not fetched from map point = %d",mapid);
					pclose(fperiodic);
                }
                else
                {
                	fgets(buf,sizeof(buf),fperiodic);
                	pclose(fperiodic);
                	// printf("single =%s\n",buf);
                	k=0;
                	if(strlen(buf) >= 1 && period==1)
                	{
                		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                		buf[strlen(buf)-1]=',';
                		for(i=0,j=0;buf[i]!='\0';i++,j++)
                		{
                			temp[j]=buf[i];
                			if(temp[j]==',')
                			{
                				temp[j]='\0';
                				sscanf(temp,"%f",&value);
                				// printf("value=%f\n",value);
                				if(k==20)
                				{
                					InformationObject_destroy(io);
                					CS104_Slave_enqueueASDU(slave, newAsdu);
                					CS101_ASDU_destroy(newAsdu);
                					k=0;
                					newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                				}
                				if(k==0)
                				{
                					if(dvalue==0)
                						io = (InformationObject) MeasuredValueShort_create(NULL, objadd, value, IEC60870_QUALITY_GOOD);
                					else if(dvalue==1)
                						io = (InformationObject) MeasuredValueShort_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL);
                					objadd++;
                					CS101_ASDU_addInformationObject(newAsdu, io);
                				}
                				else
                				{
                					//CS101_ASDU_addInformationObject(newAsdu, io);
                					if(dvalue==0)
                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueShort_create(( MeasuredValueShort) io, objadd,value, IEC60870_QUALITY_GOOD));
                					else if(dvalue==1)
                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueShort_create(( MeasuredValueShort) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL));
                					objadd++;
                				}
                				j=-1;
                				k++;

                			}
                		}
                		InformationObject_destroy(io);
                		CS104_Slave_enqueueASDU(slave, newAsdu);
                		CS101_ASDU_destroy(newAsdu);
                	}
                }
				break;
			case 11://Mesasurd short (float) point with cp56time time tag
				sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
				fperiodic = popen(command2,"r");
				if(fperiodic == NULL)
				{
					// printf("data not fetched from map point = %d",mapid);
					pclose(fperiodic);
                }
                else
                {
                	fgets(buf,sizeof(buf),fperiodic);
                	pclose(fperiodic);
                	// printf("single =%s\n",buf);
                	k=0;
                	if(strlen(buf) >= 1&& period==1)
                	{
                		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                		buf[strlen(buf)-1]='\0';
                		for(i=0,j=0;buf[i]!='\0';i++,j++)
                		{
                			temp[j]=buf[i];
                			if(temp[j]==',')
                			{
                				temp[j]='\0';
                				sscanf(temp,"%f",&value);
                    			// printf("value=%f\n",value);
                    			if(k==0)
                    			{
                    				if(dvalue==0)
                    				io = (InformationObject) MeasuredValueShortWithCP56Time2a_create(NULL, objadd, value, IEC60870_QUALITY_GOOD,&newTime);
                    				else if(dvalue ==1)
                    					io = (InformationObject) MeasuredValueShortWithCP56Time2a_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL,&newTime);
                    				objadd++;
                    				CS101_ASDU_addInformationObject(newAsdu, io);
                    			}
                    			else
                    			{
                    				if(dvalue==0)
                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueShortWithCP56Time2a_create(( MeasuredValueShortWithCP56Time2a) io, objadd,value, IEC60870_QUALITY_GOOD,&newTime));
                    				else if(dvalue==1)
                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueShortWithCP56Time2a_create(( MeasuredValueShortWithCP56Time2a) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL,&newTime));
                    				objadd++;
                    			}
                    			j=-1;
                    			k++;
                			}
                		}
                		InformationObject_destroy(io);
                		CS104_Slave_enqueueASDU(slave, newAsdu);
                		CS101_ASDU_destroy(newAsdu);
                	}
                }
				break;
			case 12://Mesasurd short (float) point with cp24time time tag
				sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
				fperiodic = popen(command2,"r");
				if(fperiodic == NULL)
				{
					// printf("data not fetched from map point = %d",mapid);
					pclose(fperiodic);
                }
                else
                {
                	fgets(buf,sizeof(buf),fperiodic);
                	pclose(fperiodic);
                	// printf("single =%s\n",buf);
                	k=0;
                	if(strlen(buf) >= 1&& period==1)
                	{
                		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                		k=0;
                		buf[strlen(buf)-1]=',';
                		for(i=0,j=0;buf[i]!='\0';i++,j++)
                		{
                			temp[j]=buf[i];
                			if(temp[j]==',')
                			{
                				temp[j]='\0';
                				sscanf(temp,"%f",&value);
                				if(k==0)
                				{
                					if(dvalue==0)
                						io = (InformationObject) MeasuredValueShortWithCP24Time2a_create(NULL, objadd, value, IEC60870_QUALITY_GOOD,&newTime1);
                					else if(dvalue==1)
                						io = (InformationObject) MeasuredValueShortWithCP24Time2a_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL,&newTime1);
                					objadd++;
                					CS101_ASDU_addInformationObject(newAsdu, io);
                				}
                				else
                				{
                					if(dvalue==0)
                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueShortWithCP24Time2a_create(( MeasuredValueShortWithCP24Time2a) io, objadd,value, IEC60870_QUALITY_GOOD,&newTime1));
                					else if(dvalue==1 )
                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueShortWithCP24Time2a_create(( MeasuredValueShortWithCP24Time2a) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL,&newTime1));
                					objadd++;
                				}
                				j=-1;
                				k++;
                			}
                		}
                		InformationObject_destroy(io);
                		CS104_Slave_enqueueASDU(slave, newAsdu);
                		CS101_ASDU_destroy(newAsdu);
                	}
                }
                break;
			case 13://Mesasurd normalized point with out time tag
				sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
				fperiodic = popen(command2,"r");
				if(fperiodic == NULL)
				{
                // printf("data not fetched from map point = %d",mapid);
                pclose(fperiodic);
                }
                else
                {
                	fgets(buf,sizeof(buf),fperiodic);
                	pclose(fperiodic);
                	// printf("single =%s\n",buf);
                	k=0;
                	if(strlen(buf) >= 1&& period==1)
                	{
                		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                		buf[strlen(buf)-1]='\0';
                		for(i=0,j=0;buf[i]!='\0';i++,j++)
                		{
                			temp[j]=buf[i];
                			if(temp[j]==',')
                			{
                				temp[j]='\0';
                				sscanf(temp,"%f",&value);
                				if(k==0)
                				{
                					if(dvalue==0)
                						io = (InformationObject) MeasuredValueNormalized_create(NULL, objadd, value, IEC60870_QUALITY_GOOD);
                					else if(dvalue ==1 )
                						io = (InformationObject) MeasuredValueNormalized_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL);
                					objadd++;
                					CS101_ASDU_addInformationObject(newAsdu, io);
                				}
                				else
                				{
                					//CS101_ASDU_addInformationObject(newAsdu, io);
                					if(dvalue==0)
                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueNormalized_create(( MeasuredValueNormalized) io, objadd,value, IEC60870_QUALITY_GOOD));
                					else if(dvalue ==1)
                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueNormalized_create(( MeasuredValueNormalized) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL));
                					objadd++;
                				}
                				j=-1;
                				k++;
                			}
                		}
                		InformationObject_destroy(io);
                		CS104_Slave_enqueueASDU(slave, newAsdu);
                		CS101_ASDU_destroy(newAsdu);
                	}
                }
				break;
			case 14://Mesasurd normalized point with cp56time time tag
				sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
				fperiodic = popen(command2,"r");
				if(fperiodic == NULL)
				{
					// printf("data not fetched from map point = %d",mapid);
					pclose(fperiodic);
                }
                else
                {
                	fgets(buf,sizeof(buf),fperiodic);
                	pclose(fperiodic);
                	// printf("single =%s\n",buf);
                	k=0;
                	if(strlen(buf) >= 1&& period==1)
                	{
                		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);;
                		buf[strlen(buf)-1]=',';
                		for(i=0,j=0;buf[i]!='\0';i++,j++)
                		{
                			temp[j]=buf[i];
                			if(temp[j]==',')
                			{
                				temp[j]='\0';
                				sscanf(temp,"%f",&value);
                				if(k==0)
                				{
                					if(dvalue==0)
                						io = (InformationObject) MeasuredValueNormalizedWithCP56Time2a_create(NULL, objadd, value, IEC60870_QUALITY_GOOD,&newTime);
                					else if(dvalue==1)
                						io = (InformationObject) MeasuredValueNormalizedWithCP56Time2a_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL,&newTime);

                					objadd++;
                					CS101_ASDU_addInformationObject(newAsdu, io);
                				}
                				else
                				{
                					if(dvalue ==0)
                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueNormalizedWithCP56Time2a_create(( MeasuredValueNormalizedWithCP56Time2a) io, objadd,value, IEC60870_QUALITY_GOOD,&newTime));
                					else if(dvalue ==0)
                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueNormalizedWithCP56Time2a_create(( MeasuredValueNormalizedWithCP56Time2a) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL,&newTime));
                					objadd++;
                				}
                				j=-1;
                				k++;
                			}
                		}
                		InformationObject_destroy(io);
                		CS104_Slave_enqueueASDU(slave, newAsdu);
                		CS101_ASDU_destroy(newAsdu);
                	}
                }
               	break;
			case 15://Mesasurd normalized point with cp24time time tag
				sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
				fperiodic = popen(command2,"r");
				if(fperiodic == NULL)
				{
					// printf("data not fetched from map point = %d",mapid);
					pclose(fperiodic);
                }
                else
                {
                	fgets(buf,sizeof(buf),fperiodic);
                	pclose(fperiodic);
                	// printf("single =%s\n",buf);
                	k=0;
                	if(strlen(buf) >= 1&& period==1)
                	{
                		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                		buf[strlen(buf)]=',';
                		for(i=0,j=0;buf[i]!='\0';i++,j++)
                		{
                			temp[j]=buf[i];
                			if(temp[j]==',')
                			{
                				temp[j]='\0';
                				sscanf(temp,"%f",&value);
                				if(k==0)
                				{
                					if(dvalue==0)
                						io = (InformationObject) MeasuredValueNormalizedWithCP24Time2a_create(NULL, objadd, value, IEC60870_QUALITY_GOOD,&newTime1);
                					else if(dvalue==1)
                						io = (InformationObject) MeasuredValueNormalizedWithCP24Time2a_create(NULL, objadd, value, IEC60870_QUALITY_GOOD,&newTime1);
                					objadd++;
                					CS101_ASDU_addInformationObject(newAsdu, io);
                				}
                				else
                				{
                					//CS101_ASDU_addInformationObject(newAsdu, io);
                					if(dvalue ==0)
                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueNormalizedWithCP24Time2a_create(( MeasuredValueNormalizedWithCP24Time2a) io, objadd,value, IEC60870_QUALITY_GOOD,&newTime1));
                					else if(dvalue== 1)
                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueNormalizedWithCP24Time2a_create(( MeasuredValueNormalizedWithCP24Time2a) io, objadd,value, IEC60870_QUALITY_GOOD,&newTime1));
                					objadd++;
                				}
                				j=-1;
                				k++;
                			}
                		}
                		InformationObject_destroy(io);
                		CS104_Slave_enqueueASDU(slave, newAsdu);
                		CS101_ASDU_destroy(newAsdu);
                	}
                }
				break;
			case 16://bitstring32 point with out time tag
				sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
				fperiodic = popen(command2,"r");
				if(fperiodic == NULL)
				{
					// printf("data not fetched from map point = %d",mapid);
					pclose(fperiodic);
                }
                else
                {
                	fgets(buf,sizeof(buf),fperiodic);
                	pclose(fperiodic);
                	// printf("single =%s\n",buf);
                	k=0;
                	if(strlen(buf) >= 1&& period==1)
                	{
                		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                		buf[strlen(buf)]=',';
                		for(i=0,j=0;buf[i]!='\0';i++,j++)
                		{
                			temp[j]=buf[i];
                			if(temp[j]==',')
                			{
                				temp[j]='\0';
                				sscanf(temp,"%f",&value);
                				if(k==0)
                				{

                					io = (InformationObject) BitString32_create(NULL, objadd, value);
                					objadd++;
                					CS101_ASDU_addInformationObject(newAsdu, io);
                				}
                				else
                				{
                					//CS101_ASDU_addInformationObject(newAsdu, io);
                					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)BitString32_create(( BitString32) io, objadd,value));
                					objadd++;
                				}
                				j=-1;
                				k++;
                			}
                		}
                		InformationObject_destroy(io);
                		CS104_Slave_enqueueASDU(slave, newAsdu);
                		CS101_ASDU_destroy(newAsdu);
                	}
                }
				break;
			case 17://bitstring32 point with cp56time time tag
				sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
				fperiodic = popen(command2,"r");
				if(fperiodic == NULL)
				{
					// printf("data not fetched from map point = %d",mapid);
                	pclose(fperiodic);
                }
                else
                {
                	fgets(buf,sizeof(buf),fperiodic);
                	pclose(fperiodic);
                	// printf("single =%s\n",buf);
                	k=0;
                	if(strlen(buf) >= 1&& period==1)
                	{
                		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                		buf[strlen(buf)-1]=',';
                		for(i=0,j=0;buf[i]!='\0';i++,j++)
                		{
                			temp[j]=buf[i];
                			if(temp[j]==',')
                			{
                				temp[j]='\0';
                				sscanf(temp,"%f",&value);
                				if(k==0)
                				{
                					io = (InformationObject) Bitstring32WithCP56Time2a_create(NULL, objadd, value,&newTime);
                					objadd++;
                					CS101_ASDU_addInformationObject(newAsdu, io);
                				}
                				else
                				{
                					//CS101_ASDU_addInformationObject(newAsdu, io);
                					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)Bitstring32WithCP56Time2a_create((Bitstring32WithCP56Time2a) io, objadd,value,&newTime));
                					objadd++;
                				}
                				j=-1;
                				k++;
                			}
                		}
                		InformationObject_destroy(io);
                		CS104_Slave_enqueueASDU(slave, newAsdu);
                		CS101_ASDU_destroy(newAsdu);
                	}
                }
				break;
			case 18://bitstring32 point with cp24time time tag
				sprintf(command2,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
				fperiodic = popen(command2,"r");
				if(fperiodic == NULL)
				{
					// printf("data not fetched from map point = %d",mapid);
					pclose(fperiodic);
                }
                else
                {
                	fgets(buf,sizeof(buf),fperiodic);
                	pclose(fperiodic);
                	// printf("single =%s\n",buf);
                	k=0;
                	if(strlen(buf) >= 1&& period==1)
                	{
                		newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
                		buf[strlen(buf)]='\0';
                		for(i=0,j=0;buf[i]!='\0';i++,j++)
                		{
                			temp[j]=buf[i];
                			if(temp[j]==',')
                			{
                				temp[j]='\0';
                				sscanf(temp,"%f",&value);
                				if(k==0)
                				{
                					io = (InformationObject) Bitstring32WithCP24Time2a_create(NULL, objadd, value,&newTime1);
                					objadd++;
                					CS101_ASDU_addInformationObject(newAsdu, io);
                				}
                				else
                				{
                					//CS101_ASDU_addInformationObject(newAsdu, io);
                					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)Bitstring32WithCP24Time2a_create(( Bitstring32WithCP24Time2a) io, objadd,value,&newTime1));
                					objadd++;
                				}
                				j=-1;
                				k++;
                			}
                		}
                		InformationObject_destroy(io);
                		CS104_Slave_enqueueASDU(slave, newAsdu);
                		CS101_ASDU_destroy(newAsdu);
                	}
                }
				break;
			default:
			// printf("dont know what to do\n");
			break;
			}
		memset(buf,0,sizeof(buf));
		}
        }
        fclose(fperiodic1);
signal(SIGALRM, sigalarm_handler);
alarm(periodicData);
}
void
printCP56Time2a(CP56Time2a time)
{
    // printf("%02i:%02i:%02i %02i/%02i/%04i", CP56Time2a_getHour(time),
                             CP56Time2a_getMinute(time),
                             CP56Time2a_getSecond(time),
                             CP56Time2a_getDayOfMonth(time),
                             CP56Time2a_getMonth(time) + 1,
                             CP56Time2a_getYear(time) + 2000);
}

static bool
clockSyncHandler (void* parameter, IMasterConnection connection, CS101_ASDU asdu, CP56Time2a newTime)
{
	char command[120]= {0};
    // // printf("Process time sync command with time "); printCP56Time2a(newTime); printf("\n");
    sprintf(command,"timedatectl set-time \"20%02i-%02i-%02i %02i:%02i:%02i\"",newTime->encodedValue[6],newTime->encodedValue[5],newTime->encodedValue[4],newTime->encodedValue[3],newTime->encodedValue[2],  CP56Time2a_getSecond(newTime));
    // //printf("commad=%s\n",command);
    system(command);
    return true;
}

static bool
interrogationHandler(void* parameter, IMasterConnection connection, CS101_ASDU asdu, uint8_t qoi)
{
// printf("Received interrogation for group %i\n", qoi);
FILE *fintero,*fintero1;
float value;
signed short int svalue;
char buf[600],temp[50],command1[150],data[250];
short unsigned int i=0,j=0,k=0;
int mapid=0,masdu=0,objadd=0,points=0,grp=0,dvalue=0,period;
InformationObject io;
CS101_ASDU newAsdu ;
struct sCP56Time2a newTime;
struct sCP24Time2a  newTime1;
    if (qoi>=20 && qoi <=36)
    { 	
		// printf("\n Inside if (qoi>=20 && qoi <=36) \n");

		//only handle station interrogation
		CS101_AppLayerParameters alParams = IMasterConnection_getApplicationLayerParameters(connection);
		IMasterConnection_sendACT_CON(connection, asdu, false);
		CP56Time2a_createFromMsTimestamp(&newTime, Hal_getTimeInMs());

		// printf("\n Inside if 1\n");
		newTime.encodedValue[2]=newTime.encodedValue[2]+30;
		if(newTime.encodedValue[2]>=60)
		{
		newTime.encodedValue[2]=newTime.encodedValue[2]-60;
		newTime.encodedValue[3]=newTime.encodedValue[3]+1;
		}
		// printf("\n Inside if 2\n");
		newTime.encodedValue[3]=newTime.encodedValue[3]+5;
		if(newTime.encodedValue[3]>=24)
		{
		newTime.encodedValue[3]=newTime.encodedValue[3]-24;
		newTime.encodedValue[4]=newTime.encodedValue[4]+1;
		}
		// printf("\n Inside if 3\n");

		// printf("%02i %02i %02i %02i %02i %02i %02i \n",newTime.encodedValue[0],newTime.encodedValue[1],newTime.encodedValue[2],newTime.encodedValue[3],newTime.encodedValue[4],newTime.encodedValue[5],newTime.encodedValue[6]);

		// printf("\n Inside if 4\n");

		newTime1.encodedValue[0]=newTime.encodedValue[0];
			newTime1.encodedValue[1]=newTime.encodedValue[1];
			newTime1.encodedValue[2]=newTime.encodedValue[2];
			fintero1 = fopen("/www/pages/iec104/data_text/iec104string.txt","r");

			// printf("\n Inside if 5\n");
		if(fintero1 == NULL)
		{
			// printf("data fetching is not done..\n");
			//pclose(fintero1);
		}
		else
		{
			while(fgets(data,sizeof(data),fintero1)!=0)
			{	io=0;
				// printf("data=%s\n",data);
				sscanf(data,"%d|%d|%d|%d|%d|%d",&mapid,&masdu,&objadd,&points,&grp,&period);
				// printf("%d|%d|%d|%d|%d|%d\n",mapid,masdu,objadd,points,grp,period);
				grp=grp+20;
				k=0;
				sprintf(command1,"/www/pages/iec104/data_text/nt%d.txt",mapid);
				fintero = fopen(command1,"r");
				fscanf(fintero,"%d",&dvalue);
				fclose(fintero);
				// printf("passes the interrro\n");
				memset(buf,0,sizeof(buf));

				switch(masdu)
				{
				case 1://single point without time
						if( qoi == grp || qoi == 20)
						{
						sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
						fintero = popen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",mapid);
							pclose(fintero);
		                }
		                else
		                {
		                    fgets(buf,sizeof(buf),fintero);
		                    pclose(fintero);
		                    // printf("single =%s\n",buf);
		                    k=0;
		                    if(strlen(buf) >= 1)
		                    {
		                    	if(qoi==20)
		                    	{
		                    		grp=20;
		                    	}
		                    	newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
		                    	buf[strlen(buf)]=',';
		                    	// printf("single =%s\n",buf);
		                    	for(i=0,j=0;buf[i]!='\0';i++,j++)
		                    	{
		                    		temp[j]=buf[i];
		                    		if(temp[j]==',')
		                    		{
		                    			temp[j]='\0';
		                    			sscanf(temp,"%hd",&svalue);
		                    			if(k==0)
		                    			{
		                    				io = (InformationObject) SinglePointInformation_create(NULL, objadd, svalue, IEC60870_QUALITY_GOOD);
		                    				objadd++;
		                    				CS101_ASDU_addInformationObject(newAsdu, io);
		                    			}
		                    			else
		                    			{
		                    				//CS101_ASDU_addInformationObject(newAsdu, io);
		                    				CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointInformation_create(( SinglePointInformation) io, objadd,svalue, IEC60870_QUALITY_GOOD));
		                    				objadd++;
		                    			}
		                    			j=-1;
		                    			k++;
		                    		}
		                    	}
		                    InformationObject_destroy(io);
		                    IMasterConnection_sendASDU(connection, newAsdu);
		                    CS101_ASDU_destroy(newAsdu);
		                    }
		                }
						}
				break;
			case 2://single point with cp56time time tag
					if(qoi == grp || qoi == 20)
					{
					sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
					fintero = popen(command1,"r");
					if(fintero == NULL)
					{
						// printf("data not fetched from map point = %d",mapid);
						pclose(fintero);
	                }
	                else
	                {
	                    fgets(buf,sizeof(buf),fintero);
	                    pclose(fintero);
	                    k=0;
	                    // printf("single =%s\n",buf);
	                    if(strlen(buf) >= 1)
	                    {
	                    	if(qoi==20)
	                    	{
	                    		grp=20;
	                    	}
	                    	newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
	                    	buf[strlen(buf)]=',';
	                        // printf("single =%s\n",buf);
	                    	for(i=0,j=0;buf[i]!='\0';i++,j++)
	                    	{
	                    		temp[j]=buf[i];

	                    		if(temp[j]==',')
	                    		{
	                    			temp[j]='\0';
	                    			sscanf(temp,"%hd",&svalue);
	                    			if(k==0)
	                    			{
	                    				io = (InformationObject) SinglePointWithCP56Time2a_create(NULL, objadd, svalue, IEC60870_QUALITY_GOOD,&newTime);
	                    				objadd++;
	                    				CS101_ASDU_addInformationObject(newAsdu, io);
	                    			}
	                    			else
	                    			{
	                    				//CS101_ASDU_addInformationObject(newAsdu, io);
	                    				CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointWithCP56Time2a_create(( SinglePointWithCP56Time2a) io, objadd,svalue, IEC60870_QUALITY_GOOD,&newTime));
	                    				objadd++;
	                    			}
	                    			j=-1;
	                    			k++;
	                    		}
	                    	}
	                    	InformationObject_destroy(io);
	                    	IMasterConnection_sendASDU(connection, newAsdu);
	                    	CS101_ASDU_destroy(newAsdu);
	                    }
	                }
					}
				break;
			case 3://single point with cp24time time tag
					if( qoi == grp || qoi == 20)
					{
						sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
						fintero = popen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",mapid);
							pclose(fintero);
						}
						else
						{
							fgets(buf,sizeof(buf),fintero);
							pclose(fintero);
							k=0;
							if(strlen(buf) >= 1)
							{
								if(qoi==20)
								{
									grp=20;
								}
								newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
								buf[strlen(buf)]=',';
								for(i=0,j=0;buf[i]!='\0';i++,j++)
								{
									temp[j]=buf[i];
									if(temp[j]==',')
									{
										temp[j]='\0';
										sscanf(temp,"%hd",&svalue);
										if(k==0)
										{
											io = (InformationObject) SinglePointWithCP24Time2a_create(NULL, objadd, svalue, IEC60870_QUALITY_GOOD,&newTime1);
											objadd++;
											CS101_ASDU_addInformationObject(newAsdu, io);
										}
										else
										{
											//CS101_ASDU_addInformationObject(newAsdu, io);
											CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointWithCP24Time2a_create(( SinglePointWithCP24Time2a) io, objadd,svalue, IEC60870_QUALITY_GOOD,&newTime1));
											objadd++;
										}
										j=-1;
										k++;
									}
								}
								InformationObject_destroy(io);
								IMasterConnection_sendASDU(connection, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
						}
					}
					break;
			case 4://double point with out time tag
					if( qoi == grp || qoi == 20)
					{
						sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
						fintero = popen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",mapid);
							pclose(fintero);
						}
						else
						{
							fgets(buf,sizeof(buf),fintero);
							pclose(fintero);
							k=0;
							if(strlen(buf) >= 1)
							{
								if(qoi==20)
								{
									grp=20;
								}
								newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
								buf[strlen(buf)]=',';
								// printf("double =%s\n",buf);
								for(i=0,j=0;buf[i]!='\0';i++,j++)
								{
									temp[j]=buf[i];
									if(temp[j]==',')
									{
										temp[j]='\0';
										sscanf(temp,"%hd",&svalue);
										if(k==0)
										{
											io = (InformationObject) DoublePointInformation_create(NULL, objadd, svalue, IEC60870_QUALITY_GOOD);
											objadd++;
											CS101_ASDU_addInformationObject(newAsdu, io);
										}
										else
										{
											//CS101_ASDU_addInformationObject(newAsdu, io);
											CS101_ASDU_addInformationObject(newAsdu, (InformationObject)DoublePointInformation_create(( DoublePointInformation) io, objadd,svalue, IEC60870_QUALITY_GOOD));
											objadd++;
										}
										j=-1;
										k++;
									}
								}
								InformationObject_destroy(io);
								IMasterConnection_sendASDU(connection, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
						}
					}
					break;
			case 5://double point with cp56time time tag
					if( qoi == grp || qoi == 20)
					{
						sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
						fintero = popen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",mapid);
							pclose(fintero);
						}
						else
						{
							fgets(buf,sizeof(buf),fintero);
							pclose(fintero);
							k=0;
							if(strlen(buf) >= 1)
							{
								if(qoi==20)
								{
									grp=20;
								}
								newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
								buf[strlen(buf)]=',';
								// printf("double =%s\n",buf);
								for(i=0,j=0;buf[i]!='\0';i++,j++)
								{
									temp[j]=buf[i];
									if(temp[j]==',')
									{
										temp[j]='\0';
										sscanf(temp,"%hd",&svalue);
										if(k==0)
										{
											io = (InformationObject) DoublePointWithCP56Time2a_create(NULL, objadd, svalue, IEC60870_QUALITY_GOOD,&newTime);
											objadd++;
											CS101_ASDU_addInformationObject(newAsdu, io);
										}
										else
										{
											//CS101_ASDU_addInformationObject(newAsdu, io);
											CS101_ASDU_addInformationObject(newAsdu, (InformationObject)DoublePointWithCP56Time2a_create(( DoublePointWithCP56Time2a) io, objadd,svalue, IEC60870_QUALITY_GOOD,&newTime));
											objadd++;
										}
										j=-1;
										k++;
									}
								}
								InformationObject_destroy(io);
								IMasterConnection_sendASDU(connection, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
						}
					}
	                break;
			case 6://double point with cp24time time tag
					if( qoi == grp || qoi == 20)
					{
						sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
						fintero = popen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",mapid);
							pclose(fintero);
						}
						else
						{
							fgets(buf,sizeof(buf),fintero);
							pclose(fintero);
							k=0;
							if(strlen(buf) >= 1)
							{
								if(qoi==20)
								{
									grp=20;
								}
								newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
								buf[strlen(buf)]=',';
								for(i=0,j=0;buf[i]!='\0';i++,j++)
								{
									temp[j]=buf[i];
									if(temp[j]==',')
									{
										temp[j]='\0';
										sscanf(temp,"%hd",&svalue);
										if(k==0)
										{
											io =(InformationObject) DoublePointWithCP24Time2a_create(NULL, objadd, svalue, IEC60870_QUALITY_GOOD,&newTime1);
											objadd++;
											CS101_ASDU_addInformationObject(newAsdu, io);
										}
										else
										{
											//CS101_ASDU_addInformationObject(newAsdu, io);
											CS101_ASDU_addInformationObject(newAsdu, (InformationObject)DoublePointWithCP24Time2a_create(( DoublePointWithCP24Time2a) io, objadd,svalue, IEC60870_QUALITY_GOOD,&newTime1));
											objadd++;
										}
										j=-1;
										k++;
									}
								}
								InformationObject_destroy(io);
								IMasterConnection_sendASDU(connection, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
						}
					}
					break;
			case 7://Mesasurd scale point with out time tag
					if( qoi == grp || qoi == 20)
					{
						sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
						fintero = popen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",mapid);
							pclose(fintero);
						}
						else
						{
							fgets(buf,sizeof(buf),fintero);
							pclose(fintero);
							k=0;
							if(strlen(buf) >= 1)
							{
								if(qoi==20)
								{
									grp=20;
								}
								newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
								buf[strlen(buf)-1]=',';
								for(i=0,j=0;buf[i]!='\0';i++,j++)
								{
									temp[j]=buf[i];
									if(temp[j]==',')
									{
										temp[j]='\0';
										sscanf(temp,"%f",&value);
		                				if(k==0)
		                				{
		                					if(dvalue ==0)
		                						io = (InformationObject) MeasuredValueScaled_create(NULL, objadd, value, IEC60870_QUALITY_GOOD);
		                					else if(dvalue ==1)
		                						io = (InformationObject) MeasuredValueScaled_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL);

		                					objadd++;
		                					CS101_ASDU_addInformationObject(newAsdu, io);

		                				}
		                				else
		                				{
		                					if(dvalue==0)
		                					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueScaled_create(( MeasuredValueScaled) io, objadd,value, IEC60870_QUALITY_GOOD));
		                					else if(dvalue ==1)
		                    				CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueScaled_create(( MeasuredValueScaled) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL));
		                					objadd++;
		                				}
										j=-1;
										k++;
									}
								}
								InformationObject_destroy(io);
								IMasterConnection_sendASDU(connection, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
						}
					}
				break;
			case 8://Mesasurd scale point with cp56time time tag
				if( qoi == grp || qoi == 20)
				{
					sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
					fintero = popen(command1,"r");
					if(fintero == NULL)
					{
						// printf("data not fetched from map point = %d",mapid);
						pclose(fintero);
					}
					else
					{
						fgets(buf,sizeof(buf),fintero);
						pclose(fintero);
						k=0;
						if(strlen(buf) >= 1)
						{
							if(qoi==20)
							{
								grp=20;
							}
							newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
							buf[strlen(buf)-1]=',';
							for(i=0,j=0;buf[i]!='\0';i++,j++)
							{
								temp[j]=buf[i];
								if(temp[j]==',')
								{
									temp[j]='\0';
									sscanf(temp,"%f",&value);
	                    			if(k==0)
	                    			{
	                    				if(dvalue == 0)
	                    					io = (InformationObject) MeasuredValueScaledWithCP56Time2a_create(NULL, objadd, value, IEC60870_QUALITY_GOOD,&newTime);
	                    				else if(dvalue == 1)
	                    					io = (InformationObject) MeasuredValueScaledWithCP56Time2a_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL,&newTime);

	                    				objadd++;
	                    				CS101_ASDU_addInformationObject(newAsdu, io);
	                    			}
	                    			else
	                    			{
	                    				if(dvalue == 0)
	                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueScaledWithCP56Time2a_create(( MeasuredValueScaledWithCP56Time2a) io, objadd,value, IEC60870_QUALITY_GOOD,&newTime));
	                    				else if(dvalue ==1)
	                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueScaledWithCP56Time2a_create(( MeasuredValueScaledWithCP56Time2a) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL,&newTime));
	                    				objadd++;
	                    			}
	                    			j=-1;
									k++;
								}
							}
							InformationObject_destroy(io);
							IMasterConnection_sendASDU(connection, newAsdu);
							CS101_ASDU_destroy(newAsdu);
						}
					}
				}
				break;
			case 9://Mesasurd scale point with cp24time time tag
				if( qoi == grp || qoi == 20)
				{
					sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
					fintero = popen(command1,"r");
					if(fintero == NULL)
					{
						// printf("data not fetched from map point = %d",mapid);
						pclose(fintero);
					}
					else
					{
						fgets(buf,sizeof(buf),fintero);
						pclose(fintero);
						k=0;
						if(strlen(buf) >= 1)
						{
							if(qoi==20)
							{
								grp=20;
							}
							newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
							buf[strlen(buf)-1]=',';
							for(i=0,j=0;buf[i]!='\0';i++,j++)
							{
								temp[j]=buf[i];
								if(temp[j]==',')
								{
									temp[j]='\0';
									sscanf(temp,"%f",&value);
	                				if(k==0)
	                				{
	                					if(dvalue == 0)
	                						io = (InformationObject) MeasuredValueScaledWithCP24Time2a_create(NULL, objadd, value, IEC60870_QUALITY_GOOD,&newTime1);
	                					else if(dvalue == 1)
	                						io = (InformationObject) MeasuredValueScaledWithCP24Time2a_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL,&newTime1);
	                					objadd++;
	                					CS101_ASDU_addInformationObject(newAsdu, io);
	                				}
	                				else
	                				{
	                					if(dvalue == 0)
	                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueScaledWithCP24Time2a_create(( MeasuredValueScaledWithCP24Time2a) io, objadd,value, IEC60870_QUALITY_GOOD,&newTime1));
	                					else if(dvalue == 1)
	                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueScaledWithCP24Time2a_create(( MeasuredValueScaledWithCP24Time2a) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL,&newTime1));

	                					objadd++;
	                				}
									j=-1;
									k++;
								}
							}
							InformationObject_destroy(io);
							IMasterConnection_sendASDU(connection, newAsdu);
							CS101_ASDU_destroy(newAsdu);
						}
					}
				}
				break;
			case 10	://Mesasurd short(float) point with out time tag
					if( qoi == grp || qoi == 20)
					{
						// printf("float..\n");
						sprintf(command1,"/www/pages/iec104/data_text/%d.txt",objadd);
						fintero = fopen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",objadd);
							fclose(fintero);
						}
						else
						{
							fgets(buf,sizeof(buf),fintero);
							fclose(fintero);
							k=0;
							// printf("buf=%s\n",buf);
							if(strlen(buf) >= 1)
							{
								if(qoi==20)
								{
									grp=20;
								}
								newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
								buf[strlen(buf)-1]=',';
								for(i=0,j=0;buf[i]!='\0';i++,j++)
								{
									temp[j]=buf[i];
									if(temp[j]==',')
									{
										temp[j]='\0';
										sscanf(temp,"%f",&value);
										// printf("0value=%f\n",value);
										// printf("0k=%d\n",k);
										// printf("0dvalue=%d\n",dvalue);
										if(k==10)
										{
											InformationObject_destroy(io);
											IMasterConnection_sendASDU(connection, newAsdu);
											CS101_ASDU_destroy(newAsdu);
											k=0;
											newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
										}
		                				if(k==0)
		                				{
		                					if(dvalue==0)
		                						io = (InformationObject) MeasuredValueShort_create(NULL, objadd, value, IEC60870_QUALITY_GOOD);
		                					else if(dvalue==1)
		                						io = (InformationObject) MeasuredValueShort_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL);
		                					objadd++;
		                					CS101_ASDU_addInformationObject(newAsdu, io);
		                					// printf("1value=%f\n",value);
		                				}
		                				else
		                				{
		                					//CS101_ASDU_addInformationObject(newAsdu, io);
		                					if(dvalue==0)
		                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueShort_create(( MeasuredValueShort) io, objadd,value, IEC60870_QUALITY_GOOD));
		                					else if(dvalue==1)
		                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueShort_create(( MeasuredValueShort) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL));
		                					objadd++;
		                					// printf("2value=%f\n",value);
		                				}

										j=-1;
										k++;
									}
								}
								InformationObject_destroy(io);
								IMasterConnection_sendASDU(connection, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
						}
					}
				break;
			case 11://Mesasurd short(float) point with cp56time time tag
					if( qoi == grp || qoi == 20)
					{
						sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
						k=0;
						fintero = popen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",mapid);
							pclose(fintero);
						}
						else
						{
							fgets(buf,sizeof(buf),fintero);
							pclose(fintero);
							k=0;
							if(strlen(buf) >= 1)
							{
								if(qoi==20)
								{
									grp=20;
								}
								newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
								buf[strlen(buf)-1]=',';
								for(i=0,j=0;buf[i]!='\0';i++,j++)
								{
									temp[j]=buf[i];
									if(temp[j]==',')
									{
										temp[j]='\0';
										sscanf(temp,"%f",&value);
										// //printf("value=%f\n",value);
		                    			if(k==0)
		                    			{
		                    				if(dvalue==0)
		                    				io = (InformationObject) MeasuredValueShortWithCP56Time2a_create(NULL, objadd, value, IEC60870_QUALITY_GOOD,&newTime);
		                    				else if(dvalue ==1)
		                    					io = (InformationObject) MeasuredValueShortWithCP56Time2a_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL,&newTime);
		                    				objadd++;
		                    				CS101_ASDU_addInformationObject(newAsdu, io);
		                    			}
		                    			else
		                    			{
		                    				if(dvalue==0)
		                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueShortWithCP56Time2a_create(( MeasuredValueShortWithCP56Time2a) io, objadd,value, IEC60870_QUALITY_GOOD,&newTime));
		                    				else if(dvalue==1)
		                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueShortWithCP56Time2a_create(( MeasuredValueShortWithCP56Time2a) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL,&newTime));
		                    				objadd++;
		                    			}
										j=-1;
										k++;
									}
								}
								InformationObject_destroy(io);
								IMasterConnection_sendASDU(connection, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
						}
					}
				break;
			case 12://Mesasurd short(float) point with cp24time time tag
					if( qoi == grp || qoi == 20)
					{
						sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
						fintero = popen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",mapid);
							pclose(fintero);
						}
						else
						{
							fgets(buf,sizeof(buf),fintero);
							pclose(fintero);
							k=0;
							if(strlen(buf) >= 1)
							{
								if(qoi==20)
								{
									grp=20;
								}
								newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
								buf[strlen(buf)-1]=',';
								for(i=0,j=0;buf[i]!='\0';i++,j++)
								{
									temp[j]=buf[i];
									if(temp[j]==',')
									{
										temp[j]='\0';
										sscanf(temp,"%f",&value);
			               				if(k==0)
			                			{
			               					if(dvalue==0)
			               						io = (InformationObject) MeasuredValueShortWithCP24Time2a_create(NULL, objadd, value, IEC60870_QUALITY_GOOD,&newTime1);
			               					else if(dvalue==1)
			               						io = (InformationObject) MeasuredValueShortWithCP24Time2a_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL,&newTime1);
			               					objadd++;
			               					CS101_ASDU_addInformationObject(newAsdu, io);
			                			}
			               				else
			               				{
			               					if(dvalue==0)
			               						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueShortWithCP24Time2a_create(( MeasuredValueShortWithCP24Time2a) io, objadd,value, IEC60870_QUALITY_GOOD,&newTime1));
			               					else if(dvalue==1 )
			               						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueShortWithCP24Time2a_create(( MeasuredValueShortWithCP24Time2a) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL,&newTime1));
			               					objadd++;
			               				}
			               				j=-1;
										k++;
									}
								}
								InformationObject_destroy(io);
								IMasterConnection_sendASDU(connection, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
						}
					}
				break;
			case 13://Mesasurd normalized point with out time tag
					if( qoi == grp || qoi == 20)
					{
						sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
						fintero = popen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",mapid);
							pclose(fintero);
						}
						else
						{
							fgets(buf,sizeof(buf),fintero);
							pclose(fintero);
							k=0;
							if(strlen(buf) >= 1)
							{
								if(qoi==20)
								{
									grp=20;
								}
								newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
								buf[strlen(buf)-1]=',';
								for(i=0,j=0;buf[i]!='\0';i++,j++)
								{
									temp[j]=buf[i];
									if(temp[j]==',')
									{
										temp[j]='\0';
										sscanf(temp,"%f",&value);
		                				if(k==0)
		                				{
		                					if(dvalue==0)
		                						io = (InformationObject) MeasuredValueNormalized_create(NULL, objadd, value, IEC60870_QUALITY_GOOD);
		                					else if(dvalue ==1 )
		                						io = (InformationObject) MeasuredValueNormalized_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL);
		                					objadd++;
		                					CS101_ASDU_addInformationObject(newAsdu, io);
		                				}
		                				else
		                				{
		                					//CS101_ASDU_addInformationObject(newAsdu, io);
		                					if(dvalue==0)
		                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueNormalized_create(( MeasuredValueNormalized) io, objadd,value, IEC60870_QUALITY_GOOD));
		                					else if(dvalue ==1)
		                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueNormalized_create(( MeasuredValueNormalized) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL));
		                					objadd++;
		                				}
										j=-1;
										k++;
									}
								}
								InformationObject_destroy(io);
								IMasterConnection_sendASDU(connection, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
						}
					}
				break;
			case 14://Mesasurd normalized point with cp56time time tag
					if( qoi == grp || qoi == 20)
					{
						sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
						fintero = popen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",mapid);
							pclose(fintero);
						}
						else
						{
							fgets(buf,sizeof(buf),fintero);
							pclose(fintero);
							k=0;
							if(strlen(buf) >= 1)
							{
								if(qoi==20)
								{
									grp=20;
								}
								newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
								buf[strlen(buf)-1]=',';
								for(i=0,j=0;buf[i]!='\0';i++,j++)
								{
									temp[j]=buf[i];
									if(temp[j]==',')
									{
										temp[j]='\0';
										sscanf(temp,"%f",&value);
		                				if(k==0)
		                				{
		                					if(dvalue==0)
		                						io = (InformationObject) MeasuredValueNormalizedWithCP56Time2a_create(NULL, objadd, value, IEC60870_QUALITY_GOOD,&newTime);
		                					else if(dvalue==1)
		                						io = (InformationObject) MeasuredValueNormalizedWithCP56Time2a_create(NULL, objadd, value, IEC60870_QUALITY_NON_TOPICAL,&newTime);

		                					objadd++;
		                					CS101_ASDU_addInformationObject(newAsdu, io);
		                				}
		                				else
		                				{
		                					if(dvalue ==0)
		                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueNormalizedWithCP56Time2a_create(( MeasuredValueNormalizedWithCP56Time2a) io, objadd,value, IEC60870_QUALITY_GOOD,&newTime));
		                					else if(dvalue ==0)
		                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueNormalizedWithCP56Time2a_create(( MeasuredValueNormalizedWithCP56Time2a) io, objadd,value, IEC60870_QUALITY_NON_TOPICAL,&newTime));
		                					objadd++;
		                				}
										j=-1;
										k++;
									}
								}
								InformationObject_destroy(io);
								IMasterConnection_sendASDU(connection, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
						}
					}
				break;
			case 15://Mesasurd normalized point with cp24time time tag
					if( qoi == grp || qoi == 20)
					{
						sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
						fintero = popen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",mapid);
							pclose(fintero);
						}
						else
						{
							fgets(buf,sizeof(buf),fintero);
							pclose(fintero);
							k=0;
							if(strlen(buf) >= 1)
							{
								if(qoi==20)
								{
									grp=20;
								}
								newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
								buf[strlen(buf)-1]=',';
								for(i=0,j=0;buf[i]!='\0';i++,j++)
								{
									temp[j]=buf[i];
									if(temp[j]==',')
									{
										temp[j]='\0';
										sscanf(temp,"%f",&value);
		                				if(k==0)
		                				{
		                					if(dvalue==0)
		                						io = (InformationObject) MeasuredValueNormalizedWithCP24Time2a_create(NULL, objadd, value, IEC60870_QUALITY_GOOD,&newTime1);
		                					else if(dvalue==1)
		                						io = (InformationObject) MeasuredValueNormalizedWithCP24Time2a_create(NULL, objadd, value, IEC60870_QUALITY_GOOD,&newTime1);
		                					objadd++;
		                					CS101_ASDU_addInformationObject(newAsdu, io);
		                				}
		                				else
		                				{
		                					//CS101_ASDU_addInformationObject(newAsdu, io);
		                					if(dvalue ==0)
		                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueNormalizedWithCP24Time2a_create(( MeasuredValueNormalizedWithCP24Time2a) io, objadd,value, IEC60870_QUALITY_GOOD,&newTime1));
		                					else if(dvalue== 1)
		                						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)MeasuredValueNormalizedWithCP24Time2a_create(( MeasuredValueNormalizedWithCP24Time2a) io, objadd,value, IEC60870_QUALITY_GOOD,&newTime1));
		                					objadd++;
		                				}

										j=-1;
										k++;
									}
								}
								InformationObject_destroy(io);
								IMasterConnection_sendASDU(connection, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
						}
					}
                break;
			case 16://bitstring32 point with out time tag
					if( qoi == grp || qoi == 20)
					{
						sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
						fintero = popen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",mapid);
							pclose(fintero);
						}
						else
						{
							fgets(buf,sizeof(buf),fintero);
							pclose(fintero);
							k=0;
							if(strlen(buf) >= 1)
							{
								if(qoi==20)
								{
									grp=20;
								}
								newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
								buf[strlen(buf)-1]=',';
								for(i=0,j=0;buf[i]!='\0';i++,j++)
								{
									temp[j]=buf[i];
									if(temp[j]==',')
									{
										temp[j]='\0';
										sscanf(temp,"%f",&value);
										if(k==0)
										{
											io = (InformationObject) BitString32_create(NULL, objadd, value);
											objadd++;
											CS101_ASDU_addInformationObject(newAsdu, io);
										}
										else
										{
											//CS101_ASDU_addInformationObject(newAsdu, io);
											CS101_ASDU_addInformationObject(newAsdu, (InformationObject)BitString32_create(( BitString32) io, objadd,value));
											objadd++;
										}
									j=-1;
                					k++;
									}
								}
							InformationObject_destroy(io);
                			IMasterConnection_sendASDU(connection, newAsdu);
                			CS101_ASDU_destroy(newAsdu);
							}
						}
					}
				break;
			case 17://bitstring32 point with cp56time time tag
					if( qoi == grp || qoi == 20)
					{
						sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
						fintero = popen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",mapid);
							pclose(fintero);
						}
						else
						{
							fgets(buf,sizeof(buf),fintero);
							pclose(fintero);
							k=0;
							if(strlen(buf) >= 1)
							{
								if(qoi==20)
								{
									grp=20;
								}
								newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
								buf[strlen(buf)-1]=',';
								for(i=0,j=0;buf[i]!='\0';i++,j++)
								{
									temp[j]=buf[i];
									if(temp[j]==',')
									{
										temp[j]='\0';
										sscanf(temp,"%f",&value);
										if(k==0)
										{
											io = (InformationObject) Bitstring32WithCP56Time2a_create(NULL, objadd, value,&newTime);
											objadd++;
											CS101_ASDU_addInformationObject(newAsdu, io);
										}
										else
										{
											//CS101_ASDU_addInformationObject(newAsdu, io);
											CS101_ASDU_addInformationObject(newAsdu, (InformationObject)Bitstring32WithCP56Time2a_create((Bitstring32WithCP56Time2a) io, objadd,value,&newTime));
											objadd++;
										}
										j=-1;
										k++;
									}
								}
								InformationObject_destroy(io);
								IMasterConnection_sendASDU(connection, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
						}
					}
				break;
			case 18://bitstring32 point with cp24time time tag
					if( qoi == grp || qoi == 20)
					{
						sprintf(command1,"cat /www/pages/iec104/data_text/id%d.txt",mapid);
						fintero = popen(command1,"r");
						if(fintero == NULL)
						{
							// printf("data not fetched from map point = %d",mapid);
							pclose(fintero);
						}
						else
						{
							fgets(buf,sizeof(buf),fintero);
							pclose(fintero);
							k=0;
							if(strlen(buf) >= 1)
							{
								if(qoi==20)
								{
									grp=20;
								}
								newAsdu = CS101_ASDU_create(alParams, false, grp,0, 1, false, false);
								buf[strlen(buf)-1]=',';
								for(i=0,j=0;buf[i]!='\0';i++,j++)
								{
									temp[j]=buf[i];
									if(temp[j]==',')
									{
										temp[j]='\0';
										scanf(temp,"%f",&value);
										if(k==0)
										{
											io = (InformationObject) Bitstring32WithCP24Time2a_create(NULL, objadd, value,&newTime1);
											objadd++;
											CS101_ASDU_addInformationObject(newAsdu, io);
										}
										else
										{
											//CS101_ASDU_addInformationObject(newAsdu, io);
											CS101_ASDU_addInformationObject(newAsdu, (InformationObject)Bitstring32WithCP24Time2a_create(( Bitstring32WithCP24Time2a) io, objadd,value,&newTime1));
											objadd++;
										}
										j=-1;
										k++;
									}
								}
								InformationObject_destroy(io);
								IMasterConnection_sendASDU(connection, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
						}
					}
					break;
			default:
					// printf("dont know what to do\n");
					break;
				}
				memset(buf,0,sizeof(buf));
			}
		}
		fclose(fintero1);
		IMasterConnection_sendACT_TERM(connection, asdu);
     }

    else
    {
        IMasterConnection_sendACT_CON(connection, asdu, true);
    }
    return true;
}
static bool
asduHandler(void* parameter, IMasterConnection connection, CS101_ASDU asdu)
{
    if (CS101_ASDU_getTypeID(asdu) == C_SC_NA_1 ||CS101_ASDU_getTypeID(asdu) == C_SC_TA_1)
    {
    	// printf("received single command\n");
    	if  (CS101_ASDU_getCOT(asdu) == CS101_COT_ACTIVATION)
    	{
            InformationObject io = CS101_ASDU_getElement(asdu, 0);
            if (InformationObject_getObjectAddress(io) == 5000)
            {
            	SingleCommand sc = (SingleCommand) io;
            	if (CS101_ASDU_getTypeID(asdu) == C_SC_NA_1)
            	{
            	// printf("IOA=%i state=%i qualifier=%i state=%i\n", InformationObject_getObjectAddress(io),SingleCommand_getState(sc),SingleCommand_getQU(sc),SingleCommand_isSelect(sc));
            	}
            	else
            	{//timecommand
            	}
            	// //printf("IOA: %i switch to %i\n", InformationObject_getObjectAddress(io),SingleCommand_getState(sc));
                CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
            }
            else
            {
                CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_IOA);
            }
            InformationObject_destroy(io);
        }
        else
        {
            CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_COT);
        }
        IMasterConnection_sendASDU(connection, asdu);
        return true;
    }
    else if (CS101_ASDU_getTypeID(asdu) == C_SE_NA_1 ||CS101_ASDU_getTypeID(asdu) == C_SE_TA_1 )
    {
    	// printf("received Normalized command\n");
    	if  (CS101_ASDU_getCOT(asdu) == CS101_COT_ACTIVATION)
    	{
    		InformationObject io = CS101_ASDU_getElement(asdu, 0);
    		if (InformationObject_getObjectAddress(io) == 5000)
    		{
    			SetpointCommandNormalized sc = (SetpointCommandNormalized) io;
    			if(CS101_ASDU_getTypeID(asdu) == C_SE_NA_1)
    			{
    				// printf("IOA: %i value=%f to quality=%i state=%i\n", InformationObject_getObjectAddress(io),SetpointCommandNormalized_getValue(sc),SetpointCommandNormalized_getQL(sc),SetpointCommandNormalized_isSelect(sc));
    			}
    			else
    			{//timecommand
    			}
    			CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
    		}
    		else
    		{
    			CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_IOA);
    		}
                InformationObject_destroy(io);
    	}
    	else
    	{
                CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_COT);
    	}
    	IMasterConnection_sendASDU(connection, asdu);
    	return true;
    }
    else if (CS101_ASDU_getTypeID(asdu) == C_SE_NB_1 || CS101_ASDU_getTypeID(asdu) == C_SE_TB_1)
    {
    	// printf("received scaled command\n");
    	if  (CS101_ASDU_getCOT(asdu) == CS101_COT_ACTIVATION)
    	{
    		InformationObject io = CS101_ASDU_getElement(asdu, 0);
    		if (InformationObject_getObjectAddress(io) == 5000)
    		{
    			SetpointCommandScaled sc = (SetpointCommandScaled) io;
    			if(CS101_ASDU_getTypeID(asdu) == C_SE_NB_1 )
    			{
    				// printf("IOA: %i value=%d to quality=%i state=%i\n", InformationObject_getObjectAddress(io),SetpointCommandScaled_getValue(sc),SetpointCommandScaled_getQL(sc),SetpointCommandScaled_isSelect(sc));
    			}
    			else
    			{
    			}
    			CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
    		}
    		else
    		{
    			CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_IOA);
    		}
    		InformationObject_destroy(io);
    	}
    	else
    	{
    		CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_COT);
    	}
    	IMasterConnection_sendASDU(connection, asdu);
    	return true;
    }
    else if (CS101_ASDU_getTypeID(asdu) == C_SE_NC_1 || CS101_ASDU_getTypeID(asdu) == C_SE_TC_1)
    {
    	// printf("received scaled command\n");
    	if  (CS101_ASDU_getCOT(asdu) == CS101_COT_ACTIVATION)
    	{
    		InformationObject io = CS101_ASDU_getElement(asdu, 0);
    		if (InformationObject_getObjectAddress(io) == 5000)
    		{
    			SetpointCommandShort sc = (SetpointCommandShort) io;
    			if(CS101_ASDU_getTypeID(asdu) == C_SE_NB_1 )
    			{
    				// printf("IOA: %i value=%f to quality=%i state=%i\n", InformationObject_getObjectAddress(io),SetpointCommandShort_getValue(sc),SetpointCommandShort_getQL(sc),SetpointCommandShort_isSelect(sc));
    			}
    			else
    			{
    			}
    			CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
    		}
    		else
    		{
    			CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_IOA);
    		}
    		InformationObject_destroy(io);
    	}
    	else
    	{
    		CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_COT);
    	}
    	IMasterConnection_sendASDU(connection, asdu);
    	return true;
    }
return false;
}

static bool
connectionRequestHandler(void* parameter, const char* ipAddress)
{
	char ip1[20],ip2[20],ip3[20],ip4[20],p1[5],p2[5],p3[5],p4[5],peanble[5];
    // printf("New connection from %s\n", ipAddress);
    FILE *fip;
    fip=popen("sqlite3 /www/pages/iec104/db/iec104 \'select ip1,ip2,ip3,ip4,p1,p2,p3,p4,penable from iecConfig\'","r");
    fscanf(fip,"%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]",ip1,ip2,ip3,ip4,p1,p2,p3,p4,peanble);
    pclose(fip);
    // printf("%s %s %s %s %s %s %s %s %s ",ip1,ip2,ip3,ip4,p1,p2,p3,p4,peanble);
    if ((!strcmp(ipAddress,ip1)||!strcmp(ipAddress,ip2)||!strcmp(ipAddress,ip3)||!strcmp(ipAddress,ip4))||!strcmp(ip1,"127.0.0.1"))
    {
    	if(peanble[0]=='0')
    	{
    		if (periodicAlert==0)
    		{
    			periodicData=atoi(p1);
    			signal(SIGALRM, sigalarm_handler);
    			alarm(periodicData);
    			// printf("periodic on..\n");
    		}
    		else
    		{
    			periodicAlert=1;
    		}
    	}
    	return true;
    }
    else
    {
    return false;
    }
/*if (periodicAlert==0)
{
periodicData=30;
signal(SIGALRM, sigalarm_handler);
alarm(periodicData);
}
else
{
periodicAlert=1;
}*/
/*
#if 0
    if (strcmp(ipAddress, "127.0.0.1") == 0) {
        // printf("Accept connection\n");
        return true;
    }
    else {
        // printf("Deny connection\n");
        return false;
    }
#else
    return true;*/
//#endi

}
static void
connectionEventHandler(void* parameter, IMasterConnection con, CS104_PeerConnectionEvent event)
{

  //  MasterConnection con1 = (MasterConnection) con->object;
	 //  IMasterConnection_getPeerAddress(con,addr,iplenght);
	//   // printf("addr=%s \n",addr);
    if (event == CS104_CON_EVENT_CONNECTION_OPENED) {
        // printf("Connection opened (%p)\n", con);
    }
    else if (event == CS104_CON_EVENT_CONNECTION_CLOSED) {
        // printf("Connection closed (%p)\n", con);
    }
    else if (event == CS104_CON_EVENT_ACTIVATED) {
        // printf("Connection activated (%p)\n", con);
    }
    else if (event == CS104_CON_EVENT_DEACTIVATED) {
        // printf("Connection deactivated (%p)\n", con);
    }
   /*IMasterConnection_getPeerAddress(con,addr,iplenght);
//    printf("addr=%s \n",addr);*/
}
int spontaneousData(int ret)
{
 FILE *fmain,*flocal;
 uint8_t mapid,event_log;
 int newadd,addr;
 uint16_t single,single1;
 uint16_t i=0,j=0;
 int16_t svalue,svalue1,cvalue,tvalue,tvalue1;
 uint16_t nvalue,nvalue1;
 float value,fvalue,fcvalue,ftvalue,ftvalue1,foldvalue;
 uint16_t points,asduadd;
 float pr;
 char buf[200],command[200],data1[2000],olddata[2000];
 char temp[80],oldValTemp[80];
 struct sCP56Time2a newTime;
 InformationObject io;
 CS101_ASDU newAsdu;
 newadd = 0;
 CP56Time2a_createFromMsTimestamp(&newTime, Hal_getTimeInMs());
 newTime.encodedValue[2]=newTime.encodedValue[2]+30;
 if(newTime.encodedValue[2]>=60)
 {
	 newTime.encodedValue[2]=newTime.encodedValue[2]-60;
	 newTime.encodedValue[3]=newTime.encodedValue[3]+1;
 }
 newTime.encodedValue[3]=newTime.encodedValue[3]+5;
 if(newTime.encodedValue[3]>=24)
 {
	 newTime.encodedValue[3]=newTime.encodedValue[3]-24;
	 newTime.encodedValue[4]=newTime.encodedValue[4]+1;
 }
//  printf("spontenous time : %02i %02i %02i %02i %02i %02i %02i \n",newTime.encodedValue[0],newTime.encodedValue[1],newTime.encodedValue[2],newTime.encodedValue[3],newTime.encodedValue[4],newTime.encodedValue[5],newTime.encodedValue[6]);
 system("echo \"1\" > /home/root/runnning.txt");
 fmain=fopen("/www/pages/iec104/data_text/perofchange.txt","r");
 if(fmain == NULL)
 {
	//  printf("data fetched for spantenous failed");
 }
 else
 {
	//  printf("data fetched ..\n");
	 while(fgets(buf,sizeof(buf),fmain)!=0)
	 {
		//  //printf("data fetched ..=%s\n",buf);
		 // usleep(750);
	      sscanf(buf,"%hhu|%f|%hu|%d|%hu|%hhu",&mapid,&pr,&asduadd,&addr,&points,&event_log);
    	  newadd = addr;
    	//   printf("newadd=%d\n",newadd);
    	  	  if(asduadd ==1|| asduadd == 2 || asduadd == 3)
    	  	  {
    	  		 if(event_log==1 || Activeconnection>=1)
    	  		 {
    	  			 sprintf(command,"/www/pages/iec104/data_text/id%d.txt",mapid);
    	  			 flocal = fopen(command,"r");
    	  			 if(flocal == NULL)
    	  			 {
    	  				//  printf("data not feletech in spantaneos from mapid=%d\n",mapid);
    	  			 }
    	  			 else
    	  			 {
    	  				 while(fgets(data1,sizeof(data1),flocal)!=0)
    	  				 {}
    	  				 fclose(flocal);
    	  				 data1[strlen(data1)] = ',';
    	  				//  printf("data1=%s\n",data1);
    	  				//  //printf(" data[%d]=%c\n",lenght,data1[lenght-1]);
    	  				 for(i=0,j=0;data1[i]!='\0';i++,j++)
    	  				 {
    	  					 temp[j]=data1[i];
    	  					//  //printf("temp[]=%c\n",temp[j]);
    	  					 if(temp[j]==',')
    	  					 {
    	  						 temp[j]='\0';
    	  						//  //printf("temp=%s\n",temp);
    	  						 sscanf(temp,"%hd",&single1);
    	  						 sprintf(command,"/www/pages/iec104/data_text/%d.txt",newadd);
    	  						 flocal=fopen(command,"r");
    	  						 fscanf(flocal,"%hd",&single);
    	  						 fclose(flocal);
    	  						 if(single!=single1)
    	  						 {
    	  							//  printf("value changed..\n");
    	  							 sprintf(command,"echo -n \"%d\" > /www/pages/iec104/data_text/%d.txt",single1,newadd);
    	  							//  //printf("command=%s\n",command);
    	  							//  system(command);
    	  							 newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
    	  							 io = (InformationObject) SinglePointWithCP56Time2a_create(NULL, newadd, single1, IEC60870_QUALITY_GOOD,&newTime);
    	 	        			  	 CS101_ASDU_addInformationObject(newAsdu, io);
    	 	        			  	 InformationObject_destroy(io);
    	 	        			  	 CS104_Slave_enqueueASDU(slave, newAsdu);
    	 	        			  	 CS101_ASDU_destroy(newAsdu);
    	  						 }
    	  						 else
    	  						 {
    	  							 sprintf(command,"echo -n \"%d\" > /www/pages/iec104/data_text/%d.txt",single1,newadd);
    	  							//  //	  printf("command=%s\n",command);
    	  							//  system(command);
    	  						 }
    	  						 newadd++;
    	  						 j=-1;
    	  					 }
    	  				 }
    	  			 }
    	  		 }
    	  	  }
    	  	  else if(asduadd ==4|| asduadd == 5 || asduadd == 6)
    	  	  {
     	  		 if(event_log==1 || Activeconnection>=1)
     	  		 {
     	  			 sprintf(command,"/www/pages/iec104/data_text/id%d.txt",mapid);
     	  			 flocal = fopen(command,"r");
     	  			 if(flocal == NULL)
     	  			 {
     	  				//  printf("data not feletech in spantaneos from mapid=%d\n",mapid);
     	  			 }
     	  			 else
     	  			 {
     	  				 while(fgets(data1,sizeof(data1),flocal)!=0)
     	  				 {}
     	  				 fclose(flocal);
     	  				 data1[strlen(data1)] = ',';
     	  				//  printf("data1=%s\n",data1);
     	  				//  //printf(" data[%d]=%c\n",lenght,data1[lenght-1]);
     	  				 for(i=0,j=0;data1[i]!='\0';i++,j++)
     	  				 {
     	  					 temp[j]=data1[i];
     	  					//  //printf("temp[]=%c\n",temp[j]);
     	  					 if(temp[j]==',')
     	  					 {
     	  						 temp[j]='\0';
     	  						//  //printf("temp=%s\n",temp);
     	  						 sscanf(temp,"%hd",&single1);
     	  						 sprintf(command,"/www/pages/iec104/data_text/%d.txt",newadd);
     	  						 flocal=fopen(command,"r");
     	  						 fscanf(flocal,"%hd",&single);
     	  						 fclose(flocal);
     	  						 if(single!=single1)
     	  						 {
     	  							//  printf("value changed..\n");
     	  							 sprintf(command,"echo -n \"%d\" > /www/pages/iec104/data_text/%d.txt",single1,newadd);
     	  							//  //printf("command=%s\n",command);
     	  							//  system(command);
     	  							 newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
     	  							 io = (InformationObject) DoublePointWithCP56Time2a_create(NULL, newadd, single1, IEC60870_QUALITY_GOOD,&newTime);
     	  							 CS101_ASDU_addInformationObject(newAsdu, io);
     	  							 InformationObject_destroy(io);
     	  							 CS104_Slave_enqueueASDU(slave, newAsdu);
     	  							 CS101_ASDU_destroy(newAsdu);
     	  						 }
     	  						 else
     	  						 {
     	  							 sprintf(command,"echo -n \"%d\" > /www/pages/iec104/data_text/%d.txt",single1,newadd);
     	  							//  //  printf("command=%s\n",command);
     	  							//  system(command);
     	  						 }
     	  						 newadd++;
     	  						 j=-1;
     	  					 	 }
     	  				 	 }
     	  			 	 }
     	  		 	 }
    	  	  }
    	  	  else if(asduadd ==7|| asduadd == 8 || asduadd == 9)
    	  	  {
    	  		  if(event_log==1 || Activeconnection>=1)
    	  		  {
    	  			  sprintf(command,"/www/pages/iec104/data_text/id%d.txt",mapid);
    	  			  flocal = fopen(command,"r");
    	  			  if(flocal == NULL)
    	  			  {
	            		//   printf("data not feletech in spantaneos from mapid=%d\n",mapid);
	            	  }
	            	  else
	            	  {
	            		  while(fgets(data1,sizeof(data1),flocal)!=0)
	            		  {}
	            		  fclose(flocal);
	            		  data1[strlen(data1)] = ',';
	            		// //  printf("data1=%s\n",data1);
	            		// //  printf(" data[%d]=%c\n",lenght,data1[lenght-1]);
	            		  for(i=0,j=0;data1[i]!='\0';i++,j++)
	            		  {
	            			  temp[j]=data1[i];
	            			//   //printf("temp[]=%c\n",temp[j]);
	            			  if(temp[j]==',')
	            			  {
	            				  temp[j]='\0';
	            				//   //printf("temp=%s\n",temp);
	            				  sscanf(temp,"%hd",&svalue);
	            				  sprintf(command,"/www/pages/iec104/data_text/%d.txt",newadd);
	            				  flocal=fopen(command,"r");
	            				  fscanf(flocal,"%hd",&svalue1);
	            				  fclose(flocal);
	            				// //  printf("cvlave=%hd\n",cvalue);
	            				  ftvalue1 = fvalue + ((fvalue*pr)/100) ;
	            				  ftvalue = fvalue - ((fvalue*pr)/100) ;
	            				  if((svalue > tvalue1) || (svalue < tvalue))///stripping down the queue
	            				  {
	            					//  // printf("value changed..\n");
	            				  	  sprintf(command,"echo -n \"%hd\" > /www/pages/iec104/data_text/%d.txt",svalue,newadd);
	            				  	// //  printf("command=%s\n",command);
	            				  	//   system(command);
	            				  	  newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
	            				  	  io = (InformationObject) MeasuredValueScaledWithCP56Time2a_create(NULL, newadd, svalue, IEC60870_QUALITY_GOOD,&newTime);
	            				  	  CS101_ASDU_addInformationObject(newAsdu, io);
	            				  	  InformationObject_destroy(io);
	            				  	  CS104_Slave_enqueueASDU(slave, newAsdu);
	            				  	  CS101_ASDU_destroy(newAsdu);
	            				  }
	            				  else
	            				  {
	            					  sprintf(command,"echo -n \"%hd\" > /www/pages/iec104/data_text/%d.txt",svalue,newadd);
	            				  	// //  printf("command=%s\n",command);
	            				  	//   system(command);
	            				  }
	            				  newadd++;
	            				  j=-1;
	            			  	  }
	            		  }
	            	  }
    	  		  }
    	  	  }
    	  	  else if(asduadd ==10|| asduadd == 11 || asduadd == 12)
    	  	  { 
				
    	  		  if(event_log==1 || Activeconnection>=1)
    	  		  {
    	  			  sprintf(command,"/www/pages/iec104/data_text/%d.txt",newadd);
    	  			//   sprintf(command,"/www/pages/iec104/data_text/id%d.txt",mapid);
	            	  flocal = fopen(command,"r");
	            	  if(flocal == NULL)
	            	  {
	            		//   printf("data not feletech in spantaneos from mapid=%d\n",mapid);
	            	  }
	            	  else
	            	  {
						  //new value
	            		  while(fgets(data1,sizeof(data1),flocal)!=0)
	            		  {}
	            		  fclose(flocal);
	            		  data1[strlen(data1)] = ',';
	            		//   printf("data1=%s and address = %d\n",data1,newadd);
						  

						  //old value
						  sprintf(command,"/www/pages/iec104/data_text/%d_old_data.txt",newadd);
						  flocal=fopen(command,"r");
						  if(flocal != NULL)
						  {
						    
								while(fgets(olddata,sizeof(olddata),flocal)!=0)
								{}
								fclose(flocal);
								//adding new data to old data file for reference for next data [spontaneous]
								sprintf(command,"echo -n \"%s\" > /www/pages/iec104/data_text/%d_old_data.txt",data1,addr);
							 	system(command);
								// olddata[strlen(olddata)] = ',';
								// printf("oldvalue=%s\n",olddata);

								// // printf(" data[%d]=%c\n",lenght,data1[lenght-1]);
								for(i=0,j=0;data1[i]!='\0';i++,j++)
								{
									temp[j]=data1[i]; //new value
									oldValTemp[j]=olddata[i];//old value

									// //printf("temp[]=%c\n",temp[j]);
									if(temp[j]==',')
									{
										//getting new data from buffer
										temp[j]='\0';
										sscanf(temp,"%f",&value);

										//getting old data from buffer
										oldValTemp[j]='\0';
										sscanf(oldValTemp,"%f",&foldvalue);
										// //  printf("value= %f\n",value);
										
										//   fscanf(flocal,"%f",&fvalue);
										//   fclose(flocal);
										
										


										ftvalue1 = foldvalue + ((foldvalue*pr)/100) ; //high
										ftvalue = foldvalue - ((foldvalue*pr)/100) ; //low

										// printf("old value = %f, new value = %f ,spam oldvalue low=%f spam oldvalue high= %f\n",foldvalue,value,ftvalue,ftvalue1);
										// usleep(1000);
										if(value > 0.0f)
										{
										

											if((value > ftvalue1) || (value < ftvalue))
											{
												// printf("value changed..\n");
												sprintf(command,"echo -n \"%f\" > /www/pages/iec104/data_text/%d.txt",value,newadd);
										// //	  printf("command=%s\n",command);
												//   system(command);
												newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
												io = (InformationObject) MeasuredValueShortWithCP56Time2a_create(NULL, newadd, value, IEC60870_QUALITY_GOOD,&newTime);
												CS101_ASDU_addInformationObject(newAsdu, io);
												InformationObject_destroy(io);
												CS104_Slave_enqueueASDU(slave, newAsdu);
												CS101_ASDU_destroy(newAsdu);
											}
											else
											{

												sprintf(command,"echo -n \"%f\" > /www/pages/iec104/data_text/%d.txt",value,newadd);
												// //  printf("command=%s\n",command);
												//   system(command);
											}
										}
										else if(value < 0.0f)
										{

											if((value < ftvalue1) || (value > ftvalue))
											{
												// printf("value changed..\n");
												sprintf(command,"echo -n \"%f\" > /www/pages/iec104/data_text/%d.txt",value,newadd);
												// //	  printf("command=%s\n",command);
												//   system(command);
												newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
												io = (InformationObject) MeasuredValueShortWithCP56Time2a_create(NULL, newadd, value, IEC60870_QUALITY_GOOD,&newTime);
												CS101_ASDU_addInformationObject(newAsdu, io);
												InformationObject_destroy(io);
												CS104_Slave_enqueueASDU(slave, newAsdu);
												CS101_ASDU_destroy(newAsdu);
											}
											else
											{
												sprintf(command,"echo -n \"%f\" > /www/pages/iec104/data_text/%d.txt",value,newadd);
												// //  printf("command=%s\n",command);
												//   system(command);
											}
										}

										newadd++;
										j=-1;
									}
								}
						    } // if old value file pointer is not null 
							else{
								//  printf("old data is null for file %d_old_data.txt\n",newadd);

								 //adding new data to old data file for reference for next data [spontaneous]
								 sprintf(command,"echo -n \"%s\" > /www/pages/iec104/data_text/%d_old_data.txt",data1,addr);
								 system(command);
							}	

							
							// sprintf(command,"echo -n \"%s\" > /www/pages/iec104/data_text/%d_old_data.txt",data1,newadd);
							// system(command);


	            	  }
    	  		  }
    	  	  }
    	  	  else  if(asduadd ==13|| asduadd == 14 || asduadd == 15)
    	  	  {
    	  		  if(event_log==1 || Activeconnection>=1)
    	  		  {
    	  			  sprintf(command,"/www/pages/iec104/data_text/id%d.txt",mapid);
	            	  flocal = fopen(command,"r");
	            	  if(flocal == NULL)
	            	  {
	            		//   printf("data not feletech in spantaneos from mapid=%d\n",mapid);
	            	  }
	            	  else
	            	  {
	            		  while(fgets(data1,sizeof(data1),flocal)!=0)
	            		  {}
	            		  fclose(flocal);
	            		  data1[strlen(data1)] = ',';
	            		// //  printf("data1=%s\n",data1);
	            		// //  printf(" data[%d]=%c\n",lenght,data1[lenght-1]);
	            		  for(i=0,j=0;data1[i]!='\0';i++,j++)
	            		  {
	            			  temp[j]=data1[i];
	            			//   //printf("temp[]=%c\n",temp[j]);
	            			  if(temp[j]==',')
	            			  {
	            				  temp[j]='\0';
	            				//   printf("newadd=%d\n",newadd);
	            				  sscanf(temp,"%hd",&nvalue);
	            				  sprintf(command,"/www/pages/iec104/data_text/%d.txt",newadd);
	            				  flocal=fopen(command,"r");
	            				  fscanf(flocal,"%hd",&nvalue1);
	            				  fclose(flocal);
	            				  tvalue1 = nvalue1 + pr ;
	            				  tvalue = nvalue1 - pr ;
	            				  if((nvalue > tvalue1) || (nvalue < tvalue))
	            				  {
	            					//  // printf("value changed..\n");
	            				  	  sprintf(command,"echo -n \"%hd\" > /www/pages/iec104/data_text/%d.txt",svalue,newadd);
	            				  	// //  printf("command=%s\n",command);
	            				  	//   system(command);
	            				  	  newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
	            				  	  io = (InformationObject) MeasuredValueNormalizedWithCP56Time2a_create(NULL, newadd, svalue, IEC60870_QUALITY_GOOD,&newTime);
	            				  	  CS101_ASDU_addInformationObject(newAsdu, io);
	            				  	  InformationObject_destroy(io);
	            				  	  CS104_Slave_enqueueASDU(slave, newAsdu);
	            				  	  CS101_ASDU_destroy(newAsdu);
	            				  }
	            				  else
	            				  {
	            					  sprintf(command,"echo -n \"%hd\" > /www/pages/iec104/data_text/%d.txt",svalue,newadd);
	            				  	//   printf("command=%s\n",command);
	            				  	//   system(command);
	            				  }
	            				  newadd++;
	            				  j=-1;
	            			  }
	            		  }
	            	  }
    	  		  }
    	  	  }
    	  	  else  if(asduadd ==16|| asduadd == 17 || asduadd == 18)
    	  	  {

    	  	  }
	              memset(command,0,sizeof(command));
	              memset(buf,0,sizeof(buf));

	              memset(data1,0,sizeof(data1));
	              memset(data1,0,sizeof(olddata));

	      }
	 }

 fclose(fmain);
 return(0);
 }
int
main(int argc, char** argv)
{
	FILE *fnew;
    int openConnections = 0;
    int PORT;
    int ret;
    char ip1[20]={0},ip2[20]={0},ip3[20]={0},ip4[20]={0};
    char port1[7],surpress_time[6],excute_timeout[6],command_type[2],t0[5],t1[5],t2[5],t3[5],k1[5],w[5],asdu1[4],tout[7];
    fnew=popen("sqlite3 /www/pages/iec104/db/iec104 \'select ip1,ip2,ip3,ip4,port,stime,outtime,ctype,t0,t1,t2,t3,k,w,asdu,ctime,srno from iecConfig\'","r");
    fscanf(fnew,"%20[^|]|%20[^|]|%20[^|]|%20[^|]|%7[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]",ip1,ip2,ip3,ip4,port1,surpress_time,excute_timeout,command_type,t0,t1,t2,t3,k1,w,asdu1,tout);
    pclose(fnew);
    // printf("port =%s,surpress_time=%s excute_timeout=%s command_type=%s t0=%s,t1=%s,t2=%s,t3=%s,k=%s,w=%s,asdu1=%s,tout=%s  \n",port1,surpress_time,excute_timeout,command_type,t0,t1,t2,t3,k1,w,asdu1,tout);
    PORT=atoi(port1);
    /* Add Ctrl-C handler */
    signal(SIGINT, sigint_handler);

    /* create a new slave/server instance with default connection parameters and
     * default message queue size */
  	slave = CS104_Slave_create(100, 100);

    CS104_Slave_setLocalAddress(slave, "0.0.0.0");

    CS104_Slave_setLocalPort(slave,PORT);

    /* get the connection parameters - we need them to create correct ASDUs */
    appLayerParameters = CS104_Slave_getAppLayerParameters(slave);
    // printf("asdu length %d\n",appLayerParameters->maxSizeOfASDU);
    conParameters = CS104_Slave_getConnectionParameters(slave);
    conParameters->t0 = atoi(t0);
    conParameters->t1 = atoi(t1);
    conParameters->t2 = atoi(t2);
    conParameters->t3 = atoi(t3);
    conParameters->k = atoi(k1);
    conParameters->w = atoi(w);
    // printf("t1= %d  \n",conParameters->t1);

    /* set the callback handler for the clock synchronization command */
    CS104_Slave_setClockSyncHandler(slave, clockSyncHandler, NULL);

    /* set the callback handler for the interrogation command */
    CS104_Slave_setInterrogationHandler(slave, interrogationHandler, NULL);

    /* set handler for other message types */
    CS104_Slave_setASDUHandler(slave, asduHandler, NULL);

    CS104_Slave_setConnectionRequestHandler(slave, connectionRequestHandler, NULL);

    CS104_Slave_setConnectionEventHandler(slave, connectionEventHandler, NULL);

    /* Set server mode to allow multiple clients using the application layer
     * NOTE: library has to be compiled with CONFIG_CS104_SUPPORT_SERVER_MODE_CONNECTION_IS_REDUNDANCY_GROUP enabled (=1)
     */
	CS104_Slave_setServerMode(slave, CS104_MODE_MULTIPLE_REDUNDANCY_GROUPS);

    CS104_RedundancyGroup redGroup1 = CS104_RedundancyGroup_create("red-group-1");
    CS104_RedundancyGroup_addAllowedClient(redGroup1,ip1);

	CS104_RedundancyGroup redGroup2 = CS104_RedundancyGroup_create("red-group-2");
	CS104_RedundancyGroup_addAllowedClient(redGroup2, ip2);

	CS104_RedundancyGroup redGroup3 = CS104_RedundancyGroup_create("red-group-3");
	CS104_RedundancyGroup_addAllowedClient(redGroup3,ip3);

	CS104_RedundancyGroup redGroup4 = CS104_RedundancyGroup_create("red-group-4");
	CS104_RedundancyGroup_addAllowedClient(redGroup4, ip4);

	CS104_Slave_addRedundancyGroup(slave, redGroup1);
	CS104_Slave_addRedundancyGroup(slave, redGroup2);
	CS104_Slave_addRedundancyGroup(slave, redGroup3);
	CS104_Slave_addRedundancyGroup(slave, redGroup4);

    CS104_Slave_addRedundancyGroup(slave, redGroup3);

    CS104_Slave_start(slave);

    if (CS104_Slave_isRunning(slave) == false) {
        // printf("Starting server failed!\n");
        goto exit_program;
    }
    ret=0;
    while (running)
    {
        int connectionsCount = CS104_Slave_getOpenConnections(slave);
        if (connectionsCount != openConnections)
        {
            openConnections = connectionsCount;
            // printf("Connected clients: %i\n", openConnections);
            Activeconnection = openConnections;
        }
        Thread_sleep(2500);
        ret = spontaneousData(ret);// spontaneous data calculation
        // printf("ret=%d\n",ret);
       // sleep(1);
    }

    CS104_Slave_stop(slave);

exit_program:
    CS104_Slave_destroy(slave);
}
