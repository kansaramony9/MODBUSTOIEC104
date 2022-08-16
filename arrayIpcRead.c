#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>

int main(int argc, char const *argv[])
{
    // int key = ftok(".", 34);
    int key = ftok("m_2", 34);
    int *arr;

    int shmid = shmget(key, sizeof(signed short int) * 5, 0666 | IPC_EXCL);

    printf("SHMID : %d\n", shmid);
    arr = shmat(shmid, NULL, 0);

    int i;
    for (i = 0; i < 5; i++)
        printf("%d\n", arr[i]);

    // printf("\n%d", arr[i]);
    shmdt((void *)arr);
    // shmctl(shmid, IPC_RMID, NULL);
    return 0;
}