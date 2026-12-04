#ifndef GRAFO_H
#define GRAFO_H

#include "cache.h"

/* No da lista de adjacencia: aresta ate `destino` com peso em km. */
typedef struct Aresta {
  int destino;
  double peso;
  struct Aresta *prox;
} Aresta;

/* Grafo nao direcionado. O vertice i e o municipio lista.itens[i]. */
typedef struct {
  int n;         /* quantidade de vertices */
  int arestas;   /* quantidade de arestas */
  int *grau;     /* grau[v] = quantidade de vizinhos de v */
  Aresta **adj;  /* adj[v] = lista de arestas que saem de v */
} Grafo;

/* Cria o grafo com uma aresta entre cada par a no maximo `limiteKm`. */
Grafo *criarGrafo(const ListaMunicipios *lista, double limiteKm);
void liberarGrafo(Grafo *g);

/* Peso da aresta u--v, ou -1 se ela nao existir. */
double pesoAresta(const Grafo *g, int u, int v);

/* BFS. Preenche pai[] e retorna 1 se chegou ao destino. */
int bfs(const Grafo *g, int origem, int destino, int pai[]);

/* Dijkstra. Preenche dist[] e pai[] para todos os vertices. */
void dijkstra(const Grafo *g, int origem, double dist[], int pai[]);

/*
 * Monta o caminho origem -> destino seguindo pai[] de tras para frente.
 * Retorna a quantidade de vertices escritos em caminho[].
 */
int montarCaminho(const int pai[], int destino, int caminho[]);

#endif
