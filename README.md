# Trabalho de Algoritmos de Ordenação em C

**Autora:** Rafyza Nalu de Fatima Silva · **Turma:** 2026.2 - T02 · **Disciplina:** Algoritmos e Estrutra de Dados I

Repositório: https://github.com/rafyza-nalu/ordenacao-nalu

## Sobre o projeto

Este projeto foi desenvolvido para implementação e análise experimental de seis algoritmos de ordenação em C:
1. Bubble
2. Selection
3. Insertion
4. Merge
5. Quick
6. Heap

Apresentando contagem de comparações e trocas, testes automatizados, cobertura de código (com a ferramenta gcov), análise estática (com a ferramenta cppcheck), profiling (com a ferramenta gprof) e benchmark com análise dos resultados frente à teoria de complexidade.

| Categoria | Algoritmos | Arquivos |
|---|---|---|
| Básicos | Bubble Sort (com parada antecipada), Selection Sort, Insertion Sort | src/basicos/ |
| Avançados | Merge Sort, Quick Sort (pivô do meio), Heap Sort | src/avancados/ |

Todos têm a assinatura `void algoritmoSort(int v[], int n, Metricas *m);`. O critério de contagem de comparações e trocas de cada algoritmo está em [docs/analise.md](docs/analise.md).

## Requisitos

Linux com `gcc`, `make`, `gcov`, `gprof` e `cppcheck`. Em Ubuntu/Debian:

    sudo apt install build-essential cppcheck

Desenvolvido e testado em uma máquina virtual no MacOS (ARM64) com a distribuição Ubuntu 26.04 e com o gcc 15.2.

## Como compilar e executar

    make                      # compila ./sort_main
    ./sort_main 50000         # os 6 algoritmos com n = 50000
    ./sort_main 50000 quick   # só o Quick Sort

A saída é uma tabela com tempo, comparações e trocas de cada algoritmo, sobre o mesmo vetor aleatório (semente fixa 42).

## Testes e ferramentas

| Comando | O que faz | Resultado |
|---|---|---|
| `make test` | Testes automatizados (ordenação, preservação dos elementos e métricas) | 90 casos `PASSOU` |
| `make bench` | Benchmark: grava `docs/resultados.csv` (cerca de 3 minutos) | 81 linhas de dados |
| `make coverage` | Cobertura de linhas com gcov, em `docs/gcov/` | 99,19% nos seis algoritmos |
| `make profile` | Profiling com gprof, em `docs/perfil_bruto.txt` | |
| `make cppcheck` | Análise estática, em `docs/cppcheck_bruto.txt` | |
| `make clean` | Apaga binários e arquivos gerados | |

## Principais resultados

Foram feitas uma média de 5 repetições, com entradas aleatórias, usando n = 50000, compilado com `-O2`:

| Algoritmo | Tempo (ms) |
|---|---|
| Bubble | 3086,431 |
| Selection | 2559,389 |
| Insertion | 552,425 |
| Merge | 3,438 |
| Quick | 2,930 |
| Heap | 3,767 |

- Ao passar de n = 10000 para n = 50000, as comparações dos algoritmos O(n²) foram multiplicadas por 25 e as dos O(n log n) por cerca de 6, como era esperado na teoria.
- O Quick Sort com pivô do meio, foi o mais rápido nos três tipos de entrada. A entrada já ordenada foi a melhor para ele, com n = 50000 levou 0,413 ms contra 2,930 ms da entrada aleatória. Com o primeiro ou o último elemento como pivô, esse mesmo caso seria O(n²).
- O Insertion Sort com entrada já ordenada possui n − 1 comparações e nenhuma movimentação (O(n)): com n = 50000 levou 0,072 ms contra 552,425 ms com entrada aleatória. Isso mostra que o pior caso e o melhor caso do mesmo algoritmo diferem em ordens de grandeza.
- Com entrada n = 500000 em entrada aleatória, o Quick Sort levou 34,220 ms, o Merge Sort 41,378 ms e o Heap Sort 46,735 ms. Apesar de serem todos O(n log n), o Quick faz mais comparações que o Merge.
- Algo a se observar: contagem de comparações confirmou a teoria com precisão (razão 25,0 nos algoritmos O(n²) e cerca de 6 nos O(n log n) ao mudar as entradas de n = 10000 para 50000), o Bubble Sort em entrada aleatória teve razão de tempo 47,3 em vez de 25. A explicação provável é a previsão de desvios e o cache, porém é uma hipótese que não foi testada.

## Documentação

- [Análise experimental](docs/analise.md)
- [Cobertura de código](docs/cobertura.md)
- [Profiling](docs/perfil.md)
- [Análise estática (cppcheck)](docs/cppcheck.md)
- [Uso de IA](docs/uso-ia.md)
- Dados brutos: [resultados.csv](docs/resultados.csv), [saída do gprof](docs/perfil_bruto.txt), [saída do cppcheck](docs/cppcheck_bruto.txt) e [relatórios do gcov](docs/gcov/)

## Estrutura do repositório

    README.md
    Makefile
    src/
        basicos/        bubble.c, selection.c, insertion.c
        avancados/      merge.c, quick.c, heap.c
        metricas.h      struct Metricas
        algoritmos.h    protótipos das seis funções
        main.c          ./sort_main <n> [algoritmo]
        bench.c         gera o CSV do benchmark
    tests/
        test_basic.c    testes automatizados
    docs/               relatórios, CSV e saídas das ferramentas

## Vídeo

[PREENCHER: link do vídeo no YouTube, depois de gravar]

## Warnings

Nenhum: o código compila sem warnings com `-Wall -Wextra -std=c11`.
EOF
