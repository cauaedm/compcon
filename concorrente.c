/* Programa concorrente para cálculo do produto interno de dois vetores */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "timer.h"

// vetores globais
float *a, *b;

// struct para passar argumentos para as threads
typedef struct {
    long int n;
    short int nthreads;
    short int id;
} t_args;

void *ProdutoInterno(void *arg) {
    t_args *args = (t_args*) arg;
    long int n = args->n;
    int nthreads = args->nthreads;
    int id = args->id;

    long int ini, fim, bloco;
    bloco = n / nthreads;
    ini = id * bloco;
    fim = (id == nthreads-1) ? n : ini + bloco;

    double *soma_local = (double*) malloc(sizeof(double));
    if(soma_local == NULL) {
        fprintf(stderr, "Erro malloc thread\n");
        pthread_exit(NULL);
    }

    *soma_local = 0;
    for(long int i=ini; i<fim; i++) {
        *soma_local += (double)a[i] * (double)b[i];
    }

    pthread_exit((void*) soma_local);
}

int main(int argc, char *argv[]) {
    long int N;
    short int nthreads;
    FILE *arq;
    size_t ret;
    double produto_seq, produto_conc = 0;
    pthread_t *tid;
    double inicio, fim;

    if(argc < 3) {
        printf("Use: %s <arquivo de entrada> <número de threads>\n", argv[0]);
        exit(1);
    }

    // abre arquivo
    arq = fopen(argv[1], "rb");
    if(arq == NULL) {
        printf("Erro ao abrir arquivo.\n");
        exit(2);
    }

    // lê tamanho
    ret = fread(&N, sizeof(long int), 1, arq);
    if(ret < 1) {
        fprintf(stderr, "Erro leitura tamanho.\n");
        exit(3);
    }

    // aloca vetores
    a = (float*) malloc(sizeof(float) * N);
    b = (float*) malloc(sizeof(float) * N);
    if(a == NULL || b == NULL) {
        printf("Erro malloc.\n");
        exit(4);
    }

    // lê vetores
    fread(a, sizeof(float), N, arq);
    fread(b, sizeof(float), N, arq);

    // lê produto interno sequencial
    fread(&produto_seq, sizeof(double), 1, arq);

    fclose(arq);

    nthreads = atoi(argv[2]);
    if(nthreads > N) nthreads = N;

    tid = (pthread_t*) malloc(sizeof(pthread_t) * nthreads);
    if(tid == NULL) {
        printf("Erro malloc threads.\n");
        exit(5);
    }

    // cria threads
    GET_TIME(inicio);
    for(int i=0; i<nthreads; i++) {
        t_args *args = (t_args*) malloc(sizeof(t_args));
        args->n = N;
        args->nthreads = nthreads;
        args->id = i;
        if(pthread_create(&tid[i], NULL, ProdutoInterno, (void*) args)) {
            printf("Erro pthread_create.\n");
            exit(6);
        }
    }

    // junta threads
    for(int i=0; i<nthreads; i++) {
        double *retorno;
        if(pthread_join(tid[i], (void**) &retorno)) {
            printf("Erro pthread_join.\n");
            exit(7);
        }
        produto_conc += *retorno;
        free(retorno);
    }
    GET_TIME(fim);

    // imprime resultados
    printf("Produto interno concorrente: %.6lf\n", produto_conc);
    printf("Produto interno sequencial : %.6lf\n", produto_seq);

    double erro_relativo = (produto_seq - produto_conc) / produto_seq;
    if(erro_relativo < 0) erro_relativo *= -1;
    printf("Erro relativo: %.10lf\n", erro_relativo);

    printf("Tempo concorrente: %lf segundos\n", fim - inicio);

    free(a);
    free(b);
    free(tid);

    return 0;
}
