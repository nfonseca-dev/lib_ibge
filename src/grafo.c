#include "grafo.h"

#include <float.h>
#include <stdlib.h>

#include "geo.h"

/* Insere `destino` no inicio da lista de adjacencia de `origem`. */
static void inserir(Grafo *g, int origem, int destino, double peso) {
  Aresta *a = malloc(sizeof(Aresta));
  a->destino = destino;
  a->peso = peso;
  a->prox = g->adj[origem];
  g->adj[origem] = a;
  g->grau[origem]++;
}

Grafo *criarGrafo(const ListaMunicipios *lista, double limiteKm) {
  Grafo *g = malloc(sizeof(Grafo));
  g->n = lista->quantidade;
  g->arestas = 0;
  g->grau = calloc(g->n, sizeof(int));
  g->adj = calloc(g->n, sizeof(Aresta *));

  /* Compara cada par (i, j) uma unica vez. */
  for (int i = 0; i < g->n; i++) {
    for (int j = i + 1; j < g->n; j++) {
      const Municipio *a = &lista->itens[i];
      const Municipio *b = &lista->itens[j];
      double d = haversine(a->latitude, a->longitude, b->latitude, b->longitude);
      if (d <= limiteKm) {
        inserir(g, i, j, d); /* nao direcionado: insere nos dois sentidos */
        inserir(g, j, i, d);
        g->arestas++;
      }
    }
  }
  return g;
}

void liberarGrafo(Grafo *g) {
  for (int v = 0; v < g->n; v++) {
    Aresta *a = g->adj[v];
    while (a) {
      Aresta *prox = a->prox;
      free(a);
      a = prox;
    }
  }
  free(g->adj);
  free(g->grau);
  free(g);
}

double pesoAresta(const Grafo *g, int u, int v) {
  for (Aresta *a = g->adj[u]; a; a = a->prox)
    if (a->destino == v) return a->peso;
  return -1;
}

int bfs(const Grafo *g, int origem, int destino, int pai[]) {
  int *visitado = calloc(g->n, sizeof(int));
  int *fila = malloc(g->n * sizeof(int));
  int inicio = 0, fim = 0;

  for (int v = 0; v < g->n; v++) pai[v] = -1;
  visitado[origem] = 1;
  fila[fim++] = origem;

  while (inicio < fim) {
    int u = fila[inicio++];
    if (u == destino) break;
    for (Aresta *a = g->adj[u]; a; a = a->prox) {
      if (!visitado[a->destino]) {
        visitado[a->destino] = 1;
        pai[a->destino] = u;
        fila[fim++] = a->destino;
      }
    }
  }

  int achou = visitado[destino];
  free(visitado);
  free(fila);
  return achou;
}

void dijkstra(const Grafo *g, int origem, double dist[], int pai[]) {
  int *fechado = calloc(g->n, sizeof(int));
  for (int v = 0; v < g->n; v++) {
    dist[v] = DBL_MAX; /* "infinito": ainda nao alcancado */
    pai[v] = -1;
  }
  dist[origem] = 0;

  for (int passo = 0; passo < g->n; passo++) {
    /* Escolhe o vertice aberto com a menor distancia. */
    int u = -1;
    for (int v = 0; v < g->n; v++)
      if (!fechado[v] && (u == -1 || dist[v] < dist[u])) u = v;
    if (dist[u] == DBL_MAX) break; /* o resto e inalcancavel */
    fechado[u] = 1;

    /* Relaxa as arestas de u. */
    for (Aresta *a = g->adj[u]; a; a = a->prox) {
      if (dist[u] + a->peso < dist[a->destino]) {
        dist[a->destino] = dist[u] + a->peso;
        pai[a->destino] = u;
      }
    }
  }
  free(fechado);
}

int montarCaminho(const int pai[], int destino, int caminho[]) {
  int n = 0;
  for (int v = destino; v != -1; v = pai[v]) caminho[n++] = v;
  /* Foi montado do destino para a origem: inverte. */
  for (int i = 0; i < n / 2; i++) {
    int tmp = caminho[i];
    caminho[i] = caminho[n - 1 - i];
    caminho[n - 1 - i] = tmp;
  }
  return n;
}
