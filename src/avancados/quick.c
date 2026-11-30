#include "../algoritmos.h"

void quickSort(int v[], int n, Metricas *m) {
    if (n <= 1)
        return;
    /* pivô: elemento do meio, para não degenerar em O(n²) com entrada ordenada ou invertida */
    int pivo = v[n / 2];
    int i = 0, j = n - 1;
    while (i <= j) {
        m->comparacoes++;
        while (v[i] < pivo) {
            i++;
            m->comparacoes++;
        }
        m->comparacoes++;
        while (v[j] > pivo) {
            j--;
            m->comparacoes++;
        }
        if (i <= j) {
            if (i < j) {
                int aux = v[i];
                v[i] = v[j];
                v[j] = aux;
                m->trocas++;
            }
            i++;
            j--;
        }
    }
    if (j > 0)
        quickSort(v, j + 1, m);
    if (i < n)
        quickSort(v + i, n - i, m);
}
