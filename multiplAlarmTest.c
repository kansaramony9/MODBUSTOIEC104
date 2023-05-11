
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> //Header file for sleep(). man 3 sleep for details.
#include <pthread.h>
pthread_t tid = -1, pid = -1;
// A normal C function that is executed as a thread
// when its name is specified in pthread_create()
void *myThreadFun(void *vargp)
{
    tid = pthread_self();
    sleep(20);
    printf("Printing GeeksQuiz from Thread \n");
    return NULL;
}

int main()
{
    pthread_t thread_id;
    printf("Before Thread\n");
    pid = getpid();
    char command[300] = {0};
    pthread_create(&thread_id, NULL, myThreadFun, NULL);
    system("date");
    sleep(3);

    printf("\n Process id : %ld , thread id : %ld \n", pid, tid);
    sprintf(command, "cat /proc/%ld/task/%ld/status", pid, tid);
    system(command);
    sleep(10);
    printf("\n======================");

    system("date");
    printf("\n%s:\n", command);
    printf("\n======================");
    // pthread_join(thread_id, NULL);
    printf("After Thread\n");
    exit(0);
}