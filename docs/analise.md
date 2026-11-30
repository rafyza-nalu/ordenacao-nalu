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

## Resultados do benchmark

Média de 5 repetições por combinação, compilado com -O2, semente 42, tempo medido só na ordenação. Os dados brutos estão em resultados.csv.

| algoritmo | tipo | n | tempo (ms) | comparações | trocas |
|---|---|---|---|---|---|
| bubble | aleatorio | 1000 | 0.580 | 498720 | 249061 |
| bubble | aleatorio | 5000 | 13.941 | 12489874 | 6317276 |
| bubble | aleatorio | 10000 | 65.283 | 49987374 | 24973654 |
| bubble | aleatorio | 50000 | 3086.431 | 1249971919 | 623377530 |
| bubble | crescente | 1000 | 0.001 | 999 | 0 |
| bubble | crescente | 5000 | 0.003 | 4999 | 0 |
| bubble | crescente | 10000 | 0.007 | 9999 | 0 |
| bubble | crescente | 50000 | 0.036 | 49999 | 0 |
| bubble | decrescente | 1000 | 0.766 | 499500 | 499500 |
| bubble | decrescente | 5000 | 19.275 | 12497500 | 12497500 |
| bubble | decrescente | 10000 | 77.074 | 49995000 | 49995000 |
| bubble | decrescente | 50000 | 2108.862 | 1249975000 | 1249975000 |
| selection | aleatorio | 1000 | 0.990 | 499500 | 991 |
| selection | aleatorio | 5000 | 25.451 | 12497500 | 4989 |
| selection | aleatorio | 10000 | 102.279 | 49995000 | 9992 |
| selection | aleatorio | 50000 | 2559.389 | 1249975000 | 49990 |
| selection | crescente | 1000 | 0.906 | 499500 | 0 |
| selection | crescente | 5000 | 23.749 | 12497500 | 0 |
| selection | crescente | 10000 | 102.097 | 49995000 | 0 |
| selection | crescente | 50000 | 2537.468 | 1249975000 | 0 |
| selection | decrescente | 1000 | 0.990 | 499500 | 500 |
| selection | decrescente | 5000 | 25.411 | 12497500 | 2500 |
| selection | decrescente | 10000 | 102.615 | 49995000 | 5000 |
| selection | decrescente | 50000 | 2531.558 | 1249975000 | 25000 |
| insertion | aleatorio | 1000 | 0.134 | 250055 | 249061 |
| insertion | aleatorio | 5000 | 3.220 | 6322269 | 6317276 |
| insertion | aleatorio | 10000 | 13.160 | 24983647 | 24973654 |
| insertion | aleatorio | 50000 | 552.425 | 623427521 | 623377530 |
| insertion | crescente | 1000 | 0.001 | 999 | 0 |
| insertion | crescente | 5000 | 0.005 | 4999 | 0 |
| insertion | crescente | 10000 | 0.010 | 9999 | 0 |
| insertion | crescente | 50000 | 0.072 | 49999 | 0 |
| insertion | decrescente | 1000 | 0.241 | 499500 | 499500 |
| insertion | decrescente | 5000 | 6.019 | 12497500 | 12497500 |
| insertion | decrescente | 10000 | 23.834 | 49995000 | 49995000 |
| insertion | decrescente | 50000 | 893.517 | 1249975000 | 1249975000 |
| merge | aleatorio | 1000 | 0.038 | 8710 | 9976 |
| merge | aleatorio | 5000 | 0.272 | 55251 | 61808 |
| merge | aleatorio | 10000 | 0.576 | 120520 | 133616 |
| merge | aleatorio | 50000 | 3.438 | 718360 | 784464 |
| merge | aleatorio | 500000 | 41.378 | 8837304 | 9475712 |
| merge | crescente | 1000 | 0.016 | 5044 | 9976 |
| merge | crescente | 5000 | 0.089 | 32004 | 61808 |
| merge | crescente | 10000 | 0.192 | 69008 | 133616 |
| merge | crescente | 50000 | 1.197 | 401952 | 784464 |
| merge | crescente | 500000 | 20.253 | 4783216 | 9475712 |
| merge | decrescente | 1000 | 0.017 | 4932 | 9976 |
| merge | decrescente | 5000 | 0.101 | 29804 | 61808 |
| merge | decrescente | 10000 | 0.207 | 64608 | 133616 |
| merge | decrescente | 50000 | 1.277 | 382512 | 784464 |
| merge | decrescente | 500000 | 20.502 | 4692496 | 9475712 |
| quick | aleatorio | 1000 | 0.028 | 12722 | 2293 |
| quick | aleatorio | 5000 | 0.238 | 82187 | 14430 |
| quick | aleatorio | 10000 | 0.507 | 184428 | 30720 |
| quick | aleatorio | 50000 | 2.930 | 1037294 | 181607 |
| quick | aleatorio | 500000 | 34.220 | 13681818 | 2201552 |
| quick | crescente | 1000 | 0.006 | 9009 | 0 |
| quick | crescente | 5000 | 0.037 | 57726 | 0 |
| quick | crescente | 10000 | 0.071 | 125439 | 0 |
| quick | crescente | 50000 | 0.413 | 750015 | 0 |
| quick | crescente | 500000 | 4.256 | 9000018 | 0 |
| quick | decrescente | 1000 | 0.006 | 9016 | 500 |
| quick | decrescente | 5000 | 0.036 | 57738 | 2500 |
| quick | decrescente | 10000 | 0.073 | 125452 | 5000 |
| quick | decrescente | 50000 | 0.452 | 750028 | 25000 |
| quick | decrescente | 500000 | 4.886 | 9000034 | 250000 |
| heap | aleatorio | 1000 | 0.038 | 16856 | 9069 |
| heap | aleatorio | 5000 | 0.285 | 107607 | 57016 |
| heap | aleatorio | 10000 | 0.634 | 235203 | 124088 |
| heap | aleatorio | 50000 | 3.767 | 1409505 | 737386 |
| heap | aleatorio | 500000 | 46.735 | 17398324 | 9024420 |
| heap | crescente | 1000 | 0.038 | 17583 | 9708 |
| heap | crescente | 5000 | 0.231 | 112126 | 60932 |
| heap | crescente | 10000 | 0.474 | 244460 | 131956 |
| heap | crescente | 50000 | 2.320 | 1455438 | 773304 |
| heap | crescente | 500000 | 32.547 | 17837785 | 9355700 |
| heap | decrescente | 1000 | 0.032 | 15965 | 8316 |
| heap | decrescente | 5000 | 0.234 | 103227 | 53436 |
| heap | decrescente | 10000 | 0.484 | 226682 | 116696 |
| heap | decrescente | 50000 | 2.424 | 1366047 | 698892 |
| heap | decrescente | 500000 | 30.009 | 16977997 | 8668450 |

