#include "../algoritmos.h"
#include <stdlib.h>

static void intercala(int v[], int aux[], int esq, int meio, int dir, Metricas *m) {
    for (int k = esq; k <= dir; k++)
        aux[k] = v[k];

    int i = esq;
    int j = meio + 1;
    for (int k = esq; k <= dir; k++) {
        if (i > meio) {
            v[k] = aux[j++];
        } else if (j > dir) {
            v[k] = aux[i++];
        } else {
            m->comparacoes++;
            if (aux[j] < aux[i])
                v[k] = aux[j++];
            else
                v[k] = aux[i++];
        }
        m->trocas++;
    }
}

static void ordena(int v[], int aux[], int esq, int dir, Metricas *m) {
    if (esq >= dir)
        return;
    int meio = esq + (dir - esq) / 2;
    ordena(v, aux, esq, meio, m);
    ordena(v, aux, meio + 1, dir, m);
    intercala(v, aux, esq, meio, dir, m);
}

void mergeSort(int v[], int n, Metricas *m) {
    if (n < 2)
        return;
    int *aux = malloc((size_t)n * sizeof(int));
    if (aux == NULL)
        return;
    ordena(v, aux, 0, n - 1, m);
    free(aux);
}
