# Atividade 03

Esta pasta contém uma biblioteca em C para consultar municípios brasileiros usando a API do IBGE.

## Conteúdo

- `include/`: cabeçalho público da biblioteca (`ibge_api.h`);
- `lib/`: biblioteca compilada (`libibge.so`);
- `sample/`: exemplo de programa que utiliza a biblioteca;
- `main.c`: **todos os algoritmos** (Haversine, leitura do cache, grafo, BFS, Dijkstra, caixeiro viajante) e uma função por questão;
- `src/`: versão anterior em módulos (`geo`, `cache`, `grafo`, `q1.c` … `q8.c`) e o gerador de cache (`gerar_cache.c`);
- `tests/`: teste do Haversine com o exemplo do enunciado;
- `data/`: cache de coordenadas (`municipios.csv`) gerado com a biblioteca;
- `saida/`: pontos da rota da questão 8 (`q8_rota.csv`, para o Google My Maps);
- `docs/`: instruções de uso, fluxogramas, descrição da atividade e resultados;
- `Makefile`: comandos para compilar e executar.

## Como executar

Todas as questões estão em um único programa, o `main.c`. Ele é compilado para `build/main` e recebe **o número da questão** como argumento. Sem argumento, roda todas em sequência.

Os comandos abaixo devem ser executados **na raiz do projeto**, pois o programa abre `data/municipios.csv` e grava em `saida/` usando caminhos relativos.

### 1. Compilar

```bash
make            # gera build/main (e as ferramentas auxiliares)
```

Ou, sem o `make`, direto com o `gcc`:

```bash
mkdir -p build saida
gcc -Wall -Iinclude main.c -Llib -Wl,-rpath,'$ORIGIN/../lib' -libge -lm -o build/main
```

- `-Iinclude`: onde está o `ibge_api.h`;
- `-Llib -libge`: liga com a biblioteca `lib/libibge.so`;
- `-Wl,-rpath,'$ORIGIN/../lib'`: faz o executável achar a `libibge.so` ao rodar;
- `-lm`: biblioteca matemática (`sin`, `cos`, `sqrt` do Haversine).

Compila-se **uma vez só**: todas as questões estão no mesmo executável e a escolha é feita ao rodar.

### 2. Executar uma questão

Há duas formas equivalentes: chamar o executável com o número ou usar o atalho do `make`.

| Questão | O que faz | Comando | Atalho |
|---|---|---|---|
| 1 | Distância entre Pau dos Ferros e Mossoró (consulta a API, **precisa de internet**) | `./build/main 1` | `make q1` |
| 2 | 10 municípios de RN, PB e CE mais próximos de Pau dos Ferros | `./build/main 2` | `make q2` |
| 3 | Municípios do RN a até 100 km de Mossoró **e** de Pau dos Ferros | `./build/main 3` | `make q3` |
| 5 | Existe rota Pau dos Ferros → Natal com arestas de até 20 km? (BFS) | `./build/main 5` | `make q5` |
| 6 | Menor rota Pau dos Ferros → João Pessoa com arestas de até 30 km (Dijkstra) | `./build/main 6` | `make q6` |
| 7 | Município com mais vizinhos (até 15 km) em cada UF | `./build/main 7` | `make q7` |
| 8 | Caixeiro viajante com os 19 municípios do RN iniciados por A ou B | `./build/main 8` | `make q8` |

Não existe questão 4 no enunciado (`docs/atividade.md` pula do 3 para o 5).

A questão 8 também gera `saida/q8_rota.csv`, que pode ser importado no Google My Maps (Criar mapa > Importar).

### 3. Executar todas

```bash
./build/main    # ou: make run
```

### Outros comandos

```bash
make teste           # confere o Haversine (Natal x Pau dos Ferros = 326,38 km)
make cache-nordeste  # gera data/municipios.csv só com RN, PB e CE
make cache-brasil    # completa o cache com todos os municípios (demora horas)
make clean           # apaga a pasta build/
```

### Sobre o cache

A questão 1 consulta a API diretamente. As questões 2 a 7 leem o cache `data/municipios.csv`, pois cada `ibgeBuscarMunicipio` faz duas requisições HTTP. O cache já está pronto no repositório (5570 municípios), então não é preciso gerá-lo. Se o gerador for interrompido, basta rodar de novo: ele pula os municípios que já estão no arquivo. A questão 8 não usa nem a API nem o cache: as coordenadas estão na tabela do enunciado, copiada no próprio `main.c`.

### Onde está cada questão no `main.c`

Cada questão é uma função (`questao1`, `questao2`, …, `questao8`). A função `main`, no fim do arquivo, lê o número passado na linha de comando e chama só a função correspondente.

## Ordem de leitura

1. `docs/COMO_USAR.md`: explica como compilar, instalar e utilizar a biblioteca IBGE em um programa C.
2. `docs/atividade.md`: apresenta a atividade proposta, suas regras e os exercícios envolvendo municípios, grafos e rotas.
3. `docs/RESULTADOS.md`: saídas de cada questão e decisões tomadas (base para o relatório).

## Aulas Gravadas

1. Teoria dos Grafos:
https://drive.google.com/file/d/1zzpTYdiXKSrrPTyshcbp9caAmzQJMXLF/view

2. Instruções iniciais do trabalho:
https://drive.google.com/file/d/1-zm0U9U642zVm85986OY5losHHhoe2qD/view?usp=sharing

3. Apresentação do trabalho e da biblioteca:
https://drive.google.com/file/d/18eWbVprSUcqOBNfs430Zs6SppyGp7hgD/view?usp=sharing