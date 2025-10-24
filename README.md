# Threading Exercises

This repository contains five C programs demonstrating various threading concepts using POSIX threads (pthreads).

## Compilation

All programs can be compiled using the following command:

```
gcc -pthread -o prog file.c
```

Replace `file.c` with the specific exercise file (e.g., `ex1.c`).

## Running the Programs

After compilation, run the executable:

```
./prog
```

## Exercises

### Exercise 1: Basic Threads (ex1.c)

**Description:** Creates two threads that each print their thread ID and a message five times with a small sleep. The main thread waits for both threads to finish using `pthread_join` and then prints "Threads finished".

**Key Concepts:** Thread creation, thread IDs, joining threads.

### Exercise 2: Race Condition and Mutex Protection (ex2.c)

**Description:** Implements a shared counter that two threads increment 1,000,000 times each. The counter is protected using a `pthread_mutex_t` to ensure the final value is deterministic (2,000,000).

**Key Concepts:** Race conditions, mutex locks for synchronization.

**Note:** Without mutex protection, the final counter value would be unpredictable due to concurrent access.

### Exercise 3: Semaphore as a Concurrency Limiter (ex3.c)

**Description:** Creates 5 worker threads. A semaphore initialized to 2 limits the number of threads that can enter the "critical section" simultaneously. Each thread enters, prints messages, sleeps, and exits.

**Key Concepts:** Semaphores for limiting concurrency.

### Exercise 4: Dining Philosophers (ex4.c)

**Description:** Simulates the dining philosophers problem with 5 philosophers. Each philosopher thinks, picks up forks (left then right to avoid deadlock), eats, and releases forks in an infinite loop.

**Key Concepts:** Deadlock avoidance, resource allocation.

**Solution Explanation:** Philosophers pick up the left fork first, then the right, ensuring no circular wait. This prevents deadlock. An alternative solution could use a "waiter" semaphore allowing at most N-1 philosophers to try picking forks.

### Exercise 5: Producer–Consumer (Bounded Buffer) (ex5.c)

**Description:** Implements a bounded circular buffer for strings with 2 producers and 2 consumers. Producers push items into the buffer, consumers pop and print them. Synchronization uses a mutex and two semaphores to block producers when full and consumers when empty.

**Key Concepts:** Producer-consumer problem, bounded buffers, semaphores for signaling.

## Requirements

- POSIX threads library (pthreads)
- GCC compiler with threading support
- Unix-like environment (Linux/macOS) for compilation and execution

These exercises demonstrate fundamental concurrency concepts and synchronization primitives in multithreaded programming.
