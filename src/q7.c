/* Questao 7: municipio com mais vizinhos (<= 15 km) em cada UF, considerando o Brasil. */
#include <stdio.h>
#include <string.h>

#include "cache.h"
#include "grafo.h"

#define LIMITE_KM 15.0

static const char *UFS[] = {"RO", "AC", "AM", "RR", "PA", "AP", "TO", "MA", "PI",
                            "CE", "RN", "PB", "PE", "AL", "SE", "BA", "MG", "ES",
                            "RJ", "SP", "PR", "SC", "RS", "MS", "MT", "GO", "DF"};

int main(void) {
  ListaMunicipios lista;
  if (!carregarMunicipios(NULL, &lista)) return 1; /* NULL = todas as UFs */

  Grafo *g = criarGrafo(&lista, LIMITE_KM);
  printf("Questao 7 - Municipio com mais vizinhos (arestas <= %.0f km) por UF\n", LIMITE_KM);
  printf("Grafo: %d vertices, %d arestas\n\n", g->n, g->arestas);
  printf("UF  %-32s Codigo   Vizinhos  Outra UF\n", "Municipio");

  for (int u = 0; u < 27; u++) {
    const char *uf = UFS[u];

    /* 1a passada: maior grau entre os municipios da UF. */
    int maior = 0;
    for (int v = 0; v < g->n; v++)
      if (strcmp(lista.itens[v].uf, uf) == 0 && g->grau[v] > maior) maior = g->grau[v];

    if (maior == 0) {
      printf("%-3s (nenhum municipio tem vizinho a <= %.0f km: todos empatam com 0)\n", uf,
             LIMITE_KM);
      continue;
    }

    /* 2a passada: mostra todos com esse grau (empates). */
    for (int v = 0; v < g->n; v++) {
      Municipio *m = &lista.itens[v];
      if (strcmp(m->uf, uf) != 0 || g->grau[v] != maior) continue;

      int outraUf = 0;
      for (Aresta *a = g->adj[v]; a; a = a->prox)
        if (strcmp(lista.itens[a->destino].uf, uf) != 0) outraUf++;

      printf("%-3s %-32s %-8d %8d %9d\n", uf, m->nome, m->codigo, maior, outraUf);
    }
  }

  liberarGrafo(g);
  liberarLista(&lista);
  return 0;
}
