/* Questao 5: existe rota entre Pau dos Ferros e Natal com arestas de ate 20 km? */
#include <stdio.h>
#include <stdlib.h>

#include "cache.h"
#include "grafo.h"

#define PAU_DOS_FERROS 2409407
#define NATAL 2408102
#define LIMITE_KM 20.0

int main(void) {
  ListaMunicipios lista;
  if (!carregarMunicipios("RN", &lista)) return 1;
  int origem = buscarIndice(&lista, PAU_DOS_FERROS);
  int destino = buscarIndice(&lista, NATAL);

  Grafo *g = criarGrafo(&lista, LIMITE_KM);
  int *pai = malloc(g->n * sizeof(int));
  int *caminho = malloc(g->n * sizeof(int));

  printf("Questao 5 - Rota entre Pau dos Ferros e Natal (arestas <= %.0f km, BFS)\n",
         LIMITE_KM);
  printf("Grafo: %d vertices, %d arestas\n\n", g->n, g->arestas);

  if (bfs(g, origem, destino, pai)) {
    int n = montarCaminho(pai, destino, caminho);
    printf("Existe rota. Municipios visitados:\n");
    for (int i = 0; i < n; i++) printf("%3d. %s\n", i + 1, lista.itens[caminho[i]].nome);
  } else {
    printf("NAO existe rota: conexoes de ate %.0f km nao sao suficientes para ligar\n"
           "Pau dos Ferros a Natal.\n",
           LIMITE_KM);
  }

  free(pai);
  free(caminho);
  liberarGrafo(g);
  liberarLista(&lista);
  return 0;
}
