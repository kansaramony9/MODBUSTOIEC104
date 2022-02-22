/*
 * odissa_104.c
 *
 *  Created on: 10-Apr-2021
 *      Author: maitik
 */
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
int periodicAlert,periodicData,ActiveConnection;
static CS101_AppLayerParameters appLayerParameters;
static CS104_APCIParameters conParameters;
static CS104_Slave slave;
void sigint_handler(int signalId)
{
	running = false;
}
void sigalarm_handler(int sig)
{
	FILE *fperiodic,*fperiodic1;
	signed short int svalue=0,di_new=0;
	char temp[50],command1[150],data[500],double_data[100];
	short unsigned int i=0,j=0,k=0;
	char gpio[][5]={"34","15","35","52","53","50","166","51","7","8"};
	int mapid=0,masdu=0,objadd=0,points=0,grp=0;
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
	printf("%02i %02i %02i %02i %02i %02i %02i\n",newTime.encodedValue[0],newTime.encodedValue[1],newTime.encodedValue[2],newTime.encodedValue[3],newTime.encodedValue[4],newTime.encodedValue[5],newTime.encodedValue[6]);
	newTime1.encodedValue[0]=newTime.encodedValue[0];
	newTime1.encodedValue[1]=newTime.encodedValue[1];
	newTime1.encodedValue[2]=newTime.encodedValue[2];
	fperiodic1 = fopen("/home/root/model/iec104string.txt","r");
	if(fperiodic1 == NULL)
	{
		printf("data is not fetching..\n");
	}
	else
	{
		while(fgets(data,sizeof(data),fperiodic1) != 0)
		{
			io=0;
			printf("data=%s\n",data);
			sscanf(data,"%d|%d|%d|%d|%d",&mapid,&masdu,&objadd,&points,&grp);
			printf("%d|%d|%d|%d|%d\n",mapid,masdu,objadd,points,grp);
			newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_PERIODIC, 0, 1, false, false);
			switch(masdu)
			{
				case 1://single point with out time tag
					if(mapid==1)
						{
							for(svalue=0;svalue<points;svalue++)
							{
							sprintf(command1,"/sys/class/gpio/gpio%s/value",gpio[svalue]);
							fperiodic = fopen(command1,"r");
							fscanf(fperiodic,"%hd",&di_new);
							fclose(fperiodic);
							if(svalue==0)
							{
								io = (InformationObject) SinglePointInformation_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD);
								objadd++;
								CS101_ASDU_addInformationObject(newAsdu, io);
							}
							else
							{
								//CS101_ASDU_addInformationObject(newAsdu, io);
							CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointInformation_create(( SinglePointInformation) io, objadd,di_new, IEC60870_QUALITY_GOOD));
							objadd++;
							}

							}
							InformationObject_destroy(io);
							CS104_Slave_enqueueASDU(slave, newAsdu);
							CS101_ASDU_destroy(newAsdu);
						}
						else if(mapid==2)
						{
							/*sprintf(command1,"i2cget -y 1 0x3e 0x11");
							fperiodic = popen(command1,"r");
							fscanf(fperiodic,"%hx",&di_single);
							pclose(fperiodic);
							objadd = objadd + points -1;
							for(svalue=points;svalue>=0;svalue--)
							{
							 di_new = (di_single >> svalue) & 1;
								if(svalue==0)
								{
									io = (InformationObject) SinglePointInformation_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD);
									objadd--;
									CS101_ASDU_addInformationObject(newAsdu, io);
								}
								else
								{
									//CS101_ASDU_addInformationObject(newAsdu, io);
								CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointInformation_create(( SinglePointInformation) io, objadd,di_new, IEC60870_QUALITY_GOOD));
								objadd--;
								}
							}
								InformationObject_destroy(io);
							CS104_Slave_enqueueASDU(slave, newAsdu);
							CS101_ASDU_destroy(newAsdu);*/
						}
						else
						{
							 printf("kuch nahi karna he..\n");
						}

					break;
				case 2://single point with cp56time time tag
					if(mapid==1)
						{
							for(svalue=0;svalue<points;svalue++)
							{
							sprintf(command1,"/sys/class/gpio/gpio%s/value",gpio[svalue]);
							fperiodic = fopen(command1,"r");
							fscanf(fperiodic,"%hd",&di_new);
							fclose(fperiodic);
							if(svalue==0)
							{
								io = (InformationObject) SinglePointWithCP56Time2a_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD,&newTime);
								objadd++;
								CS101_ASDU_addInformationObject(newAsdu, io);
							}
							else
							{
								//CS101_ASDU_addInformationObject(newAsdu, io);
							CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointWithCP56Time2a_create((SinglePointWithCP56Time2a) io, objadd, di_new, IEC60870_QUALITY_GOOD,&newTime));
							objadd++;
							}

							}
						}
						else if(mapid==2)
						{
							/*sprintf(command1,"i2cget -y 1 0x3e 0x11");
							fperiodic = popen(command1,"r");
							fscanf(fperiodic,"%hx",&di_single);
							pclose(fperiodic);
							objadd = objadd + points -1;
							for(svalue=points;svalue>=0;svalue--)
							{
							 di_new = (di_single >> svalue) & 1;
								if(svalue==0)
								{
									io = (InformationObject) SinglePointWithCP56Time2a_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD,&newTime);
									objadd--;
									CS101_ASDU_addInformationObject(newAsdu, io);
								}
								else
								{
									//CS101_ASDU_addInformationObject(newAsdu, io);
								CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointWithCP56Time2a_create((SinglePointWithCP56Time2a) io, objadd, di_new, IEC60870_QUALITY_GOOD,&newTime));
								objadd--;
								}
							}*/
						}
						else
						{
							 printf("kuch nahi karna he..\n");
						}

							InformationObject_destroy(io);
							CS104_Slave_enqueueASDU(slave, newAsdu);
							CS101_ASDU_destroy(newAsdu);

					break;
				case 3://single point with cp24time time tag
					if(mapid==1)
					{
						for(svalue=0;svalue<points;svalue++)
						{
							sprintf(command1,"/sys/class/gpio/gpio%s/value",gpio[svalue]);
							fperiodic = fopen(command1,"r");
							fscanf(fperiodic,"%hd",&di_new);
							fclose(fperiodic);
							if(svalue==0)
							{
								io = (InformationObject) SinglePointWithCP24Time2a_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD,&newTime1);
								objadd++;
								CS101_ASDU_addInformationObject(newAsdu, io);
							}
							else
							{
								//CS101_ASDU_addInformationObject(newAsdu, io);
								CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointWithCP24Time2a_create(( SinglePointWithCP24Time2a) io, objadd,di_new, IEC60870_QUALITY_GOOD,&newTime1));
								objadd++;
							}
						}
					}
					else if(mapid==2)
					{
							/*sprintf(command1,"i2cget -y 1 0x3e 0x11");
							fperiodic = popen(command1,"r");
							fscanf(fperiodic,"%hx",&di_single);
							pclose(fperiodic);
							objadd = objadd + points - 1;
							for(svalue=points;svalue>=0;svalue--)
							{
							 di_new = (di_single >> svalue) & 1;
								if(svalue==0)
								{
									io = (InformationObject) SinglePointWithCP24Time2a_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD,&newTime1);
									objadd--;
									CS101_ASDU_addInformationObject(newAsdu, io);
								}
								else
								{
									//CS101_ASDU_addInformationObject(newAsdu, io);
								CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointWithCP24Time2a_create(( SinglePointWithCP24Time2a) io, objadd,di_new, IEC60870_QUALITY_GOOD,&newTime1));
								objadd--;
								}
							}*/
						}
						else
						{
							 printf("kuch nahi karna he..\n");
						}

							InformationObject_destroy(io);
							CS104_Slave_enqueueASDU(slave, newAsdu);
							CS101_ASDU_destroy(newAsdu);
					break;
				case 4://double point with out time tag
					sprintf(command1,"/home/root/di_data.txt");
					fperiodic = fopen(command1,"r");
					fscanf(fperiodic,"%s",double_data);
					fclose(fperiodic);
					if(double_data[0]=='*' && double_data[1]=='|')
					{
				 		for(i=2,j=0;double_data[i]!='|';i++,j++)
	                    			{
	                    				temp[j]=double_data[i];
							j++;
							temp[j]='\0';
	                    				sscanf(temp,"%hd",&di_new);
	                    				if(k==0)
	                    				{
	                    					io = (InformationObject) DoublePointInformation_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD);
	                    					objadd++;
	                    					CS101_ASDU_addInformationObject(newAsdu, io);
	                    				}
	                    				else
	                    				{
	                    					//CS101_ASDU_addInformationObject(newAsdu, io);
	                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)DoublePointInformation_create(( DoublePointInformation) io, objadd,di_new, IEC60870_QUALITY_GOOD));
	                    					objadd++;
	                    				}
	                    				j=-1;
	                    				k++;
	                    			}
	                  		  }
					InformationObject_destroy(io);
					CS104_Slave_enqueueASDU(slave, newAsdu);
	                   		CS101_ASDU_destroy(newAsdu);
					break;
				case 5://double point with cp56time time tag
					sprintf(command1,"/home/root/di_data.txt");
					fperiodic = fopen(command1,"r");
					fscanf(fperiodic,"%s",double_data);
					fclose(fperiodic);
					if(double_data[0]=='*' && double_data[1]=='|')
					{
						 for(i=2,j=0;double_data[i]!='|';i++,j++)
	                    			 {
	                    				temp[j]=double_data[i];
							j++;
							temp[j]='\0';
	                    				sscanf(temp,"%hd",&di_new);
	                    				if(k==0)
	                    				{
	                    					io = (InformationObject) DoublePointWithCP56Time2a_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD,&newTime);
	                    					objadd++;
	                    					CS101_ASDU_addInformationObject(newAsdu, io);
	                    				}
	                    				else
	                    				{
	                    					//CS101_ASDU_addInformationObject(newAsdu, io);
	                    					CS101_ASDU_addInformationObject(newAsdu, (InformationObject)DoublePointWithCP56Time2a_create(( DoublePointWithCP56Time2a) io, objadd,di_new, IEC60870_QUALITY_GOOD,&newTime));
	                    					objadd++;
	                    				}
	                    				j=-1;
	                    				k++;
	                    			}
	                  		}
					InformationObject_destroy(io);
					CS104_Slave_enqueueASDU(slave, newAsdu);
	                   		CS101_ASDU_destroy(newAsdu);
					break;
				case 6://double point with cp24time time tag
					sprintf(command1,"/home/root/di_data.txt");
					fperiodic = fopen(command1,"r");
					fscanf(fperiodic,"%s",double_data);
					fclose(fperiodic);
					if(double_data[0]=='*' && double_data[1]=='|')
					{
						for(i=2,j=0;double_data[i]!='|';i++,j++)
	                    			{
	                    			 	temp[j]=double_data[i];
							j++;
							temp[j]='\0';
	                    				sscanf(temp,"%hd",&di_new);
	                    					if(k==0)
	                    					{
	                    						io = (InformationObject) DoublePointWithCP24Time2a_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD,&newTime1);
	                    						objadd++;
	                    						CS101_ASDU_addInformationObject(newAsdu, io);
	                    					}
	                    					else
	                    					{
	                    					//CS101_ASDU_addInformationObject(newAsdu, io);
	                    						CS101_ASDU_addInformationObject(newAsdu, (InformationObject)DoublePointWithCP24Time2a_create(( DoublePointWithCP24Time2a) io, objadd,di_new, IEC60870_QUALITY_GOOD,&newTime1));
	                    						objadd++;
	                    					}
	                    					j=-1;
	                    					k++;
	                    			}
	                  		}
					InformationObject_destroy(io);
					CS104_Slave_enqueueASDU(slave, newAsdu);
	                   		CS101_ASDU_destroy(newAsdu);
					break;
				case 7://Mesasurd scaled point with out time tag

					break;
				case 8://Mesasurd scaled point with cp56time time tag

					break;
				case 9://Mesasurd scaled point with cp24time time tag

					break;
				case 10	://Mesasurd short (float) point with out time tag

					break;
				case 11://Mesasurd short (float) point with cp56time time tag

					break;
				case 12://Mesasurd short (float) point with cp24time time tag

					break;
				case 13://Mesasurd normalized point with out time tag

					break;
				case 14://Mesasurd normalized point with cp56time time tag
					break;
				case 15://Mesasurd normalized point with cp24time time tag

					break;
				case 16://bitstring32 point with out time tag

					break;
				case 17://bitstring32 point with cp56time time tag

					break;
				case 18://bitstring32 point with cp24time time tag

					break;
				default:
					printf("dont know what to do\n");
					break;
			}
		}
	}
	fclose(fperiodic1);
	periodicData=60;
	signal(SIGALRM, sigalarm_handler);
	alarm(periodicData);
}
void
printCP56Time2a(CP56Time2a time)
{
	printf("%02i:%02i:%02i %02i/%02i/%04i", CP56Time2a_getHour(time),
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
    printf("Process time sync command with time "); printCP56Time2a(newTime); printf("\n");
    sprintf(command,"timedatectl set-time \"20%02i-%02i-%02i %02i:%02i:%02i\"",newTime->encodedValue[6],newTime->encodedValue[5],newTime->encodedValue[4],newTime->encodedValue[3],newTime->encodedValue[2],  CP56Time2a_getSecond(newTime));
    //printf("commad=%s\n",command);
    system(command);
    return true;
}
static bool
interrogationHandler(void* parameter, IMasterConnection connection, CS101_ASDU asdu, uint8_t qoi)
{
	printf("Received interrogation for group %i\n", qoi);
	FILE *fintero,*fintero1;
	signed short int svalue=0,di_new=0;
	char temp[50],command1[150],data[500],double_data[100];
	short unsigned int i=0,j=0,k=0;
	char gpio[][5]={"34","15","35","52","53","50","166","51","7","8"};
	int mapid=0,masdu=0,objadd=0,points=0,grp=0;
	InformationObject io;
	CS101_ASDU newAsdu ;
	struct sCP56Time2a newTime;
	struct sCP24Time2a  newTime1;
	if (qoi == 20)
	{ 	//only handle station interrogation
		CS101_AppLayerParameters alParams = IMasterConnection_getApplicationLayerParameters(connection);
		IMasterConnection_sendACT_CON(connection, asdu, false);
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
		printf("%02i %02i %02i %02i %02i %02i %02i \n",newTime.encodedValue[0],newTime.encodedValue[1],newTime.encodedValue[2],newTime.encodedValue[3],newTime.encodedValue[4],newTime.encodedValue[5],newTime.encodedValue[6]);
		newTime1.encodedValue[0]=newTime.encodedValue[0];
		newTime1.encodedValue[1]=newTime.encodedValue[1];
		newTime1.encodedValue[2]=newTime.encodedValue[2];
		fintero1 = fopen("/home/root/model/iec104string.txt","r");
		if(fintero1 == NULL)
		{
			printf("data fetching is not done..\n");
			//pclose(fintero1);
		}
		else
		{
			while(fgets(data,sizeof(data),fintero1)!=0)
			{	io=0;
				printf("data=%s\n",data);
				sscanf(data,"%d|%d|%d|%d|%d",&mapid,&masdu,&objadd,&points,&grp);
				printf("%d|%d|%d|%d|%d\n",mapid,masdu,objadd,points,grp);
				newAsdu = CS101_ASDU_create(alParams, false, CS101_COT_INTERROGATED_BY_STATION,0, 1, false, false);
				k=0;
				printf("passes the interrro\n");
				switch(masdu)
				{
					case 1://single point without time
						if(mapid==1)
						{
							for(svalue=0;svalue<points;svalue++)
							{
								sprintf(command1,"/sys/class/gpio/gpio%s/value",gpio[svalue]);
								printf("command=%s\n",command1);
								fintero = fopen(command1,"r");
								fscanf(fintero,"%hd",&di_new);
								pclose(fintero);
								if(svalue==0)
								{
									io = (InformationObject) SinglePointInformation_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD);
									objadd++;
									CS101_ASDU_addInformationObject(newAsdu, io);
								}
								else
								{
									//CS101_ASDU_addInformationObject(newAsdu, io);
									CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointInformation_create(( SinglePointInformation) io, objadd,di_new, IEC60870_QUALITY_GOOD));
									objadd++;
								}
							}
						}
						InformationObject_destroy(io);
						IMasterConnection_sendASDU(connection, newAsdu);
						CS101_ASDU_destroy(newAsdu);
						break;
					case 2://single point with cp56time time tag
						if(mapid==1)
						{
							for(svalue=0;svalue<points;svalue++)
							{
								sprintf(command1,"/sys/class/gpio/gpio%s/value",gpio[svalue]);
								fintero = fopen(command1,"r");
								fscanf(fintero,"%hd",&di_new);
								fclose(fintero);
								if(svalue==0)
								{
									io = (InformationObject) SinglePointWithCP56Time2a_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD,&newTime);
									objadd++;
									CS101_ASDU_addInformationObject(newAsdu, io);
								}
								else
								{
									//CS101_ASDU_addInformationObject(newAsdu, io);
									CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointWithCP56Time2a_create((SinglePointWithCP56Time2a) io, objadd, di_new, IEC60870_QUALITY_GOOD,&newTime));
									objadd++;
								}

							}
						}
						InformationObject_destroy(io);
						IMasterConnection_sendASDU(connection, newAsdu);
						CS101_ASDU_destroy(newAsdu);
						break;
					case 3://single point with cp24time time tag
						if(mapid==1)
						{
							for(svalue=0;svalue<points;svalue++)
							{
								sprintf(command1,"/sys/class/gpio/gpio%s/value",gpio[svalue]);
								fintero = fopen(command1,"r");
								fscanf(fintero,"%hd",&di_new);
								fclose(fintero);
								if(svalue==0)
								{
									io = (InformationObject) SinglePointWithCP24Time2a_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD,&newTime1);
									objadd++;
									CS101_ASDU_addInformationObject(newAsdu, io);
								}
								else
								{
									//CS101_ASDU_addInformationObject(newAsdu, io);
									CS101_ASDU_addInformationObject(newAsdu, (InformationObject)SinglePointWithCP24Time2a_create(( SinglePointWithCP24Time2a) io, objadd,di_new, IEC60870_QUALITY_GOOD,&newTime1));
									objadd++;
								}
							}
						}
						InformationObject_destroy(io);
						IMasterConnection_sendASDU(connection, newAsdu);
						CS101_ASDU_destroy(newAsdu);
						break;
					case 4://double point with out time tag
							sprintf(command1,"/home/root/di_data.txt");
							fintero = fopen(command1,"r");
							fscanf(fintero,"%s",double_data);
							fclose(fintero);
							if(double_data[0]=='*' && double_data[1]=='|')
							{
								for(i=2,j=0;double_data[i]!='|';i++,j++)
								{
									temp[j]=double_data[i];
									j++;
									temp[j]='\0';
									sscanf(temp,"%hd",&di_new);
									if(k==0)
									{
										io = (InformationObject) DoublePointInformation_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD);
										objadd++;
										CS101_ASDU_addInformationObject(newAsdu, io);
									}
									else
									{
										//CS101_ASDU_addInformationObject(newAsdu, io);
										CS101_ASDU_addInformationObject(newAsdu, (InformationObject)DoublePointInformation_create(( DoublePointInformation) io, objadd,di_new, IEC60870_QUALITY_GOOD));
										objadd++;
									}
									j=-1;
									k++;
								}
							}
							InformationObject_destroy(io);
							IMasterConnection_sendASDU(connection, newAsdu);
							CS101_ASDU_destroy(newAsdu);
						break;
					case 5://double point with cp56time time tag
							sprintf(command1,"/home/root/di_data.txt");
							fintero = fopen(command1,"r");
							fscanf(fintero,"%s",double_data);
							fclose(fintero);
							if(double_data[0]=='*' && double_data[1]=='|')
							{
								for(i=2,j=0;double_data[i]!='|';i++,j++)
								{
									temp[j]=double_data[i];
									j++;
									temp[j]='\0';
									sscanf(temp,"%hd",&di_new);
									if(k==0)
									{
										io = (InformationObject) DoublePointWithCP56Time2a_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD,&newTime);
										objadd++;
										CS101_ASDU_addInformationObject(newAsdu, io);
									}
									else
									{
										//CS101_ASDU_addInformationObject(newAsdu, io);
										CS101_ASDU_addInformationObject(newAsdu, (InformationObject)DoublePointWithCP56Time2a_create(( DoublePointWithCP56Time2a) io, objadd,di_new, IEC60870_QUALITY_GOOD,&newTime));
										objadd++;
									}
									j=-1;
									k++;
								}
							}
						InformationObject_destroy(io);
						IMasterConnection_sendASDU(connection, newAsdu);
						CS101_ASDU_destroy(newAsdu);
						break;
					case 6://double point with cp24time time tag
						sprintf(command1,"/home/root/di_data.txt");
						fintero = fopen(command1,"r");
						fscanf(fintero,"%s",double_data);
						fclose(fintero);
						if(double_data[0]=='*' && double_data[1]=='|')
						{
							for(i=2,j=0;double_data[i]!='|';i++,j++)
							{
								temp[j]=double_data[i];
								j++;
								temp[j]='\0';
								sscanf(temp,"%hd",&di_new);
								if(k==0)
								{
									io = (InformationObject) DoublePointWithCP24Time2a_create(NULL, objadd, di_new, IEC60870_QUALITY_GOOD,&newTime1);
									objadd++;
									CS101_ASDU_addInformationObject(newAsdu, io);
								}
								else
								{
									//CS101_ASDU_addInformationObject(newAsdu, io);
									CS101_ASDU_addInformationObject(newAsdu, (InformationObject)DoublePointWithCP24Time2a_create(( DoublePointWithCP24Time2a) io, objadd,di_new, IEC60870_QUALITY_GOOD,&newTime1));
									objadd++;
								}
								j=-1;
								k++;
							}
						}
						InformationObject_destroy(io);
						IMasterConnection_sendASDU(connection, newAsdu);
						CS101_ASDU_destroy(newAsdu);
						break;
					case 7://Mesasurd scale point with out time tag
						break;
					case 8://Mesasurd scale point with cp56time time tag
						break;
					case 9://Mesasurd scale point with cp24time time tag
						break;
					case 10	://Mesasurd short(float) point with out time tag
						break;
					case 11://Mesasurd short(float) point with cp56time time tag
						break;
					case 12://Mesasurd short(float) point with cp24time time tag
						break;
					case 13://Mesasurd normalized point with out time tag
						break;
					case 14://Mesasurd normalized point with cp56time time tag
						break;
					case 15://Mesasurd normalized point with cp24time time tag
						break;
					case 16://bitstring32 point with out time tag
						break;
					case 17://bitstring32 point with cp56time time tag
						break;
					case 18://bitstring32 point with cp24time time tag
						break;
					default:
						printf("dont know what to do\n");
						break;
				}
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
FILE *fasdu;
int Short_pulse;
char command[100]={0};
fasdu=fopen("cat /home/root/model/pulse.txt","r");
fscanf(fasdu,"%d",&Short_pulse);
pclose(fasdu);
printf("pulse duration in ms : %d",Short_pulse);
Short_pulse = Short_pulse/1000;
	if (CS101_ASDU_getTypeID(asdu) == C_SC_NA_1) {
		printf("received single command\n");

		if  (CS101_ASDU_getCOT(asdu) == CS101_COT_ACTIVATION) {
			InformationObject io = CS101_ASDU_getElement(asdu, 0);

			if (InformationObject_getObjectAddress(io) == 5000) {
				SingleCommand sc = (SingleCommand) io;

				printf("IOA: %i switch to %i selectedstat is %i\n", InformationObject_getObjectAddress(io),
						SingleCommand_getState(sc),SingleCommand_isSelect(sc));
				CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
				sprintf(command,"/home/root/odissa_juice %d &",Short_pulse);
				system(command);
			}
			else
				CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_IOA);

			InformationObject_destroy(io);
		}
		else
			CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_COT);

		IMasterConnection_sendASDU(connection, asdu);

		return true;
	}
	if (CS101_ASDU_getTypeID(asdu) == C_DC_NA_1) {
		printf("received double command\n");

		if  (CS101_ASDU_getCOT(asdu) == CS101_COT_ACTIVATION) {
			InformationObject io = CS101_ASDU_getElement(asdu, 0);

			if (InformationObject_getObjectAddress(io) == 5000) {
				DoubleCommand sc = (DoubleCommand) io;

				printf("IOA: %i switch to %i\n", InformationObject_getObjectAddress(io),
						DoubleCommand_getState(sc));
				CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
				CS101_ASDU_setCOT(asdu, CS101_COT_ACTIVATION_CON);
				sprintf(command,"/home/root/odissa_juice %d &",Short_pulse);
				system(command);
			}
			else
				CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_IOA);

			InformationObject_destroy(io);
		}
		else
			CS101_ASDU_setCOT(asdu, CS101_COT_UNKNOWN_COT);

		IMasterConnection_sendASDU(connection, asdu);

		return true;
	}

	return false;
}

	static bool
