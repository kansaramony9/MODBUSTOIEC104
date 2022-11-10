#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
int main(char argc, char *argv[])
{
	FILE *fp;
	FILE *high;
	char command[250] = {0}, temp[50] = {0}, command1[250] = {0}, command2[150];
	int gpio = 0, short_pulse = 0, stat = 0, no = 0, hl = 1, lw = 0;

	fp = popen("cat /home/root/annoc.txt", "r");
	fscanf(fp, "%d", &no);
	pclose(fp);

	sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \'select gpio,status from do_card where do_address=%s\'", argv[1]);
	fp = popen(command, "r");
	fscanf(fp, "%d|%d", &gpio, &stat);
	pclose(fp);
	if (argv[3][0] == '1')
		;
	sprintf(temp, "short_pulse");
	if (argv[3][0] == '2')
		sprintf(temp, "long_pulse");

	sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \'select %s from iecConfig\'", temp);
	fp = popen(command, "r");
	fscanf(fp, "%d", &short_pulse);
	pclose(fp);
	printf("gpio=%d pulse%d\n", gpio, short_pulse);
	short_pulse = short_pulse * 1000;
	sprintf(command, "/sys/class/gpio/gpio%d/value", gpio);
	high = fopen(command, "w");
	if (stat == 1 && argv[2][0] == '1')
	{
		fprintf(high, "%d", hl);
		fseek(high, 0, SEEK_SET);
		usleep(short_pulse);
		fprintf(high, "%d", lw);
		fclose(high);
		// sprintf(command2, "/home/root/do_operate1 %d &", no);
		// system(command2);
		// fclose(high);
	}
	// fclose(high);
	else if (stat == 1 && argv[2][0] == '0')
	{
		fprintf(high, "%d", lw);
		fseek(high, 0, SEEK_SET);
		usleep(short_pulse);
		fprintf(high, "%d", hl);
		// sprintf(command2, "/home/root/do_operate1 %d &", no);
		// system(command2);
		fclose(high);
	}
	else
	{
		printf("do is not enabled\n");
	}
	return (0);
}
