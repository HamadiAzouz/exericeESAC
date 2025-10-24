#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NITER 1000000
long counter = 0;
pthread_mutex_t mtx;

void *inc(void *arg) {
    for (int i = 0; i < NITER; i++) {
        pthread_mutex_lock(&mtx);
        counter++;
        pthread_mutex_unlock(&mtx);
    }
    return NULL;
}

int main(void) {
    pthread_t t1, t2;
    // Initialize mutex
    if (pthread_mutex_init(&mtx, NULL) != 0) {
        perror("Failed to initialize mutex");
        exit(1);
    }
    // Create threads
    if (pthread_create(&t1, NULL, inc, NULL) != 0) {
        perror("Failed to create thread 1");
        exit(1);
    }
    if (pthread_create(&t2, NULL, inc, NULL) != 0) {
        perror("Failed to create thread 2");
        exit(1);
    }
    // Join threads
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    // Print counter value
    printf("Counter value: %ld\n", counter);
    // Destroy mutex
    pthread_mutex_destroy(&mtx);
    return 0;
}