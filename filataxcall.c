#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/ioctl.h>
FILE *fp;
char buf[100];
void main()
{
    char ip[] = {"curl -m 10 http://139.162.57.9/RTU/solarreplay.php?did=3"};
    int i = 0, j = 0, k = 0;
    float num[5];
    char send[200];
    fp = popen(ip, "r");
    fscanf(fp, "%f|%f|%f|%f", &num[0], &num[1], &num[2], &num[3]);
    pclose(fp);
    num[0] = num[0] / 1000;
    num[1] = num[1] / 1000;

    num[0] = ((num[0] * 4.28625) - 51.435);
    num[1] = ((num[1] * 4.28625) - 51.435);

    printf("num[0]MW=%f num[1]MVAR=%f\n", num[0], num[1]);
    sprintf(send, "echo -n \"%f,%f\" > /www/pages/iec104/data_text/id6.txt", num[0], num[1]);
    system(send);
}
