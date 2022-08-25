#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
int main()
{
    system("/home/root/export.sh &");
    sleep(1);
    return 0;
}
