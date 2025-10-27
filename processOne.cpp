// Zachary Schupbach
// 10/26/25
// This code is a producer consumer using shared memory, this is producer




#include <iostream>
#include <fcntl.h>   
#include <sys/mman.h>
#include <unistd.h>   
#include <sys/stat.h> 
#include "processMemory.hpp"

int main() {
    int shmFile = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (shmFile == -1) {
        perror("shm_open");
        return 1;
    }
    ftruncate(shmFile, sizeof(SharedBuffer));


    void* memPtr = mmap(0, sizeof(SharedBuffer), PROT_READ | PROT_WRITE, MAP_SHARED, shmFile, 0);
    SharedBuffer* sharedBuffer = static_cast<SharedBuffer*>(memPtr);

    sharedBuffer->inIndex = 0;
    sharedBuffer->outIndex = 0;

    sem_t* semFull = sem_open(SEM_FULL, O_CREAT, 0666, 0);
    sem_t* semEmpty = sem_open(SEM_EMPTY, O_CREAT, 0666, BUFFER_SIZE);
    sem_t* semMutex = sem_open(SEM_MUTEX, O_CREAT, 0666, 1);

    std::cout << "Producer started...\n";
    for (int i = 0; i < 10; ++i) {
        sem_wait(semEmpty);
        sem_wait(semMutex); 

        if(i == 1)
            sharedBuffer->data[sharedBuffer->inIndex] = 'b';
        else
            sharedBuffer->data[sharedBuffer->inIndex] = i;
        std::cout << "Produced: " << i << "\n";
        sharedBuffer->inIndex = (sharedBuffer->inIndex + 1) % BUFFER_SIZE;

        sem_post(semMutex); 
        sem_post(semFull); 

        sleep(1);
    }

    std::cout << "Producer done.\n";
    munmap(memPtr, sizeof(SharedBuffer));
    close(shmFile);
    return 0;
}








