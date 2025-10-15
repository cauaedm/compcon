#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <math.h>
#include <unistd.h>

typedef long long ll;

int ehPrimo(ll n) {
    int i;
    if (n <= 1) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    for (i = 3; i <= (int)sqrt((double)n); i += 2)
        if (n % i == 0) return 0;
    return 1;
}

ll *buffer;
int buf_size;
int in = 0, out = 0;
int buf_count = 0;

int N, M, C;
int produced = 0;
int total_primos = 0;
int *primos_por_consumer;

sem_t mutex;
sem_t full;
sem_t buffer_empty;

void *producer(void *arg) {
    while (produced < N) {
        sem_wait(&buffer_empty);
        sem_wait(&mutex);
        int to_put = M;
        if (N - produced < to_put) to_put = N - produced;
        for (int i = 0; i < to_put; ++i) {
            ll val = (ll)(produced + 1);
            buffer[in] = val;
            in = (in + 1) % buf_size;
            buf_count++;
            produced++;
        }
        sem_post(&mutex);
        for (int i = 0; i < to_put; ++i) sem_post(&full);
    }
    sem_wait(&buffer_empty);
    sem_wait(&mutex);
    for (int i = 0; i < C; ++i) {
        buffer[in] = -1;
        in = (in + 1) % buf_size;
        buf_count++;
    }
    sem_post(&mutex);
    for (int i = 0; i < C; ++i) sem_post(&full);
    return NULL;
}

void *consumer(void *arg) {
    int id = *((int *)arg);
    free(arg);
    int locais_primos = 0;
    while (1) {
        sem_wait(&full);
        sem_wait(&mutex);
        ll val = buffer[out];
        out = (out + 1) % buf_size;
        buf_count--;
        if (buf_count == 0) sem_post(&buffer_empty);
        sem_post(&mutex);
        if (val == -1) break;
        if (ehPrimo(val)) locais_primos++;
    }
    sem_wait(&mutex);
    primos_por_consumer[id] = locais_primos;
    total_primos += locais_primos;
    sem_post(&mutex);
    return NULL;
}

int main() {
    printf("Entre com N M C (N=num. inteiros, M=tamanho buffer, C=num consumidores):\n");
    if (scanf("%d %d %d", &N, &M, &C) != 3) {
        fprintf(stderr, "Entrada inválida\n");
        return 1;
    }
    if (N <= 0 || M <= 0 || C <= 0) {
        fprintf(stderr, "N, M e C devem ser > 0\n");
        return 1;
    }
    buf_size = M;
    buffer = (ll *)malloc(sizeof(ll) * buf_size);
    primos_por_consumer = (int *)malloc(sizeof(int) * C);
    for (int i = 0; i < C; ++i) primos_por_consumer[i] = 0;
    sem_init(&mutex, 0, 1);
    sem_init(&full, 0, 0);
    sem_init(&buffer_empty, 0, 1);
    pthread_t prod;
    pthread_t *cons = malloc(sizeof(pthread_t) * C);
    pthread_create(&prod, NULL, producer, NULL);
    for (int i = 0; i < C; ++i) {
        int *id = malloc(sizeof(int));
        *id = i;
        pthread_create(&cons[i], NULL, consumer, id);
    }
    pthread_join(prod, NULL);
    for (int i = 0; i < C; ++i) pthread_join(cons[i], NULL);
    int vencedor = 0;
    for (int i = 1; i < C; ++i)
        if (primos_por_consumer[i] > primos_por_consumer[vencedor])
            vencedor = i;
    printf("Total primos encontrados: %d\n", total_primos);
    printf("Consumidor vencedor: id=%d com %d primos\n", vencedor, primos_por_consumer[vencedor]);
    free(buffer);
    free(cons);
    free(primos_por_consumer);
    sem_destroy(&mutex);
    sem_destroy(&full);
    sem_destroy(&buffer_empty);
    return 0;
}
