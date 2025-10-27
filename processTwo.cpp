// Zachary Schupbach
// 10/26/25
// This code is a producer consumer using shared memory, this is producers

#include <iostream>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include "processMemory.hpp"

int main() {
    int shmFile = shm_open(SHM_NAME, O_RDWR, 0666);
    if (shmFile == -1) {
        perror("shm_open");
        return 1;
    }

    void* memPtr = mmap(0, sizeof(SharedBuffer), PROT_READ | PROT_WRITE, MAP_SHARED, shmFile, 0);
    SharedBuffer* sharedBuffer = static_cast<SharedBuffer*>(memPtr);

    sem_t* semFull = sem_open(SEM_FULL, 0);
    sem_t* semEmpty = sem_open(SEM_EMPTY, 0);
    sem_t* semMutex = sem_open(SEM_MUTEX, 0);


    std::cout << "Consumer started...\n";
    for (int i = 0; i < 10; ++i) {
        sem_wait(semFull);
        sem_wait(semMutex);

        int item = sharedBuffer->data[sharedBuffer->outIndex];
        std::cout << "Consumed: " << item << "\n";
        sharedBuffer->outIndex = (sharedBuffer->outIndex + 1) % BUFFER_SIZE;

        sem_post(semMutex);
        sem_post(semEmpty);

        sleep(2);
    }

    std::cout << "Consumer done.\n";
    munmap(memPtr, sizeof(SharedBuffer));
    close(shmFile);
    return 0;
}
