# Análise experimental

## Critério de contagem

- Comparação: cada avaliação de `v[j] > v[j + 1]`, ou seja, só comparações entre valores do vetor. O `j < n - 1 - i` dos laços não conta.
- Troca (Bubble Sort): cada troca de dois elementos vizinhos conta como 1.
- O Bubble Sort medido é a versão com parada antecipada.

## Observações preliminares (Bubble Sort)

- n = 5000, entrada aleatória: 12.489.874 comparações e 6.317.276 trocas.
- As comparações ficaram abaixo de n(n-1)/2 = 12.497.500 porque a parada antecipada encerrou o algoritmo antes da última passada.

(Os critérios de Selection, Insertion, Merge, Quick e Heap, a tabela-resumo e a comparação com a teoria entram nas etapas seguintes.)

## Critério de contagem (Selection e Insertion)

- Selection Sort: comparação = cada `v[j] < v[menor]`; troca = cada troca de dois elementos, feita só quando `menor != i`.
- Insertion Sort: comparação = cada comparação entre a chave e um elemento do vetor; a coluna "trocas" conta movimentações, isto é, cada deslocamento `v[j + 1] = v[j]` vale 1. A cópia final da chave não é contada.

## Observações preliminares (n = 5000, entrada aleatória)

| Algoritmo | Comparações | Trocas / movimentações |
|---|---|---|
| bubble | 12489874 | 6317276 |
| selection | 12497500 | 4989 |
| insertion | 6322269 | 6317276 |

- Selection: comparações iguais a n(n-1)/2 e no máximo n-1 trocas.
- As trocas do Bubble e as movimentações do Insertion coincidem, porque ambas igualam o número de inversões do vetor.
- O Selection ficou mais lento que o Bubble (26,6 ms contra 20,1 ms) apesar de fazer muito menos trocas. Hipótese a investigar no benchmark: o padrão dos desvios (`if`) e o custo por comparação.
