#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
int i, j, k;
int lenght, dvalue, p1, p2, tvalue;
short signed int scaledValue, scaledValue1;
int main(int argc, char *argv[])
{
	FILE *fp, *fp1;
	int asdu = 0, point = 0, objAdd = 0, rowIdd = 0, iec104FileDataCtr = 0;
	// float ymin,ymax,xmin,xmax;
	float y, x;
	float slope, b_yintercept, value, fvalue;
	char buf[200], command[300];
	char convdata[250] = {0};
	unsigned char temp[80], data[500], temp1[50], fileName[20] = {0}, iec104FileDataBuf[500] = {0}, channelName[5] = {0};

	// sprintf(command,"sqlite3 /var/www/html/iec104/db/iec104 \'select object_address,lower_limit,upper_limit,slave_type,points from map where mapid=%s\'",argv[2]);
	// printf("%s\n",command);
	// fp=popen(command,"r");
	// fscanf(fp,"%d|%f|%f|%d|%d",&objAdd,&ymin,&ymax,&asdu,&point);
	// printf(" ymin=%f ymax=%f asdu=%d point=%d\n",ymin,ymax,asdu,point);
	// pclose(fp);
	sscanf(argv[1], "%d", &rowIdd);
	sscanf(argv[2], "%d", &objAdd);
	sscanf(argv[3], "%d", &asdu);
	sscanf(argv[4], "%d", &point);
	sscanf(argv[5], "%f", &b_yintercept);
	sscanf(argv[6], "%f", &slope);

	printf("\nArgument count : %d\n", argc);
	/*for analog input conversation program 7 parameters are sent as cli args */
	if (argc > 7)
	{
		sscanf(argv[7], "%s", channelName);
		printf("channel name : %s\n", channelName);
		sprintf(fileName, "%s.txt", channelName);
	}
	else
	{ /* for modbus tcp and serial spa*/
		sprintf(fileName, "id%d.txt", rowIdd);
	}

	printf("* SPAM CONVERSATION *\n");
	printf("\nFilename : %s\n", fileName);
	printf("rowid=%d, object_address=%d, asdu=%d point=%d b_yintercept=%f slope=%f\n", rowIdd, objAdd, asdu, point, b_yintercept, slope);
	if (asdu >= 13 && asdu <= 15) //MEASURED NORMALIZED
	{
		// slope = (ymax-ymin)/(xmax-xmin);

		printf("slope=%f\n", slope);
		// b_yintercept = ymin-(slope * xmin);
		//printf("b_yintercept=%f\n",b_yintercept);
		sprintf(command, "/var/www/html/iec104/data_text/%s", fileName);
		fp1 = fopen(command, "r");
		while (fgets(data, sizeof(data), fp1) != 0)
		{
		}
		fclose(fp1);
		lenght = strlen(data);
		data[strlen(data)] = ',';
		//printf("data=%s\n",data);
		//printf(" data[%d]=%c\n",lenght,data[lenght-1]);
		k = 0;
		for (i = 0, j = 0; data[i] != '\0'; i++, j++)
		{
			temp[j] = data[i];
			//printf("temp[]=%c\n",temp[j]);
			if (temp[j] == ',')
			{
				temp[j] = '\0';
				//printf("temp=%s\n",temp);
				sscanf(temp, "%hd", &scaledValue1);
				//printf("oldvalue=%f\n",value);
				scaledValue = (slope * scaledValue1) + b_yintercept;
				printf("oldvalue = %hd  finalvalue = %hd \n", scaledValue1, scaledValue);
				if (k < point)
				{
					if (k == 0)
					{
						sprintf(temp1, "%hd", scaledValue);

						// sprintf(command, "echo -n \"%hd\" > /var/www/html/iec104/data_text/%d.txt", scaledValue, objAdd);
						// system(command);
					}
					else
					{
						sprintf(temp1, ",%hd", scaledValue);

						// sprintf(command, "echo -n \",%hd\" >> /var/www/html/iec104/data_text/%d.txt", scaledValue, objAdd);
						// system(command);
					}
					strcat(iec104FileDataBuf, temp1);
				}
				j = -1;
				k++;
			}
		}
		sprintf(command, "echo -n \"%s\" > /var/www/html/iec104/data_text/%d.txt", iec104FileDataBuf, objAdd);
		printf("command=%s\n", command);
		system(command);
	}
	else if (asdu >= 7 && asdu <= 9) //MEASURED SCALED
	{
		// slope = (ymax-ymin)/(xmax-xmin);
		printf("slope=%f\n", slope);
		// b_yintercept = ymin-(slope * xmin);
		//printf("b_yintercept=%f\n",b_yintercept);
		sprintf(command, "/var/www/html/iec104/data_text/%s", fileName);
		fp1 = fopen(command, "r");
		while (fgets(data, sizeof(data), fp1) != 0)
		{
		}
		fclose(fp1);
		lenght = strlen(data);
		data[strlen(data)] = ',';
		//printf("data=%s\n",data);
		//printf(" data[%d]=%c\n",lenght,data[lenght-1]);
		k = 0;
		for (i = 0, j = 0; data[i] != '\0'; i++, j++)
		{
			temp[j] = data[i];
			//printf("temp[]=%c\n",temp[j]);
			if (temp[j] == ',')
			{
				temp[j] = '\0';
				//printf("temp=%s\n",temp);
				sscanf(temp, "%hd", &scaledValue1);
				//printf("oldvalue=%f\n",value);
				scaledValue = (slope * scaledValue1) + b_yintercept;
				printf("oldvalue = %hd  finalvalue = %hd \n", scaledValue1, scaledValue);
				if (k < point)
				{
					if (k == 0)
					{
						sprintf(temp1, "%hd", scaledValue);

						// sprintf(command, "echo -n \"%hd\" > /var/www/html/iec104/data_text/%d.txt", scaledValue, objAdd);
						// system(command);
					}
					else
					{
						sprintf(temp1, ",%hd", scaledValue);

						// sprintf(command, "echo -n \",%hd\" >> /var/www/html/iec104/data_text/%d.txt", scaledValue, objAdd);
						// system(command);
					}
					strcat(iec104FileDataBuf, temp1);
				}
				j = -1;
				k++;
			}
		}
		sprintf(command, "echo -n \"%s\" > /var/www/html/iec104/data_text/%d.txt", iec104FileDataBuf, objAdd);
		printf("command=%s\n", command);
		system(command);
	}
	else if (asdu >= 10 && asdu <= 12) ///FLOAT
	{
		printf("FLOAT ASDU COMPARISON **\r\n");
		// slope = (ymax-ymin)/(xmax-xmin);
		// printf("slope=%f\n",slope);
		// b_yintercept = ymin-(slope * xmin);
		//printf("b_yintercept=%f\n",b_yintercept);
		sprintf(command, "/var/www/html/iec104/data_text/%s", fileName);
		fp1 = fopen(command, "r");
		while (fgets(data, sizeof(data), fp1) != 0)
		{
		}
		fclose(fp1);
		lenght = strlen(data);
		data[strlen(data)] = ',';
		printf("data=%s\n", data);
		//printf(" data[%d]=%c\n",lenght,data[lenght-1]);
		k = 0;
		for (i = 0, j = 0; data[i] != '\0'; i++, j++)
		{
			temp[j] = data[i];
			//printf("temp[]=%c\n",temp[j]);
			if (temp[j] == ',')
			{
				temp[j] = '\0';
				//printf("temp=%s\n",temp);
				sscanf(temp, "%f", &value);
				//printf("oldvalue=%f\n",value);
				fvalue = (slope * value) + b_yintercept;
				printf("oldvalue = %f ,finalvalue = %f , k = %d, point = %d\n", value, fvalue, k, point);
				if (k < point)
				{
					if (k == 0)
					{
						sprintf(temp1, "%f", fvalue);
						// sprintf(command, "echo -n \"%f\" > /var/www/html/iec104/data_text/%d.txt", fvalue, objAdd);
						// system(command);
					}
					else
					{
						sprintf(temp1, ",%f", fvalue);
						// sprintf(command, "echo -n \",%f\" >> /var/www/html/iec104/data_text/%d.txt", fvalue, objAdd);
						// system(command);
					}
					strcat(iec104FileDataBuf, temp1);
				}
				j = -1;
				k++;
			}
		}

		sprintf(command, "echo -n \"%s\" > /var/www/html/iec104/data_text/%d.txt", iec104FileDataBuf, objAdd);
		printf("command=%s\n", command);
		system(command);

		printf("\n============= spam finished =========================\n");
	}
	else if (asdu >= 1 && asdu <= 3) //SINGLE POINT
	{
		sprintf(command, "/var/www/html/iec104/data_text/%s", fileName);
		fp1 = fopen(command, "r");
		while (fgets(data, sizeof(data), fp1) != 0)
		{
		}
		fclose(fp1);
		lenght = strlen(data);
		data[strlen(data)] = ',';
		printf("data=%s\n", data);
		printf(" data[%d]=%c\n", lenght, data[lenght - 1]);
		k = 0;
		for (i = 0, j = 0; data[i] != '\0'; i++, j++)
		{
			temp[j] = data[i];
			//printf("temp[]=%c\n",temp[j]);
			if (temp[j] == ',')
			{
				temp[j] = '\0';
				if (k < point)
				{
					if (k == 0)
					{
						sprintf(&iec104FileDataBuf[iec104FileDataCtr], "%c", temp[0]);

						// sprintf(command, "echo -n \"%c\" > /var/www/html/iec104/data_text/%d.txt", temp[0], objAdd);
						system(command);
					}
					else
					{
						sprintf(&iec104FileDataBuf[iec104FileDataCtr], ",%c", temp[0]);
						iec104FileDataCtr++;
						// sprintf(command, "echo -n \",%c\" >> /var/www/html/iec104/data_text/%d.txt", temp[0], objAdd);
						// system(command);
					}
					iec104FileDataCtr++;
				}
				j = -1;
				k++;
			}
		}
		printf("\n final converted value = %s\n", iec104FileDataBuf);
		sprintf(command, "echo -n \"%s\" > /var/www/html/iec104/data_text/%d.txt", iec104FileDataBuf, objAdd);
		system(command);
	}
	else if (asdu >= 4 && asdu <= 6) //DOUBLE POINT
	{
		printf("\nDouble Point \n");
		sprintf(command, "/var/www/html/iec104/data_text/%s", fileName);
		fp1 = fopen(command, "r");
		while (fgets(data, sizeof(data), fp1) != 0)
		{
		}
		fclose(fp1);
		lenght = strlen(data);
		data[strlen(data)] = ',';
		printf("data=%s\n", data);
		printf(" data[%d]=%c\n", lenght, data[lenght - 1]);
		k = 0, tvalue = 0;
		for (i = 0, j = 0; data[i] != '\0'; i++, j++)
		{
			temp[j] = data[i];
			// printf("temp[]=%c\n",temp[j]);
			if (temp[j] == ',')
			{
				//printf("temp[]=%c\n",temp[j]);
				temp[j] = '\0';
				// printf("temp[]=%c\n",temp[0]);
				if (tvalue == 0)
				{
					p1 = atoi(temp);
					// printf("p1= %d tvalue =%d \n",p1,tvalue);
				}
				if (tvalue == 1)
				{
					p2 = atoi(temp);
					//printf("p2= %d tvalue =%d \n",p2,tvalue);
					if (p1 == 0 && p2 == 0)
					{
						dvalue = 0;
					}
					else if (p1 == 0 && p2 == 1)
					{
						dvalue = 1;
					}
					else if (p1 == 1 && p2 == 0)
					{
						dvalue = 2;
					}
					else if (p1 == 1 && p2 == 1)
					{
						dvalue = 3;
					}
					tvalue = -1;
					//printf("temp=%s\n",temp);
					if (k < point)
					{
						if (k == 0)
						{
							sprintf(&iec104FileDataBuf[iec104FileDataCtr], "%d", dvalue);
							// sprintf(command, "echo -n \"%d\" > /var/www/html/iec104/data_text/%d.txt", dvalue, objAdd);
							// //printf("command=%s\n",command);
							// system(command);
						}
						else
						{
							sprintf(&iec104FileDataBuf[iec104FileDataCtr], ",%d", dvalue);
							iec104FileDataCtr++;
							// sprintf(command, "echo -n \",%d\" >> /var/www/html/iec104/data_text/%d.txt", dvalue, objAdd);
							// //printf("command=%s\n",command);
							// system(command);
						}
						iec104FileDataCtr++;
						// printf("\n dvalue = %d and iec104FileDataBuf[%d] = %s", dvalue, iec104FileDataCtr, iec104FileDataBuf);
					}
					k++;
				}
				j = -1;
				tvalue++;
			}
		}
		printf("\n final converted value = %s\n", iec104FileDataBuf);
		sprintf(command, "echo -n \"%s\" > /var/www/html/iec104/data_text/%d.txt", iec104FileDataBuf, objAdd);
		system(command);

		// //printf("command=%s\n",command);
		// system(command);
	}
	memset(buf, 0, sizeof(buf));
	memset(command, 0, sizeof(command));
	memset(convdata, 0, sizeof(convdata));
	memset(temp, 0, sizeof(temp));
	memset(data, 0, sizeof(data));
	memset(temp1, 0, sizeof(temp1));
	memset(fileName, 0, sizeof(fileName));
	memset(iec104FileDataBuf, 0, sizeof(iec104FileDataBuf));
	memset(channelName, 0, sizeof(channelName));
}
