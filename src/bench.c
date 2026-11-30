/* src/bench.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "algoritmos.h"

typedef void (*SortFn)(int[], int, Metricas *);

typedef struct {
    const char *nome;
    SortFn fn;
    int avancado;            /* 1 se também roda com n = 500000 */
} Algoritmo;

static void geraEntrada(int v[], int n, const char *tipo) {
    if (strcmp(tipo, "aleatorio") == 0) {
        srand(42);
        for (int i = 0; i < n; i++)
            v[i] = rand() % 1000000;
    } else if (strcmp(tipo, "crescente") == 0) {
        for (int i = 0; i < n; i++)
            v[i] = i;
    } else {
        for (int i = 0; i < n; i++)
            v[i] = n - i;
    }
}

int main(void) {
    const Algoritmo algs[] = {
        {"bubble",    bubbleSort,    0},
        {"selection", selectionSort, 0},
        {"insertion", insertionSort, 0},
        {"merge",     mergeSort,     1},
        {"quick",     quickSort,     1},
        {"heap",      heapSort,      1},
    };
    const size_t NUM_ALGS = sizeof algs / sizeof algs[0];
    const char *tipos[] = {"aleatorio", "crescente", "decrescente"};
    const int tamanhos[] = {1000, 5000, 10000, 50000, 500000};
    const int REPS = 5;

    printf("algoritmo,tipo,n,tempo_ms,comparacoes,trocas\n");

    for (size_t a = 0; a < NUM_ALGS; a++) {
        for (int t = 0; t < 3; t++) {
            for (int k = 0; k < 5; k++) {
                int n = tamanhos[k];
                if (n == 500000 && !algs[a].avancado)
                    continue;

                int *orig = malloc((size_t)n * sizeof(int));
                int *v    = malloc((size_t)n * sizeof(int));
                if (orig == NULL || v == NULL) {
                    fprintf(stderr, "falta de memória\n");
                    free(orig);
                    free(v);
                    return 1;
                }
                geraEntrada(orig, n, tipos[t]);

                double total = 0.0;
                Metricas m = {0, 0};
                for (int r = 0; r < REPS; r++) {
                    memcpy(v, orig, (size_t)n * sizeof(int));
                    m.comparacoes = 0;
                    m.trocas = 0;

                    clock_t ini = clock();
                    algs[a].fn(v, n, &m);
                    clock_t fim = clock();

                    total += 1000.0 * (double)(fim - ini) / CLOCKS_PER_SEC;
                }

                printf("%s,%s,%d,%.3f,%lu,%lu\n",
                       algs[a].nome, tipos[t], n, total / REPS, m.comparacoes, m.trocas);
                fflush(stdout);

                free(orig);
                free(v);
            }
        }
    }
    return 0;
}
