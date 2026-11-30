# Cobertura de código (gcov)

## Como foi medida

`make coverage` recompila tudo com `--coverage -g -O0`, roda `make test` e executa o `gcov` sobre `src/basicos/*.c` e `src/avancados/*.c`. Os relatórios `.gcov` e o `resumo.txt` ficam em `docs/gcov/`. Só entram na conta os seis arquivos de algoritmos.

## Resultado por arquivo

| Arquivo | Linhas executadas |
|---|---|
| src/basicos/bubble.c | 100,00% de 14 |
| src/basicos/insertion.c | 100,00% de 13 |
| src/basicos/selection.c | 100,00% de 13 |
| src/avancados/heap.c | 100,00% de 26 |
| src/avancados/merge.c | 96,77% de 31 |
| src/avancados/quick.c | 100,00% de 26 |
| **Total** | **99,19% (122 de 123 linhas)** |

A meta do trabalho é no mínimo 70% de linhas no conjunto dos seis arquivos, então foi atingida.

## Linha não coberta

No `merge.c`, a única linha marcada com `#####` é o `return` do caminho em que o `malloc` do vetor auxiliar falha. Os testes não simulam falta de memória, então esse trecho nunca executa. Foi mantido sem cobertura porque o código defensivo é necessário (todo `malloc` deve ser verificado) e simular a falha exigiria alterar o código ou o ambiente de teste.

## Observação

Cobertura mede o que rodou, não se o resultado está certo. Por isso os testes conferem se o vetor ficou ordenado, se nenhum elemento foi perdido e, para vetores conhecidos, quantas comparações e trocas foram contadas. Os casos incluem `n = 0`, `n = 1`, `n = 2`, duplicatas, números negativos, todos iguais e vetores de 10.000 elementos aleatórios, ordenados e invertidos.
