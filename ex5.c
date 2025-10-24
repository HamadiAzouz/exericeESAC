#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFSIZE 5
#define NPROD 2
#define NCONS 2
#define NITEMS 10

char *buffer[BUFSIZE];
int in = 0, out = 0;

pthread_mutex_t buf_mtx;
sem_t empty_slots, filled_slots;

void *producer(void *arg) {
    for (int i = 0; i < NITEMS; i++) {
        char *item = malloc(20);
        sprintf(item, "item %d", i);
        sem_wait(&empty_slots);
        pthread_mutex_lock(&buf_mtx);
        buffer[in] = item;
        in = (in + 1) % BUFSIZE;
        pthread_mutex_unlock(&buf_mtx);
        sem_post(&filled_slots);
    }
    return NULL;
}

void *consumer(void *arg) {
    for (int i = 0; i < NITEMS; i++) {
        sem_wait(&filled_slots);
        pthread_mutex_lock(&buf_mtx);
        char *item = buffer[out];
        out = (out + 1) % BUFSIZE;
        pthread_mutex_unlock(&buf_mtx);
        sem_post(&empty_slots);
        printf("Consumed: %s\n", item);
        free(item);
    }
    return NULL;
}

int main(void) {
    pthread_t p[NPROD], c[NCONS];
    // Initialize mutex and semaphores
    if (pthread_mutex_init(&buf_mtx, NULL) != 0) {
        perror("Failed to initialize mutex");
        exit(1);
    }
    if (sem_init(&empty_slots, 0, BUFSIZE) != 0) {
        perror("Failed to initialize empty_slots semaphore");
        exit(1);
    }
    if (sem_init(&filled_slots, 0, 0) != 0) {
        perror("Failed to initialize filled_slots semaphore");
        exit(1);
    }
    // Create producer and consumer threads
    for (int i = 0; i < NPROD; i++) {
        if (pthread_create(&p[i], NULL, producer, NULL) != 0) {
            perror("Failed to create producer thread");
            exit(1);
        }
    }
    for (int i = 0; i < NCONS; i++) {
        if (pthread_create(&c[i], NULL, consumer, NULL) != 0) {
            perror("Failed to create consumer thread");
            exit(1);
        }
    }
    // Join all threads
    for (int i = 0; i < NPROD; i++) {
        pthread_join(p[i], NULL);
    }
    for (int i = 0; i < NCONS; i++) {
        pthread_join(c[i], NULL);
    }
    // Destroy synchronization objects
    pthread_mutex_destroy(&buf_mtx);
    sem_destroy(&empty_slots);
    sem_destroy(&filled_slots);
    return 0;
}