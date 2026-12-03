# Uso de Ferramentas de IA no Projeto

## Ferramentas Utilizadas
- [ ] ChatGPT
- [ ] GitHub Copilot
- [x] Claude
- [ ] Gemini
- [ ] Outra: _______________

## Origem de cada parte do código

| Arquivo | Origem |
|---|---|
| `src/main.c`, `src/basicos/bubble.c`, `tests/test_basic.c` | Código fornecido pela apostila (Etapas 1 e 2). Alterei a saída do `main` e dos testes para o formato de tabela e acrescentei a validação do nome do algoritmo no `main` |
| `docs/*.md` | Estrutura criada com a IA a partir dos números do meu terminal |
| Roteiro do vídeo e registro de progresso (materiais de apoio, fora do repositório) | Feitos com a IA a partir do histórico do trabalho |

## Como Usei (exemplos reais)

| Prompt / Solicitação | O que a IA gerou | O que adaptei/validei |
|---|---|---|
| Tabela no terminal para as saídas do `main` e dos testes | Mudança na formatação das saídas para uma visualização melhor dos dados | Apliquei no `main.c` e no `test_basic.c` e conferi a saída no terminal |
| Estrutura do documento de análise dos resultados | Estrutura de organização do `docs/analise.md` | Conferi os números contra o terminal e o `resultados.csv` e revisei o texto |
| Organização do tempo da gravação do vídeo | Sugestão das melhores etapas para gravar, com o tempo de cada uma | Adaptei o roteiro com as minhas palavras |
| Casos que não bateram com o esperado pela teoria | Explicação do porquê dos resultados diferentes | Conferi com os dados do benchmark; as explicações de desempenho (cache, previsão de desvios) são hipóteses |
| "Meu sistema é macOS, como faço o gprof e o gcov?" | Comparação das opções e recomendação de uma VM Ubuntu ARM64 no UTM | Instalei a VM e conferi que `gprof` e `gcov` respondem |


## Validação & Domínio
- [x] Compilei e rodei todo código gerado ou sugerido
- [x] Consigo explicar o funcionamento de cada algoritmo em 2 minutos
- [x] Não submeti blocos inteiros sem revisão linha a linha

## Reflexão Final (3-5 linhas)
A IA me ajudou bastante a entender os resultados dos algoritmos que não bateram com esperado e eu não sabia como explicar, então ela deu um norte explicando várias situações e possíveis hipóteses.
