#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
int main()
{
    system("/home/ps110/export.sh &");
    sleep(1);
    return 0;
}
