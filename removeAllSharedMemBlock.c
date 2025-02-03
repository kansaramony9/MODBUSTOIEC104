/**
 * @file removeAllSharedMemBlock.c
 * @author your name (you@domain.com)
 * @brief This program runs 'ipcs -a' over cmd line using 'system()' function and removes all created shared memory.
 * @version 0.1
 * @date 2025-02-03
 *
 * @copyright Copyright (c) 2025
 *
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>

void remove_shared_memory(key_t key)
{
    // Get the shared memory ID using the key
    int shmid = shmget(key, 0, 0); // Only retrieve the ID, no access to data

    if (shmid == -1)
    {
        perror("shmget failed");
        return;
    }

    // Remove the shared memory segment using the ID
    if (shmctl(shmid, IPC_RMID, NULL) == -1)
    {
        perror("shmctl IPC_RMID failed");
    }
    else
    {
        printf("Shared memory segment with key %x removed successfully.\n", key);
    }
}

void list_and_remove_shared_memory()
{
    FILE *fp;
    char buffer[10240];
    key_t key;

    // Run the 'ipcs -m' command to get the list of shared memory segments
    fp = popen("ipcs -m", "r");
    if (fp == NULL)
    {
        perror("popen");
        exit(1);
    }

    // Skip the first three lines of the output (header lines)
    fgets(buffer, sizeof(buffer), fp);
    fgets(buffer, sizeof(buffer), fp);
    fgets(buffer, sizeof(buffer), fp);

    int i = 0;
    // Read each line containing the shared memory IDs
    while (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        printf("\r\n Current shared memory details %d : \r\n%s", i++, buffer);

        // Extract the shared memory segment ID from the line
        if (sscanf(buffer, "%x", &key) == 1)
        {
            // Call the function to remove the shared memory block
            remove_shared_memory(key);
        }
    }

    // Close the file pointer
    fclose(fp);
}

int main()
{
    // List and remove all shared memory segments
    list_and_remove_shared_memory();
    return 0;
}