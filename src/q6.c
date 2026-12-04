/* Questao 6: menor rota (Dijkstra) entre Pau dos Ferros e Joao Pessoa, arestas <= 30 km. */
#include <float.h>
#include <stdio.h>
#include <stdlib.h>

#include "cache.h"
#include "grafo.h"

#define PAU_DOS_FERROS 2409407
#define JOAO_PESSOA 2507507
#define LIMITE_KM 30.0

int main(void) {
  ListaMunicipios lista;
  if (!carregarMunicipios("RN PB CE", &lista)) return 1;
  int origem = buscarIndice(&lista, PAU_DOS_FERROS);
  int destino = buscarIndice(&lista, JOAO_PESSOA);

  Grafo *g = criarGrafo(&lista, LIMITE_KM);
  double *dist = malloc(g->n * sizeof(double));
  int *pai = malloc(g->n * sizeof(int));
  int *caminho = malloc(g->n * sizeof(int));

  printf("Questao 6 - Menor rota entre Pau dos Ferros e Joao Pessoa (Dijkstra)\n");
  printf("Grafo com arestas <= %.0f km: %d vertices, %d arestas\n\n", LIMITE_KM, g->n,
         g->arestas);

  dijkstra(g, origem, dist, pai);

  if (dist[destino] == DBL_MAX) {
    printf("NAO existe rota com arestas de ate %.0f km.\n", LIMITE_KM);
    /* Discussao: aumenta o limite de 1 em 1 km ate existir rota. */
    double limite = LIMITE_KM;
    while (dist[destino] == DBL_MAX) {
      limite += 1.0;
      liberarGrafo(g);
      g = criarGrafo(&lista, limite);
      dijkstra(g, origem, dist, pai);
    }
    printf("A rota passa a existir com limite de %.0f km.\n\n", limite);
  }

  int n = montarCaminho(pai, destino, caminho);
  printf("     %-30s UF     Trecho\n", "Municipio");
  for (int i = 0; i < n; i++) {
    Municipio *m = &lista.itens[caminho[i]];
    printf("%3d. %-30s %-4s", i + 1, m->nome, m->uf);
    if (i > 0) printf(" %6.2f km", pesoAresta(g, caminho[i - 1], caminho[i]));
    printf("\n");
  }
  printf("\nDistancia total: %.2f km\n", dist[destino]);

  free(dist);
  free(pai);
  free(caminho);
  liberarGrafo(g);
  liberarLista(&lista);
  return 0;
}