## Crescimento de n = 10000 para n = 50000

Para O(n²) a razão esperada é 25; para O(n log n), cerca de 5,9 (5 vezes n multiplicado por 1,18 do logaritmo). Razões de tempo abaixo de 0,1 ms são pouco confiáveis, pela resolução do `clock()`.

| algoritmo | tipo | tempo n=10000 (ms) | tempo n=50000 (ms) | razão do tempo | razão das comparações |
|---|---|---|---|---|---|
| bubble | aleatorio | 65.283 | 3086.431 | 47,3 | 25,0 |
| bubble | crescente | 0.007 | 0.036 | 5,1 | 5,0 |
| bubble | decrescente | 77.074 | 2108.862 | 27,4 | 25,0 |
| selection | aleatorio | 102.279 | 2559.389 | 25,0 | 25,0 |
| selection | crescente | 102.097 | 2537.468 | 24,9 | 25,0 |
| selection | decrescente | 102.615 | 2531.558 | 24,7 | 25,0 |
| insertion | aleatorio | 13.160 | 552.425 | 42,0 | 25,0 |
| insertion | crescente | 0.010 | 0.072 | 7,2 | 5,0 |
| insertion | decrescente | 23.834 | 893.517 | 37,5 | 25,0 |
| merge | aleatorio | 0.576 | 3.438 | 6,0 | 6,0 |
| merge | crescente | 0.192 | 1.197 | 6,2 | 5,8 |
| merge | decrescente | 0.207 | 1.277 | 6,2 | 5,9 |
| quick | aleatorio | 0.507 | 2.930 | 5,8 | 5,6 |
| quick | crescente | 0.071 | 0.413 | 5,8 | 6,0 |
| quick | decrescente | 0.073 | 0.452 | 6,2 | 6,0 |
| heap | aleatorio | 0.634 | 3.767 | 5,9 | 6,0 |
| heap | crescente | 0.474 | 2.320 | 4,9 | 6,0 |
| heap | decrescente | 0.484 | 2.424 | 5,0 | 6,0 |

