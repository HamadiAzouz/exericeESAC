#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define N 5

pthread_mutex_t forks[N];

void *philosopher(void *arg) {
    int id = (int)(long)arg;

    for (;;) {
        // Think
        printf("Philosopher %d is thinking\n", id);
        sleep(1);

        // Pick up forks (left then right to avoid deadlock)
        int left = id;
        int right = (id + 1) % N;
        pthread_mutex_lock(&forks[left]);
        printf("Philosopher %d picked up left fork %d\n", id, left);
        pthread_mutex_lock(&forks[right]);
        printf("Philosopher %d picked up right fork %d\n", id, right);

        // Eat
        printf("Philosopher %d is eating\n", id);
        sleep(1);

        // Release forks
        pthread_mutex_unlock(&forks[right]);
        printf("Philosopher %d put down right fork %d\n", id, right);
        pthread_mutex_unlock(&forks[left]);
        printf("Philosopher %d put down left fork %d\n", id, left);
    }
    return NULL;
}

int main(void) {
    pthread_t th[N];
    // Initialize mutexes
    for (int i = 0; i < N; i++) {
        if (pthread_mutex_init(&forks[i], NULL) != 0) {
            perror("Failed to initialize mutex");
            exit(1);
        }
    }
    // Create and join philosopher threads
    for (int i = 0; i < N; i++) {
        if (pthread_create(&th[i], NULL, philosopher, (void*)(long)i) != 0) {
            perror("Failed to create thread");
            exit(1);
        }
    }
    for (int i = 0; i < N; i++) {
        pthread_join(th[i], NULL);
    }
    // Destroy mutexes
    for (int i = 0; i < N; i++) {
        pthread_mutex_destroy(&forks[i]);
    }
    return 0;
}