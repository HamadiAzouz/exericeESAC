#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NTHREADS 5
sem_t sem;

void *worker(void *arg) {
    int id = (int)(long)arg;
    // Wait on semaphore
    sem_wait(&sem);
    // Print entry message, sleep, print exit message
    printf("Thread %d entering critical section\n", id);
    sleep(1); // Sleep for 1 second
    printf("Thread %d leaving critical section\n", id);
    // Post to semaphore
    sem_post(&sem);
    return NULL;
}

int main(void) {
    pthread_t th[NTHREADS];
    // Initialize semaphore to allow 2 concurrent threads
    if (sem_init(&sem, 0, 2) != 0) {
        perror("Failed to initialize semaphore");
        exit(1);
    }
    // Create and join threads
    for (int i = 0; i < NTHREADS; i++) {
        if (pthread_create(&th[i], NULL, worker, (void*)(long)i) != 0) {
            perror("Failed to create thread");
            exit(1);
        }
    }
    for (int i = 0; i < NTHREADS; i++) {
        pthread_join(th[i], NULL);
    }
    // Destroy semaphore
    sem_destroy(&sem);
    return 0;
}