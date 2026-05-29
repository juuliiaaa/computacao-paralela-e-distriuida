#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define N       5
#define ROUNDS  3

typedef enum { PENSANDO, COM_FOME, COMENDO } Estado;

const char *estado_str[] = { "PENSANDO ", "COM_FOME ", "COMENDO  " };

Estado estado[N];

sem_t mutex;
sem_t filosofo[N];

void imprime_estado(int quem, const char *acao) {
    printf("F%d %-18s | ", quem, acao);
    for (int i = 0; i < N; i++)
        printf("F%d:%-9s ", i, estado_str[estado[i]]);
    printf("\n");
}

void testa(int i) {
    if (estado[i]               == COM_FOME &&
        estado[(i - 1 + N) % N] != COMENDO  &&
        estado[(i + 1)     % N] != COMENDO)
    {
        estado[i] = COMENDO;
        imprime_estado(i, "começou a comer");
        sem_post(&filosofo[i]);
    }
}

void pega_garfo(int i) {
    sem_wait(&mutex);
        estado[i] = COM_FOME;
        imprime_estado(i, "ficou com fome");
        testa(i);
    sem_post(&mutex);

    sem_wait(&filosofo[i]);
}

void devolve_garfo(int i) {
    sem_wait(&mutex);
        estado[i] = PENSANDO;
        imprime_estado(i, "parou de comer");
        testa((i - 1 + N) % N);
        testa((i + 1)     % N);
    sem_post(&mutex);
}

void *filosofo_thread(void *arg) {
    int i = *((int *)arg);

    for (int r = 0; r < ROUNDS; r++) {
        sem_wait(&mutex);
            imprime_estado(i, "pensando");
        sem_post(&mutex);
        sleep(1 + rand() % 2);

        pega_garfo(i);

        sleep(2);

        devolve_garfo(i);
    }

    free(arg);
    return NULL;
}

int main(void) {
    pthread_t threads[N];
    srand(time(NULL));

    sem_init(&mutex, 0, 1);
    for (int i = 0; i < N; i++) {
        sem_init(&filosofo[i], 0, 0);
        estado[i] = PENSANDO;
    }

    printf("Jantar dos Filósofos (%d filósofos, %d rodadas)\n", N, ROUNDS);

    for (int i = 0; i < N; i++) {
        int *id = malloc(sizeof(int));
        *id = i;
        pthread_create(&threads[i], NULL, filosofo_thread, id);
        usleep(50000);
    }

    for (int i = 0; i < N; i++)
        pthread_join(threads[i], NULL);

    /* Destrói semáforos */
    sem_destroy(&mutex);
    for (int i = 0; i < N; i++)
        sem_destroy(&filosofo[i]);

    printf("\nJantar encerrado!\n");
    return 0;
}