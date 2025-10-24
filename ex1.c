#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

void *worker(void *arg) {
    pthread_t tid = pthread_self();
    for (int i = 0; i < 5; i++) {
        printf("Thread %lu: iteration %d\n", (unsigned long)tid, i + 1);
        usleep(100000); // 0.1 second sleep
    }
    return NULL;
}

int main(void) {
    pthread_t t1, t2;
    // Create threads
    if (pthread_create(&t1, NULL, worker, NULL) != 0) {
        perror("Failed to create thread 1");
        exit(1);
    }
    if (pthread_create(&t2, NULL, worker, NULL) != 0) {
        perror("Failed to create thread 2");
        exit(1);
    }
    // Join threads
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    // Print "threads finished"
    printf("Threads finished\n");
    return 0;
}