De n = 50000 para n = 500000 (só os avançados), o esperado é cerca de 12,1 vezes mais tempo. Razão do tempo observada em entrada aleatória: Merge 12,0, Quick 11,7 e Heap 12,4.

## Comparação com a teoria

**Por que Bubble, Selection e Insertion crescem como O(n²) e Merge, Quick e Heap como O(n log n)?** As comparações mostram isso sem ruído: nos três básicos elas são multiplicadas por exatamente 25,0 quando n passa de 10000 para 50000 (nos casos em que não param antes), e nos três avançados por 5,6 a 6,0. O tempo do Selection acompanha: 25,0, 24,9 e 24,7. Entre 50000 e 500000, as comparações dos avançados foram multiplicadas por cerca de 12, como previsto para n log n.

**O que acontece com o Insertion Sort em entrada já ordenada?** Faz n − 1 comparações e nenhuma movimentação: 49999 comparações com n = 50000, contra 623.427.521 em entrada aleatória. O tempo foi de 0,072 ms contra 552,425 ms, ou seja, é O(n) no melhor caso. O Bubble com parada antecipada também faz n − 1 comparações (49999) e 0 trocas, com 0,036 ms.

**O que muda no Bubble Sort e no Quick Sort entre os três tipos de entrada?**

- Bubble: em entrada crescente faz n − 1 comparações e 0 trocas (parada antecipada). Nas outras faz n(n−1)/2 comparações; as trocas são cerca de n²/4 em entrada aleatória (623.377.530) e n(n−1)/2 em decrescente (1.249.975.000). Mesmo assim, o Bubble ficou mais rápido em decrescente (2108,862 ms) que em aleatório (3086,431 ms), com o dobro das trocas.
- Quick: com o pivô do meio, a entrada ordenada não é o pior caso, e sim a melhor. Em n = 50000, levou 2,930 ms em aleatório, 0,413 ms em crescente e 0,452 ms em decrescente, de 6,5 a 7,1 vezes mais rápido. Em crescente faz 0 trocas e 750.015 comparações (contra 1.037.294 em aleatório); em decrescente, 25.000 trocas (n/2).
- O Heap também melhora em entrada ordenada (3,767 ms para 2,320 e 2,424 ms, cerca de 1,6 vez), e o Merge fica 2,9 vezes mais rápido (3,438 ms para 1,197 ms): faz menos comparações (401.952 contra 718.360), mas as mesmas 784.464 movimentações nos três tipos de entrada.

**O Selection Sort faz quantas trocas, comparado ao Bubble? E o tempo?** No máximo n − 1: 49990 em aleatório, 0 em crescente e 25000 em decrescente (n/2), contra 623 milhões a 1,25 bilhão do Bubble. O tempo do Selection não depende da entrada (2531 a 2559 ms com n = 50000), porque as comparações são sempre n(n−1)/2. Apesar de fazer muito menos trocas, só foi mais rápido que o Bubble em entrada aleatória a partir de n = 50000 (2559 ms contra 3086 ms); com n ≤ 10000 foi mais lento (por exemplo, 102,279 ms contra 65,283 ms em n = 10000).

