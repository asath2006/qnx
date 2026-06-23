#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>

int main()
{
    key_t key;
    int shmid;
    char *shared_memory;
    key = ftok("shmfile", 65);
    shmid = shmget(key, 1024, 0666 | IPC_CREAT);


    if (shmid < 0)
    {
        printf("Shared memory creation failed\n");
        exit(1);
    }
    shared_memory = (char*) shmat(shmid, NULL, 0);


    if (shared_memory == (char*)-1)
    {
        printf("Attachment failed\n");
        exit(1);
    }

    strcpy(shared_memory, "Hello Shared Memory");
    printf("Data stored in shared memory: %s\n", shared_memory);
    shmdt(shared_memory);


    return 0;
}
