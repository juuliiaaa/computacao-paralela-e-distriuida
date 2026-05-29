#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

int dado     = 0;
int nleitores = 0;

sem_t mutex;
sem_t acesso;
sem_t fila;

void log_estado(const char *quem, const char *acao) {
    printf("[%-12s] %-35s | dado = %d | leitores ativos = %d\n",
           quem, acao, dado, nleitores);
}

void *leitor(void *arg) {
    int id = *((int *)arg);
    char nome[16];
    snprintf(nome, sizeof(nome), "Leitor %d", id);

    sem_wait(&fila);
    sem_wait(&mutex);
        nleitores++;
        if (nleitores == 1)
            sem_wait(&acesso);
    sem_post(&mutex);
    sem_post(&fila);

    log_estado(nome, "lendo dado...");
    sleep(1);
    log_estado(nome, "leitura concluída");

    sem_wait(&mutex);
        nleitores--;
        if (nleitores == 0)
            sem_post(&acesso);
    sem_post(&mutex);

    free(arg);
    return NULL;
}

void *escritor(void *arg) {
    int id = *((int *)arg);
    char nome[16];
    snprintf(nome, sizeof(nome), "Escritor %d", id);

    sem_wait(&fila);
    sem_wait(&acesso);
    sem_post(&fila);

    dado++;
    log_estado(nome, "escrevendo dado...");
    sleep(2);
    log_estado(nome, "escrita concluída");

    sem_post(&acesso);

    free(arg);
    return NULL;
}

int main(void) {
    const int NUM_LEITORES   = 5;
    const int NUM_ESCRITORES = 2;

    pthread_t thr_leitores[NUM_LEITORES];
    pthread_t thr_escritores[NUM_ESCRITORES];

    sem_init(&mutex,  0, 1);
    sem_init(&acesso, 0, 1);
    sem_init(&fila,   0, 1);

    printf("Problema dos Leitores e Escritores\n");
    printf("Solução C: Ordem de Chegada\n\n");

    for (int i = 0; i < NUM_ESCRITORES; i++) {
        int *id = malloc(sizeof(int));
        *id = i + 1;
        pthread_create(&thr_escritores[i], NULL, escritor, id);
        usleep(100000);
    }

    for (int i = 0; i < NUM_LEITORES; i++) {
        int *id = malloc(sizeof(int));
        *id = i + 1;
        pthread_create(&thr_leitores[i], NULL, leitor, id);
        usleep(200000);
    }

    for (int i = 0; i < NUM_ESCRITORES; i++)
        pthread_join(thr_escritores[i], NULL);
    for (int i = 0; i < NUM_LEITORES; i++)
        pthread_join(thr_leitores[i], NULL);

    sem_destroy(&mutex);
    sem_destroy(&acesso);
    sem_destroy(&fila);

    printf("\nExecução encerrada | valor final do dado = %d\n", dado);
    return 0;
}