# Profiling (gprof)

## Como foi medido

`make profile` compila com `-pg -g -O0` (sem otimização, para o compilador não embutir funções), roda `./sort_profile 50000` com os seis algoritmos e gera `docs/perfil_bruto.txt`. Os tempos absolutos são maiores que os do benchmark (`-O2`): o Bubble levou 6.018 ms aqui contra cerca de 3.100 ms com `-O2`. Por isso o perfil serve para ver as proporções, não para comparar com o CSV.

## Flat profile (resumo)

| Função | % do tempo | Segundos | Chamadas |
|---|---|---|---|
| bubbleSort | 56,54 | 6,02 | 1 |
| selectionSort | 28,04 | 2,98 | 1 |
| insertionSort | 15,33 | 1,63 | 1 |
| desce (heap) | 0,09 | 0,01 | 74999 |
| quickSort | 0,09 | 0,01 | 1 |
| intercala (merge) | 0,00 | 0,00 | 49999 |
| heapSort, mergeSort, ordena | 0,00 | 0,00 | 1 |

## Quais funções dominam o tempo?

Os três algoritmos O(n²) somam 99,91% do tempo: Bubble, Selection e Insertion. Os três O(n log n) ficam abaixo de 0,1%.

## Isso bate com a teoria?

Sim. Com n = 50000, os algoritmos quadráticos fazem de 0,6 a 1,25 bilhão de comparações, contra 0,7 a 1,4 milhão dos O(n log n), e o tempo acompanha essa diferença. As contagens de chamadas também batem: `desce` foi chamada 74999 vezes (n/2 = 25000 na construção do heap mais n−1 = 49999 nas extrações) e `intercala` 49999 vezes (n−1 intercalações do Merge Sort).

## Por que o gprof não enxerga bem o Quick Sort com n = 50000?

O gprof amostra a cada 0,01 s (10 ms). Nesta execução o Quick Sort levou cerca de 6 ms, menos que um intervalo de amostragem, então aparece com 0,01 s ou nenhum tempo, e os valores de Merge, Heap e Quick não são confiáveis. Além disso, a coluna `calls` mostra apenas as chamadas vindas de fora da recursão (por isso `quickSort` e `ordena` aparecem com 1); as chamadas recursivas aparecem só no call graph. Para analisar os algoritmos rápidos seria preciso aumentar o n (por exemplo, `make profile N=2000000 ALG=quick`).