connectionRequestHandler(void* parameter, const char* ipAddress)
{
	char ip1[20],ip2[20],ip3[20],ip4[20],p1[5],p2[5],p3[5],p4[5],peanble[5];
	printf("New connection from %s\n", ipAddress);
	FILE *fip;
	fip=popen("sqlite3 /www/pages/iec104/db/iec104 \'select ip1,ip2,ip3,ip4,p1,p2,p3,p4,penable from iecConfig\'","r");
	fscanf(fip,"%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]",ip1,ip2,ip3,ip4,p1,p2,p3,p4,peanble);
	pclose(fip);
	printf("%s %s %s %s %s %s %s %s %s ",ip1,ip2,ip3,ip4,p1,p2,p3,p4,peanble);
	if ((!strcmp(ipAddress,ip1)||!strcmp(ipAddress,ip2)||!strcmp(ipAddress,ip3)||!strcmp(ipAddress,ip4))||!strcmp(ip1,"127.0.0.1"))
	{
		if(peanble[0]=='0')
		{
			if (periodicAlert==0)
			{
				periodicData=atoi(p1);
				signal(SIGALRM, sigalarm_handler);
				alarm(periodicData);
				printf("periodic on..\n");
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
}
int spontaneousData(int ret)
{
	FILE *fmain,*flocal;
	uint8_t mapid;
	int newadd,addr;
	unsigned int srno;
	uint16_t single,single1;
	uint16_t i=0,j=0,c=0;
	int16_t svalue;
	uint16_t pr,points,asduadd;
	char buf[200],command1[200],data1[500],double_data[100],sqldata[500];
	char temp[80];
	char count[]={"sqlite3 /home/digi/spontaneous 'select count(*) from spontaneous'"};
	char query[]={"sqlite3 /home/digi/spontaneous 'select * from spontaneous order by srno asc limit 1'"};
	char gpio[][5]={"34","15","35","52","53","50","166","51","7","8"};
	struct sCP56Time2a newTime,sqlnewTime;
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
	printf("spontenous time : %02i %02i %02i %02i %02i %02i %02i \n",newTime.encodedValue[0],newTime.encodedValue[1],newTime.encodedValue[2],newTime.encodedValue[3],newTime.encodedValue[4],newTime.encodedValue[5],newTime.encodedValue[6]);

	fmain=fopen("/home/root/model/perofchange.txt","r");
	if(fmain == NULL)
	{
		printf("data fetched for spantenous failed");
	}
	else
	{
		printf("data fetched ..\n");
		while(fgets(buf,sizeof(buf),fmain)!=0)
		{
			//printf("data fetched ..=%s\n",buf);
			// usleep(750);
			sscanf(buf,"%hhu|%hu|%hu|%d|%hu",&mapid,&pr,&asduadd,&addr,&points);
			newadd = addr;
			printf("newadd=%d\n",newadd);
			if(asduadd ==1|| asduadd == 2 || asduadd == 3)
			{
				if(mapid==1)
				{
					for(svalue=0;svalue<points;svalue++)
					{
						sprintf(command1,"/sys/class/gpio/gpio%s/value",gpio[svalue]);
						flocal = fopen(command1,"r");
						fscanf(flocal,"%hd",&single);
						fclose(flocal);
						sprintf(command1,"/home/root/Desktop/%d.txt",newadd);
						flocal = fopen(command1,"r");
						fscanf(flocal,"%hd",&single1);
						fclose(flocal);
						if(single!=single1)
						{
							printf("value changed..\n");
							sprintf(command1,"echo -n \"%d\" > /home/root/Desktop/%d.txt",single1,newadd);
							//printf("command=%s\n",command);
							system(command1);
							if(ActiveConnection>0)
							{
								newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
								io =(InformationObject) SinglePointWithCP56Time2a_create(NULL, newadd, single1, IEC60870_QUALITY_GOOD,&newTime);
								CS101_ASDU_addInformationObject(newAsdu, io);
								InformationObject_destroy(io);
								CS104_Slave_enqueueASDU(slave, newAsdu);
								CS101_ASDU_destroy(newAsdu);
							}
							else
							{
								sprintf(sqldata,"sqlite3 /home/digi/spontaneous 'insert into spontaneous(asduaddr,ioa,value,sech,secl,min,hr,day,mon,year) values(%d,%d,%d,%02i,%02i,%02i,%02i,%02i,%02i,%02i')'",asduadd,newadd,single1,newTime.encodedValue[0],newTime.encodedValue[1],newTime.encodedValue[2],newTime.encodedValue[3],newTime.encodedValue[4],newTime.encodedValue[5],newTime.encodedValue[6]);
								system(sqldata);
							}
						}
						else
						{
							sprintf(command1,"echo -n \"%d\" > /home/root/Desktop/%d.txt",single1,newadd);
							//  printf("command=%s\n",command);
							system(command1);
						}
						newadd++;
						}
					}
				}
				else if(asduadd ==4|| asduadd == 5 || asduadd == 6)
				{
					/*sprintf(command1,"cat /home/root/di_data.txt");
					flocal = popen(command1,"r");
					fscanf(flocal,"%s",double_data);
					pclose(flocal);
					printf("double_data=%s\n",double_data);
					if(double_data[0]=='*' && double_data[1]=='|')
					{
						for(i=2,j=0;double_data[i]!='|';i++,j++)
						{
							temp[j]=double_data[i];
							j++;
							temp[j]='\0';
							//printf("temp=%s\n",temp);
							sscanf(temp,"%hd",&single1);
							sprintf(command1,"/home/root/Desktop/%d.txt",newadd);
							flocal=fopen(command1,"r");
							fscanf(flocal,"%hd",&single);
							fclose(flocal);
							if(single!=single1)
							{
								printf("value changed..\n");
								sprintf(command1,"echo -n \"%d\" > /home/root/Desktop/%d.txt",single1,newadd);
								//printf("command=%s\n",command);
								system(command1);
								if(ActiveConnection>0)
								{
									newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
									io = (InformationObject) DoublePointWithCP56Time2a_create(NULL, newadd, single1, IEC60870_QUALITY_GOOD,&newTime);
									CS101_ASDU_addInformationObject(newAsdu, io);
									InformationObject_destroy(io);
									CS104_Slave_enqueueASDU(slave, newAsdu);
									CS101_ASDU_destroy(newAsdu);
								}
								else
								{
									sprintf(sqldata,"sqlite3 /home/digi/spontaneous 'insert into spontaneous(asduaddr,ioa,value,sech,secl,min,hr,day,mon,year) values(%d,%d,%d,%02i,%02i,%02i,%02i,%02i,%02i,%02i)'",asduadd,newadd,single1,newTime.encodedValue[0],newTime.encodedValue[1],newTime.encodedValue[2],newTime.encodedValue[3],newTime.encodedValue[4],newTime.encodedValue[5],newTime.encodedValue[6]);
									system(sqldata);
								}
							}
							else
							{
								sprintf(command1,"echo -n \"%d\" > /home/root/Desktop/%d.txt",single1,newadd);
								//  printf("command=%s\n",command);
								system(command1);
							}
							newadd++;
							j=-1;
						}
					}*/
				}
				memset(command1,0,sizeof(command1));
				memset(buf,0,sizeof(buf));
				memset(data1,0,sizeof(data1));
			}
		}
		fclose(fmain);
		flocal=popen(count,"r");
		fscanf(flocal,"%hd",&c);
		pclose(flocal);
		while(c>0)
		{
			flocal=popen(query,"r");
			while(fgets(buf,sizeof(buf),flocal)!=0)
			{

			}
			pclose(flocal);
			printf("resp=%s\n",buf);
			sscanf(buf,"%d|%hu|%d|%hu|%02hhi|%02hhi|%02hhi|%02hhi|%02hhi|%02hhi|%02hhi,",&srno,&asduadd,&addr,&single1,&sqlnewTime.encodedValue[0],&sqlnewTime.encodedValue[1],&sqlnewTime.encodedValue[2],&sqlnewTime.encodedValue[3],&sqlnewTime.encodedValue[4],&sqlnewTime.encodedValue[5],&sqlnewTime.encodedValue[6]);
			if(ActiveConnection>0)
			{
				newAsdu = CS101_ASDU_create(appLayerParameters, false, CS101_COT_SPONTANEOUS, 0, 1, false, false);
				io = (InformationObject) DoublePointWithCP56Time2a_create(NULL, addr, single1, IEC60870_QUALITY_GOOD,&newTime);
				CS101_ASDU_addInformationObject(newAsdu, io);
				InformationObject_destroy(io);
				CS104_Slave_enqueueASDU(slave, newAsdu);
				CS101_ASDU_destroy(newAsdu);
				sprintf(sqldata,"sqlite3 /home/digi/spontaneous 'delete from spontaneous where srno=%d'",srno);
				system(sqldata);
			}
			else
			{
			 break;
			}
		}
		return(1);
}
	int
main(int argc, char** argv)
{
	FILE *fnew;
	int openConnections = 0;
	int PORT;
	int ret;
	char port1[7],ip1[18],ip2[18],ip3[18],ip4[18],t0[5],t1[5],t2[5],t3[5],k1[5],w[5],asdu1[4],p1[5],p2[5],p3[5],p4[5],tout[7];
	fnew=popen("cat /home/root/model/104config.txt","r");
	fscanf(fnew,"%7[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]|%20[^|]",port1,ip1,ip2,ip3,ip4,t0,t1,t2,t3,k1,w,asdu1,p1,p2,p3,p4,tout);
	pclose(fnew);
	printf("port =%s,ip=%s,ip2=%s,ip3=%s,ip4=%s,t0=%s,t1=%s,t2=%s,t3=%s,k=%s,w=%s,asdu1=%s,p1=%s,p2=%s,p3=%s,p4=%s,tout=%s\n",port1,ip1,ip2,ip3,ip4,t0,t1,t2,t3,k1,w,asdu1,p1,p2,p3,p4,tout);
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
	conParameters = CS104_Slave_getConnectionParameters(slave);
	conParameters->t0 = atoi(t0);
	conParameters->t1 = atoi(t1);
   	conParameters->t2 = atoi(t2);
   	conParameters->t3 = atoi(t3);
   	conParameters->k = atoi(k1);
	conParameters->w = atoi(w);
	printf("t1= %d  \n",conParameters->t1);

	/* set the callback handler for the clock synchronization command */
	CS104_Slave_setClockSyncHandler(slave, clockSyncHandler, NULL);

	/* set the callback handler for the interrogation command */
	CS104_Slave_setInterrogationHandler(slave, interrogationHandler, NULL);

	/* set handler for other message types */
	CS104_Slave_setASDUHandler(slave, asduHandler, NULL);

	CS104_Slave_setConnectionRequestHandler(slave, connectionRequestHandler, NULL);

	/* Set server mode to allow multiple clients using the application layer
	 * NOTE: library has to be compiled with CONFIG_CS104_SUPPORT_SERVER_MODE_CONNECTION_IS_REDUNDANCY_GROUP enabled (=1)
	 */
	CS104_Slave_setServerMode(slave, CS104_MODE_CONNECTION_IS_REDUNDANCY_GROUP);

	CS104_Slave_start(slave);

	if (CS104_Slave_isRunning(slave) == false) {
		printf("Starting server failed!\n");
		goto exit_program;
	}
	ret=0;
	while (running)
	{
		int connectionsCount = CS104_Slave_getOpenConnections(slave);
		if (connectionsCount != openConnections)
		{
			openConnections = connectionsCount;
			printf("Connected clients: %i\n", openConnections);
			ActiveConnection=openConnections;
		}
		Thread_sleep(1500);
		ret = spontaneousData(ret);
		printf("ret=%d\n",ret);
		// sleep(1);
	}

	CS104_Slave_stop(slave);

exit_program:
	CS104_Slave_destroy(slave);
}
