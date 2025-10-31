#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_PHIL 5

sem_t chopstick[NUM_PHIL];

void *philosopher(void *num) {
    int id = *(int *)num;

    printf("Philosopher %d is thinking...\n", id);
    sleep(1);

    sem_wait(&chopstick[id]);
    sem_wait(&chopstick[(id + 1) % NUM_PHIL]);

    printf("Philosopher %d is eating...\n", id);
    sleep(2);

    sem_post(&chopstick[id]);
    sem_post(&chopstick[(id + 1) % NUM_PHIL]);

    printf("Philosopher %d finished eating and is thinking again.\n", id);
    return NULL;
}

int main() {
    pthread_t phil[NUM_PHIL];
    int ids[NUM_PHIL];

    for (int i = 0; i < NUM_PHIL; i++)
        sem_init(&chopstick[i], 0, 1);

    for (int i = 0; i < NUM_PHIL; i++) {
        ids[i] = i;
        pthread_create(&phil[i], NULL, philosopher, &ids[i]);
    }

    for (int i = 0; i < NUM_PHIL; i++)
        pthread_join(phil[i], NULL);

    for (int i = 0; i < NUM_PHIL; i++)
        sem_destroy(&chopstick[i]);

    return 0;
}
