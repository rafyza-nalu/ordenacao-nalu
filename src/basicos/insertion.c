#include "../algoritmos.h"

void insertionSort(int v[], int n, Metricas *m) {
    for (int i = 1; i < n; i++) {
        int chave = v[i];  // Elemento a ser inserido
        int j = i - 1;

        // Desloca elementos maiores que 'chave' para a direita
        while (j >= 0) {
            m->comparacoes++;
            if (v[j] <= chave)
                break;
            v[j + 1] = v[j];  // Deslocamento
            m->trocas++;
            j--;
        }

        // Insere 'chave' na posição correta
        v[j + 1] = chave;
    }
}
