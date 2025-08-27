/* Programa gerador dos vetores de entrada e do resultado esperado (sequencial) */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    long int N;
    float *a, *b;
    double produto_interno = 0.0;
    FILE *arq;

    if(argc < 3) {
        printf("Use: %s <tamanho do vetor N> <arquivo de saída>\n", argv[0]);
        exit(1);
    }

    N = atol(argv[1]); // tamanho do vetor
    arq = fopen(argv[2], "wb");
    if(arq == NULL) {
        printf("Erro ao abrir arquivo.\n");
        exit(2);
    }

    // aloca vetores
    a = (float*) malloc(sizeof(float) * N);
    b = (float*) malloc(sizeof(float) * N);
    if(a == NULL || b == NULL) {
        printf("Erro de malloc.\n");
        exit(3);
    }

    srand(time(NULL));
    for(long int i=0; i<N; i++) {
        a[i] = (float)(rand() % 100) / 10.0; // valores aleatórios 0.0 - 10.0
        b[i] = (float)(rand() % 100) / 10.0;
        produto_interno += (double)a[i] * (double)b[i];
    }

    // escreve no arquivo: N, vetor a, vetor b e produto interno esperado
    fwrite(&N, sizeof(long int), 1, arq);
    fwrite(a, sizeof(float), N, arq);
    fwrite(b, sizeof(float), N, arq);
    fwrite(&produto_interno, sizeof(double), 1, arq);

    printf("Arquivo %s gerado com N=%ld, produto interno=%.6lf\n", argv[2], N, produto_interno);

    fclose(arq);
    free(a);
    free(b);

    return 0;
}
