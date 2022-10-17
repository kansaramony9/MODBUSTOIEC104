#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

int main(int argc, char const *argv[])
{
    printf("\narg : %s\n", argv[1]);
    int len = 1;
    int key = 0;
    sscanf(argv[1], "%d", &key);
    int shmid = shmget(key, 1 * len, 0666 | IPC_CREAT);
    printf("\n Hello World! key : %d, shmid : %d\n", key, shmid);

    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}