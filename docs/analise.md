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

## Critério de contagem (Merge Sort)

- Comparação: cada `aux[j] < aux[i]`, feita só enquanto os dois lados da intercalação ainda têm elementos. Quando um lado acaba, o resto do outro é copiado sem comparar.
- Movimentação: cada escrita em `v[k]` durante a intercalação. A cópia inicial para `aux` não é contada.
- Para `{5,1,4,2,8}`: 8 comparações e 12 movimentações. Para `{1,2,3,4,5}`: 7 comparações e 12 movimentações.

## Teste de dobrar n (Bubble Sort, entrada aleatória)

| n | Comparações | Razão | Trocas | Razão | Tempo (ms) | Razão |
|---|---|---|---|---|---|---|
| 2000 | 1991979 | | 998299 | | 3.039 | |
| 4000 | 7990619 | 4,01 | 4058648 | 4,07 | 12.187 | 4,01 |
| 8000 | 31995405 | 4,00 | 16108990 | 3,97 | 41.638 | 3,42 |

- As razões das comparações ficaram em 4,01 e 4,00: dobrar n quadruplica o trabalho, o que confirma o crescimento quadrático (O(n²)) previsto para o Bubble Sort.
- A razão do tempo de 4000 para 8000 (3,42) ficou abaixo de 4. É uma única medição e tem ruído; o benchmark da Etapa 6 usa a média de 5 repetições.
- As comparações ficaram um pouco abaixo de n(n-1)/2 porque a parada antecipada encerra o algoritmo antes da última passada.
