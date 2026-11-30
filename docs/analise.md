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

## Critério de contagem (Quick Sort)

- Pivô: elemento do meio (`v[n / 2]`), para não degenerar em O(n²) com entrada ordenada ou invertida.
- Comparação: cada avaliação de `v[i] < pivo` e de `v[j] > pivo`, inclusive a avaliação que interrompe o laço.
- Troca: cada troca de dois elementos distintos (`i < j`); quando `i == j` não há troca e nada é contado.
- Para `{5,1,4,2,8}`: 11 comparações e 2 trocas. Para `{1,2,3,4,5}`: 12 comparações e 0 trocas.

## Comparação dos algoritmos (n = 50000, entrada aleatória, semente 42)

| Algoritmo | Tempo (ms) | Comparações | Trocas / movimentações |
|---|---|---|---|
| bubble | 3123.827 | 1249971919 | 623377530 |
| selection | 2550.653 | 1249975000 | 49990 |
| insertion | 310.523 | 623427521 | 623377530 |
| merge | 3.370 | 718360 | 784464 |
| quick | 2.882 | 1037294 | 181607 |

(O Heap Sort entra depois de implementado.)

- Selection: 1249975000 é exatamente 50000 · 49999 / 2, e só 49990 trocas (o máximo seria 49999).
- Bubble e Insertion têm o mesmo número de trocas/movimentações (623377530): ambos igualam o número de inversões do vetor, perto de n(n-1)/4. O Insertion faz cerca de metade das comparações do Bubble.
- Merge e Quick são de cerca de 750 a 1080 vezes mais rápidos que Bubble e Selection: milissegundos contra segundos. Em comparações, 1,25 bilhão contra 0,7 a 1 milhão.
- Merge: 718360 comparações, perto de n log2 n (cerca de 780000).
- Quick: 1037294 comparações, cerca de 1,33 n log2 n (a teoria dá cerca de 1,39 no caso médio) e 1,44 vezes as do Merge. Mesmo assim foi um pouco mais rápido que o Merge (2,88 contra 3,37 ms). Hipótese: faz muito menos escritas (181607 trocas contra 784464 movimentações) e não usa vetor auxiliar. É uma medição única; o benchmark confirma.
- Resultado que mudou com o tamanho: com n = 5000 o Selection foi mais lento que o Bubble (26,6 contra 20,1 ms); com n = 50000 foi mais rápido (2550 contra 3124 ms). De n = 5000 para 50000 (10 vezes), o esperado em O(n²) é cerca de 100 vezes mais tempo: o Selection ficou em 95,7, o Insertion em 101,2 e o Bubble em 155,2, bem acima. Hipótese a investigar: previsão de desvios do `if` do Bubble e cache. A hipótese anterior (Selection mais lento por causa dos desvios) não se sustentou com n maior.

## Critério de contagem (Heap Sort)

- Comparação: cada `v[filho + 1] > v[filho]` (escolha do maior filho, quando o segundo filho existe) e cada `v[i] >= v[filho]` (decisão de descer).
- Troca: cada troca de dois elementos, tanto na descida (sift-down) quanto na extração da raiz.
- Para `{5,1,4,2,8}` e para `{1,2,3,4,5}`: 12 comparações e 10 trocas.

## Heap Sort (n = 50000, entrada aleatória, semente 42)

| Algoritmo | Tempo (ms) | Comparações | Trocas / movimentações |
|---|---|---|---|
| heap | 3.798 | 1409505 | 737386 |

- O Heap faz cerca de 1,8 n log2 n comparações: perto de 2 vezes as do Merge (718360) e 1,36 vez as do Quick (1037294).
- Faz 737386 trocas: cerca de 4 vezes as do Quick (181607) e um pouco menos que as movimentações do Merge (784464).
- O tempo do Heap (3,798 ms) foi medido em outra execução que o do Merge (3,370 ms) e o do Quick (2,882 ms); a ordem Quick, Merge, Heap é só indicativa e será confirmada pela média de 5 repetições do benchmark.
- O Heap Sort não aproveita entrada já ordenada: para `{1,2,3,4,5}` faz as mesmas 12 comparações e 10 trocas que para `{5,1,4,2,8}`. A comparação por tipo de entrada (aleatória, crescente, decrescente) vem do benchmark.
