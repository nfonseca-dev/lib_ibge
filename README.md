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

```bash
make                 # compila tudo em build/
make run             # executa main.c: todas as questoes em sequencia
./build/main 6       # executa so uma questao
make teste           # confere o Haversine (Natal x Pau dos Ferros = 326,38 km)
make cache-nordeste  # gera data/municipios.csv com RN, PB e CE
make cache-brasil    # completa o cache com todos os municípios (demora horas)
make q1              # executa uma questão (q1, q2, q3, q5, q6, q7, q8)
```

A questão 1 consulta a API diretamente. As questões 2 a 7 leem o cache, pois cada `ibgeBuscarMunicipio` faz duas requisições HTTP. O cache já está pronto em `data/municipios.csv`. Se o gerador for interrompido, basta rodar de novo: ele pula os municípios que já estão no arquivo.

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