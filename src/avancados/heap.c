#include "../algoritmos.h"

static void desce(int v[], int n, int i, Metricas *m) {
    while (2 * i + 1 < n) {
        int filho = 2 * i + 1;
        if (filho + 1 < n) {
            m->comparacoes++;
            if (v[filho + 1] > v[filho])
                filho++;
        }
        m->comparacoes++;
        if (v[i] >= v[filho])
            break;
        int aux = v[i];
        v[i] = v[filho];
        v[filho] = aux;
        m->trocas++;
        i = filho;
    }
}

void heapSort(int v[], int n, Metricas *m) {
    for (int i = n / 2 - 1; i >= 0; i--)
        desce(v, n, i, m);
    for (int fim = n - 1; fim > 0; fim--) {
        int aux = v[0];
        v[0] = v[fim];
        v[fim] = aux;
        m->trocas++;
        desce(v, fim, 0, m);
    }
}
