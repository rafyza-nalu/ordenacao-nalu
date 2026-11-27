#include "../algoritmos.h"

void selectionSort(int v[], int n, Metricas *m) {
    for (int i = 0; i < n - 1; i++) {
        // Encontra o índice do menor elemento na parte não ordenada
        int menor = i;

        for (int j = i + 1; j < n; j++) {
            m->comparacoes++;
            if (v[j] < v[menor]) {
                menor = j;
            }
        }

        // Troca apenas se necessário (evita troca consigo mesmo)
        if (menor != i) {
            int aux = v[i];
            v[i] = v[menor];
            v[menor] = aux;
            m->trocas++;
        }
    }
}
