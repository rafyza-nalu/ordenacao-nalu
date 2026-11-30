# Análise estática (cppcheck)

## Como foi executada

`make cppcheck` roda `cppcheck --enable=warning,style,performance,portability --std=c11 --inline-suppr --suppress=missingIncludeSystem src tests` e grava a saída de erro em `docs/cppcheck_bruto.txt`. Versão usada: cppcheck 2.19.0 (Ubuntu). Foram verificados 9 arquivos: os seis algoritmos, `main.c`, `bench.c` e `test_basic.c`.

## Resultado

O arquivo `docs/cppcheck_bruto.txt` tem 0 bytes: o cppcheck não apontou nada, de nenhuma severidade.

| O que foi apontado | O que foi corrigido | O que foi mantido (e por quê) |
|---|---|---|
| Nada | Nada | Nada |

## Observações

- Não há apontamentos de severidade `error`, como o enunciado exige.
- O código já compilava sem warnings com `-Wall -Wextra`.
- Todo `malloc` é verificado e todo bloco alocado é liberado com `free`.
- O cppcheck analisa o código sem executá-lo e não prova que o programa está correto; para isso existem os testes, que conferem a ordenação, a preservação dos elementos e as métricas.
