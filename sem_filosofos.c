#include <pthread.h>
#include <stdio.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5  // Numero de filosofos

sem_t tenedor[N];

void *filosofo(void *num) {
    int i = *(int *)num;
    int izquierdo = i; // tenedor izquierdo
    int derecho = (i+1)%N; // tenedor derecho

    while(1) {
        printf("Filosofo[%d] piensa...\n", i+1);
        sleep(1);

        printf("Filosofo[%d] hambriento...\n", i+1);
        sem_wait(&tenedor[izquierdo]);
        sem_wait(&tenedor[derecho]);

        printf("Filosofo[%d] usa cubiertos (%d, %d)\n", i+1, izquierdo+1, derecho+1);
        sleep(2);

        printf("Filosofo[%d] regresa los cubiertos (%d, %d)\n", i+1, izquierdo+1, derecho+1);
        sem_post(&tenedor[izquierdo]);
        sem_post(&tenedor[derecho]);

        sleep(1);
    }
}

int main() {
    pthread_t hilos[N];
    int indices[N];

    for(int i=0; i<N; i++) sem_init(&tenedor[i], 0, 1);

    for(int i=0; i<N; i++) {
        indices[i] = i;
        pthread_create(&hilos[i], NULL, filosofo, &indices[i]);
    }

    for(int i=0; i<N; i++) pthread_join(hilos[i], NULL);

    for(int i=0; i<N; i++) sem_destroy(&tenedor[i]);
    return 0;
}