## Resultados que não bateram com a teoria (hipóteses)

1. **Bubble em entrada aleatória: razão do tempo 47,3 em vez de 25**, enquanto as comparações cresceram exatamente 25,0. O custo por comparação subiu de 1,31 ns (n = 10000) para 2,47 ns (n = 50000). Em entrada decrescente, com vetores do mesmo tamanho, a razão foi 27,4 (de 1,54 para 1,69 ns por comparação), e no Selection ficou constante em 2,05 ns. Hipótese: previsão de desvios do `if (v[j] > v[j + 1])`; em entrada aleatória o resultado do teste é imprevisível, e em decrescente a troca acontece sempre. O efeito do cache (vetor de 40 KB contra 200 KB) também pode contribuir. Não foi testado; um teste possível é rodar o Bubble com n = 20000, 30000 e 40000 e ver onde o custo por comparação sobe.
2. **Insertion em entrada aleatória (42,0) e decrescente (37,5)** também ficaram acima de 25, com o custo por movimentação subindo de 0,53 para 0,89 ns em aleatório. Mesma hipótese do item 1.
3. **Selection mais lento que o Bubble até n = 10000 e mais rápido em n = 50000**, apesar de fazer muito menos trocas. Isso é consequência do item 1: o custo por comparação do Selection é constante, e o do Bubble em entrada aleatória piora com n.
4. **Merge, Quick e Heap, todos O(n log n), com tempos diferentes.** O Quick faz mais comparações que o Merge (1.037.294 contra 718.360 em n = 50000), mas foi mais rápido (2,930 ms contra 3,438 ms; em n = 500000, 34,220 ms contra 41,378 ms). Hipóteses: faz bem menos escritas (181.607 trocas contra 784.464 movimentações), não usa vetor auxiliar e percorre o vetor de forma sequencial. O Heap foi o mais lento (46,735 ms em n = 500000) e faz cerca de 1,8 n log₂ n comparações: hipótese de pior localidade de memória, já que acessa posições distantes (pai e filhos em 2i + 1 e 2i + 2). Em entrada crescente, o Heap faz até mais comparações (1.455.438 contra 1.409.505) e mesmo assim é mais rápido, o que sugere que o custo por operação também varia.
5. **Merge em entrada ordenada com n = 500000: razão do tempo 16,9 em vez de 12,** hipótese: o vetor de dados e o auxiliar (2 MB cada) deixam de caber nos caches. Não investigado.
6. **Insertion já perde para o Merge com n = 1000** em entrada aleatória (0,134 ms contra 0,038 ms). Mesmo assim, um algoritmo O(n²) como o Insertion continua sendo usado em ordenações reais: tem constante pequena, é estável, ordena no próprio vetor e é O(n) em vetores quase ordenados, por isso serve para os trechos pequenos de ordenações híbridas.

## Conclusões

- **Quick Sort:** o mais rápido em todos os tipos de entrada com n = 500000 (34,220 ms em aleatório e 4,256 ms em crescente), com o pivô do meio. Pior caso O(n²) raro com esse pivô.
- **Merge Sort:** tempo previsível e estável, ao custo de O(n) de memória extra.
- **Heap Sort:** o mais lento dos avançados, mas com O(n log n) garantido e sem memória extra.
- **Entre os básicos:** o Insertion foi o melhor, e é o único que combina bom desempenho em entrada quase ordenada e estabilidade. O Selection só compensa quando trocar é caro. O Bubble serve para ensino.
- A contagem de comparações e trocas reproduziu a teoria com precisão; o tempo mostrou efeitos de hardware (desvios e cache) que a contagem de operações não captura.
