
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h> //Header file for sleep(). man 3 sleep for details.
#include <pthread.h>

// Define the function to be called when ctrl-c (SIGINT) is sent to process
void ctrl_c_callback_handler(int signum)
{

    printf("Caught Ctrl + C signal.\n");
    // Terminate program
    exit(signum);
}

void seg_fault_callback_handler(int signum)
{

    printf("Segmentation fault Caught signal\n");

    // Terminate program
    exit(signum);
}

void kill_callback_handler(int signum)
{

    printf("Kill signal detected.\n");
    // Terminate program
    exit(signum);
}

void multiple_signals_callback_handler(int signum)
{

    printf("Caught Ctrl+C / Segmentation fault / Kill signal detected.\n");
    // Terminate program
    exit(signum);
}
void *myThreadFun(void *vargp)
{
    int a[2] = {0};
    sleep(20);

    printf("Printing GeeksQuiz from Thread \n");
    char *str;

    /* Stored in read only part of data segment */
    str = "GfG";

    /* Problem:  trying to modify read only memory */
    *(str + 1) = 'n';
    return NULL;
}

int main()
{
    /* 100 MB */
    // long int len = 12500000 * sizeof(int);
    // // long int len = 12500000 * sizeof(int);
    // // long int len = 25000000 * sizeof(int);

    // int *p = (int *)calloc(12500000, sizeof(int));

    // while (1)
    // {

    //     for (long int i = 0; i < 20; i++)
    //     {
    //         p[i] = i;
    //         printf("\n i : %d", p[i]);
    //     }
    //     sleep(2);
    // }
    // return 0;
    pthread_t thread_id;
    printf("Before Thread\n");
    // Register signal and signal handler
    // signal(SIGINT, ctrl_c_callback_handler);
    // signal(SIGSEGV, seg_fault_callback_handler);
    // signal(SIGTERM | SIGUSR1, kill_callback_handler);

       pthread_create(&thread_id, NULL, myThreadFun, NULL);

    while (1)
    {
        printf("\nProgram processing...");
        sleep(1);
    }
    return 1;
}