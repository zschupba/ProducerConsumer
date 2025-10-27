// Zachary Schupbach
// 10/26/25
// This is the header file to store data
#ifndef PROCESSMEMORY_H
#define PROCESSMEMORY_H


#include <semaphore.h>

#define SHM_NAME "/my_shared_mem"
#define SEM_FULL "/sem_full"
#define SEM_EMPTY "/sem_empty"
#define SEM_MUTEX "/sem_mutex"

#define BUFFER_SIZE 5

struct SharedBuffer {
    int data[BUFFER_SIZE];
    int inIndex;
    int outIndex;
};



#endif
