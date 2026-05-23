#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5

sem_t forks[N];

void* philosopher(void* num)
{
    int id = *(int*)num;

    printf("Philosopher %d is thinking\n", id);

    // Pick left fork
    sem_wait(&forks[id]);
    printf("Philosopher %d picked up left fork\n", id);

    // Pick right fork
    sem_wait(&forks[(id + 1) % N]);
    printf("Philosopher %d picked up right fork\n", id);

    // Eating
    printf("Philosopher %d is eating\n", id);
    sleep(2);

    // Put down right fork
    sem_post(&forks[(id + 1) % N]);

    // Put down left fork
    sem_post(&forks[id]);

    printf("Philosopher %d finished eating\n", id);

    return NULL;
}

int main()
{
    pthread_t ph[N];
    int id[N];

    int i;

    // Initialize semaphores
    for(i = 0; i < N; i++)
    {
        sem_init(&forks[i], 0, 1);
    }

    // Create philosopher threads
    for(i = 0; i < N; i++)
    {
        id[i] = i;
        pthread_create(&ph[i], NULL, philosopher, &id[i]);
    }

    // Join threads
    for(i = 0; i < N; i++)
    {
        pthread_join(ph[i], NULL);
    }

    // Destroy semaphores
    for(i = 0; i < N; i++)
    {
        sem_destroy(&forks[i]);
    }

    return 0;
}