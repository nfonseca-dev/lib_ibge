/*
 * Atividade 03 - Grafos e localizacao de municipios (biblioteca IBGE).
 *
 * Todos os algoritmos estao neste arquivo:
 *   - Haversine (distancia de grande circulo)
 *   - leitura do cache de coordenadas (data/municipios.csv)
 *   - grafo nao direcionado com lista de adjacencia
 *   - BFS, Dijkstra, vizinho mais proximo e 2-opt
 *   - uma funcao por questao (questao1 ... questao8)
 *
 * Uso: ./build/main        (todas as questoes)
 *      ./build/main 6      (so a questao 6)
 */
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "include/ibge_api.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define RAIO_TERRA_KM 6371.0
#define CAMINHO_CACHE "data/municipios.csv"

#define PAU_DOS_FERROS 2409407
#define MOSSORO 2408003
#define NATAL 2408102
#define JOAO_PESSOA 2507507

/* ======================================================================== */
/* Haversine                                                                */
/* ======================================================================== */

double grausParaRadianos(double graus) { return graus * M_PI / 180.0; }

/* Distancia de grande circulo, em km, entre dois pontos dados em graus.
 * E linha reta sobre a superficie da Terra, nao a distancia por rodovias. */
double haversine(double lat1, double lon1, double lat2, double lon2)
{
  double phi1 = grausParaRadianos(lat1);
  double phi2 = grausParaRadianos(lat2);
  double dPhi = phi2 - phi1;
  double dLambda = grausParaRadianos(lon2) - grausParaRadianos(lon1);

  double sinPhi = sin(dPhi / 2.0);
  double sinLambda = sin(dLambda / 2.0);
  double a = sinPhi * sinPhi + cos(phi1) * cos(phi2) * sinLambda * sinLambda;
  double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));

  return RAIO_TERRA_KM * c;
}

/* ======================================================================== */
/* Cache de municipios                                                      */
/* ======================================================================== */

/* Vetor dinamico de municipios. */
typedef struct
{
  Municipio *itens;
  int quantidade;
} ListaMunicipios;

/*
 * Le o cache (codigo;nome;uf;latitude;longitude) e guarda em `lista` os
 * municipios das UFs indicadas em `ufs` (ex.: "RN PB CE"). NULL = todas.
 * Usamos o cache porque cada ibgeBuscarMunicipio faz duas requisicoes HTTP.
 */
int carregarMunicipios(const char *ufs, ListaMunicipios *lista)
{
  lista->itens = NULL;
  lista->quantidade = 0;

  FILE *arquivo = fopen(CAMINHO_CACHE, "r");
  if (!arquivo)
  {
    printf("Cache %s nao encontrado. Rode: make cache-brasil\n", CAMINHO_CACHE);
    return 0;
  }

  int capacidade = 0;
  Municipio m;
  memset(&m, 0, sizeof(m));
  /* %[^;] le tudo ate o proximo ';' (o nome pode ter espacos). */
  while (fscanf(arquivo, "%d;%99[^;];%2[^;];%lf;%lf\n", &m.codigo, m.nome, m.uf,
                &m.latitude, &m.longitude) == 5)
  {
    if (ufs != NULL && strstr(ufs, m.uf) == NULL)
      continue; /* UF fora do filtro */

    if (lista->quantidade == capacidade)
    { /* vetor cheio: dobra o tamanho */
      capacidade = capacidade ? capacidade * 2 : 256;
      lista->itens = realloc(lista->itens, capacidade * sizeof(Municipio));
    }
    lista->itens[lista->quantidade++] = m;
  }
  fclose(arquivo);
  return lista->quantidade;
}

/* Posicao do municipio com esse codigo na lista, ou -1 se nao existir. */
int buscarIndice(const ListaMunicipios *lista, int codigo)
{
  for (int i = 0; i < lista->quantidade; i++)
    if (lista->itens[i].codigo == codigo)
      return i;
  return -1;
}

void liberarLista(ListaMunicipios *lista)
{
  free(lista->itens);
  lista->itens = NULL;
  lista->quantidade = 0;
}

/* ======================================================================== */
/* Grafo (lista de adjacencia)                                              */
/* ======================================================================== */

/* No da lista de adjacencia: aresta ate `destino` com peso em km. */
typedef struct Aresta
{
  int destino;
  double peso;
  struct Aresta *prox;
} Aresta;

/* Grafo nao direcionado. O vertice i e o municipio lista.itens[i]. */
typedef struct
{
  int n;        /* quantidade de vertices */
  int arestas;  /* quantidade de arestas */
  int *grau;    /* grau[v] = quantidade de vizinhos de v */
  Aresta **adj; /* adj[v] = lista de arestas que saem de v */
} Grafo;

/* Insere `destino` no inicio da lista de adjacencia de `origem`. */
void inserirAresta(Grafo *g, int origem, int destino, double peso)
{
  Aresta *a = malloc(sizeof(Aresta));
  a->destino = destino;
  a->peso = peso;
  a->prox = g->adj[origem];
  g->adj[origem] = a;
  g->grau[origem]++;
}

/* Cria o grafo com uma aresta entre cada par a no maximo `limiteKm`. */
Grafo *criarGrafo(const ListaMunicipios *lista, double limiteKm)
{
  Grafo *g = malloc(sizeof(Grafo));
  g->n = lista->quantidade;
  g->arestas = 0;
  g->grau = calloc(g->n, sizeof(int));
  g->adj = calloc(g->n, sizeof(Aresta *));

  /* Compara cada par (i, j) uma unica vez. */
  for (int i = 0; i < g->n; i++)
  {
    for (int j = i + 1; j < g->n; j++)
    {
      const Municipio *a = &lista->itens[i];
      const Municipio *b = &lista->itens[j];
      double d = haversine(a->latitude, a->longitude, b->latitude, b->longitude);
      if (d <= limiteKm)
      {
        inserirAresta(g, i, j, d); /* nao direcionado: insere nos dois sentidos */
        inserirAresta(g, j, i, d);
        g->arestas++;
      }
    }
  }
  return g;
}

void liberarGrafo(Grafo *g)
{
  for (int v = 0; v < g->n; v++)
  {
    Aresta *a = g->adj[v];
    while (a)
    {
      Aresta *prox = a->prox;
      free(a);
      a = prox;
    }
  }
  free(g->adj);
  free(g->grau);
  free(g);
}

/* Peso da aresta u--v, ou -1 se ela nao existir. */
double pesoAresta(const Grafo *g, int u, int v)
{
  for (Aresta *a = g->adj[u]; a; a = a->prox)
    if (a->destino == v)
      return a->peso;
  return -1;
}

/* BFS (fila). Preenche pai[] e retorna 1 se chegou ao destino.
 * Encontra o caminho com MENOS ARESTAS, nao o de menor distancia. */
int bfs(const Grafo *g, int origem, int destino, int pai[])
{
  int *visitado = calloc(g->n, sizeof(int));
  int *fila = malloc(g->n * sizeof(int));
  int inicio = 0, fim = 0;

  for (int v = 0; v < g->n; v++)
    pai[v] = -1;
  visitado[origem] = 1;
  fila[fim++] = origem;

  while (inicio < fim)
  {
    int u = fila[inicio++];
    if (u == destino)
      break;
    for (Aresta *a = g->adj[u]; a; a = a->prox)
    {
      if (!visitado[a->destino])
      {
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

/* Dijkstra O(V^2). Preenche dist[] e pai[] para todos os vertices.
 * Encontra o caminho de MENOR SOMA DE PESOS (km). */
void dijkstra(const Grafo *g, int origem, double dist[], int pai[])
{
  int *fechado = calloc(g->n, sizeof(int));
  for (int v = 0; v < g->n; v++)
  {
    dist[v] = DBL_MAX; /* "infinito": ainda nao alcancado */
    pai[v] = -1;
  }
  dist[origem] = 0;

  for (int passo = 0; passo < g->n; passo++)
  {
    /* Escolhe o vertice aberto com a menor distancia. */
    int u = -1;
    for (int v = 0; v < g->n; v++)
      if (!fechado[v] && (u == -1 || dist[v] < dist[u]))
        u = v;
    if (dist[u] == DBL_MAX)
      break; /* o resto e inalcancavel */
    fechado[u] = 1;

    /* Relaxa as arestas de u. */
    for (Aresta *a = g->adj[u]; a; a = a->prox)
    {
      if (dist[u] + a->peso < dist[a->destino])
      {
        dist[a->destino] = dist[u] + a->peso;
        pai[a->destino] = u;
      }
    }
  }
  free(fechado);
}

/* Monta o caminho origem -> destino seguindo pai[] de tras para frente.
 * Retorna a quantidade de vertices escritos em caminho[]. */
int montarCaminho(const int pai[], int destino, int caminho[])
{
  int n = 0;
  for (int v = destino; v != -1; v = pai[v])
    caminho[n++] = v;
  /* Foi montado do destino para a origem: inverte. */
  for (int i = 0; i < n / 2; i++)
  {
    int tmp = caminho[i];
    caminho[i] = caminho[n - 1 - i];
    caminho[n - 1 - i] = tmp;
  }
  return n;
}

/* ======================================================================== */
/* Questao 1: distancia entre Pau dos Ferros e Mossoro (consulta a API)    */
/* ======================================================================== */

void questao1(void)
{
  printf("Questao 1 - Distancia entre duas cidades\n\n");

  /* Conferencia com o exemplo do enunciado: Natal x Pau dos Ferros = 326,38 km. */
  printf("Conferencia do Haversine (Natal x Pau dos Ferros): %.2f km (esperado 326.38)\n\n",
         haversine(-5.801900, -35.222700, -6.102950, -38.158300));

  Municipio a, b;
  if (ibgeBuscarMunicipio(PAU_DOS_FERROS, &a) != IBGE_OK ||
      ibgeBuscarMunicipio(MOSSORO, &b) != IBGE_OK)
  {
    printf("Erro ao consultar a API do IBGE (sem internet?).\n");
    return;
  }

  printf("%-16s codigo %d  latitude %10.6f  longitude %10.6f\n", a.nome, a.codigo,
         a.latitude, a.longitude);
  printf("%-16s codigo %d  latitude %10.6f  longitude %10.6f\n", b.nome, b.codigo,
         b.latitude, b.longitude);

  double d = haversine(a.latitude, a.longitude, b.latitude, b.longitude);
  printf("\nDistancia: %.2f km\n", d);
  printf("\nEsta e a distancia de grande circulo (linha reta sobre a superficie da\n"
         "Terra, formula de Haversine com R = 6371 km). Nao e a distancia por\n"
         "rodovias, que costuma ser maior porque as estradas fazem curvas.\n");
}

/* ======================================================================== */
/* Questao 2: dez municipios de RN, PB e CE mais proximos de Pau dos Ferros */
/* ======================================================================== */

#define TOP 10

/* Par municipio-distancia que sera ordenado. */
typedef struct
{
  Municipio *municipio;
  double distancia;
} Par;

/* Comparador do qsort: ordem crescente de distancia. */
int compararDistancia(const void *a, const void *b)
{
  const Par *pa = a, *pb = b;
  if (pa->distancia < pb->distancia)
    return -1;
  if (pa->distancia > pb->distancia)
    return 1;
  return 0;
}

void questao2(void)
{
  ListaMunicipios lista;
  if (!carregarMunicipios("RN PB CE", &lista))
    return;

  int ref = buscarIndice(&lista, PAU_DOS_FERROS);
  Municipio *pdf = &lista.itens[ref];

  Par *pares = malloc(lista.quantidade * sizeof(Par));
  int n = 0;
  for (int i = 0; i < lista.quantidade; i++)
  {
    if (i == ref)
      continue; /* nao inclui Pau dos Ferros */
    Municipio *m = &lista.itens[i];
    pares[n].municipio = m;
    pares[n].distancia = haversine(pdf->latitude, pdf->longitude, m->latitude, m->longitude);
    n++;
  }
  qsort(pares, n, sizeof(Par), compararDistancia);

  printf("Questao 2 - %d municipios mais proximos de Pau dos Ferros\n", TOP);
  printf("(%d municipios de RN, PB e CE comparados)\n\n", n);
  printf("Pos  %-30s UF   Codigo    Distancia\n", "Municipio");
  for (int i = 0; i < TOP; i++)
  {
    Municipio *m = pares[i].municipio;
    printf("%3d  %-30s %-4s %-9d %6.2f km\n", i + 1, m->nome, m->uf, m->codigo,
           pares[i].distancia);
  }

  free(pares);
  liberarLista(&lista);
}

/* ======================================================================== */
/* Questao 3: municipios do RN a <= 100 km de Mossoro E de Pau dos Ferros   */
/* ======================================================================== */

#define RAIO_KM 100.0

void questao3(void)
{
  ListaMunicipios lista;
  if (!carregarMunicipios("RN", &lista))
    return;

  Municipio *mos = &lista.itens[buscarIndice(&lista, MOSSORO)];
  Municipio *pdf = &lista.itens[buscarIndice(&lista, PAU_DOS_FERROS)];

  printf("Questao 3 - Municipios do RN a <= %.0f km de Mossoro E de Pau dos Ferros\n\n",
         RAIO_KM);
  printf("%-30s %13s %18s\n", "Municipio", "d(Mossoro)", "d(Pau dos Ferros)");

  int encontrados = 0;
  for (int i = 0; i < lista.quantidade; i++)
  {
    Municipio *m = &lista.itens[i];
    double dMos = haversine(mos->latitude, mos->longitude, m->latitude, m->longitude);
    double dPdf = haversine(pdf->latitude, pdf->longitude, m->latitude, m->longitude);
    if (dMos <= RAIO_KM && dPdf <= RAIO_KM)
    {
      printf("%-30s %10.2f km %15.2f km\n", m->nome, dMos, dPdf);
      encontrados++;
    }
  }
  printf("\nTotal: %d municipio(s).\n", encontrados);

  liberarLista(&lista);
}

/* ======================================================================== */
/* Questao 5: rota entre Pau dos Ferros e Natal com arestas <= 20 km (BFS) */
/* ======================================================================== */

#define LIMITE_Q5 20.0

void questao5(void)
{
  ListaMunicipios lista;
  if (!carregarMunicipios("RN", &lista))
    return;
  int origem = buscarIndice(&lista, PAU_DOS_FERROS);
  int destino = buscarIndice(&lista, NATAL);

  Grafo *g = criarGrafo(&lista, LIMITE_Q5);
  int *pai = malloc(g->n * sizeof(int));
  int *caminho = malloc(g->n * sizeof(int));

  printf("Questao 5 - Rota entre Pau dos Ferros e Natal (arestas <= %.0f km, BFS)\n",
         LIMITE_Q5);
  printf("Grafo: %d vertices, %d arestas\n\n", g->n, g->arestas);

  if (bfs(g, origem, destino, pai))
  {
    int n = montarCaminho(pai, destino, caminho);
    printf("Existe rota. Municipios visitados:\n");
    for (int i = 0; i < n; i++)
      printf("%3d. %s\n", i + 1, lista.itens[caminho[i]].nome);
  }
  else
  {
    printf("NAO existe rota: conexoes de ate %.0f km nao sao suficientes para ligar\n"
           "Pau dos Ferros a Natal.\n",
           LIMITE_Q5);
  }

  free(pai);
  free(caminho);
  liberarGrafo(g);
  liberarLista(&lista);
}

/* ======================================================================== */
/* Questao 6: menor rota Pau dos Ferros -> Joao Pessoa, arestas <= 30 km   */
/* ======================================================================== */

#define LIMITE_Q6 30.0

void questao6(void)
{
  ListaMunicipios lista;
  if (!carregarMunicipios("RN PB CE", &lista))
    return;
  int origem = buscarIndice(&lista, PAU_DOS_FERROS);
  int destino = buscarIndice(&lista, JOAO_PESSOA);

  Grafo *g = criarGrafo(&lista, LIMITE_Q6);
  double *dist = malloc(g->n * sizeof(double));
  int *pai = malloc(g->n * sizeof(int));
  int *caminho = malloc(g->n * sizeof(int));

  printf("Questao 6 - Menor rota entre Pau dos Ferros e Joao Pessoa (Dijkstra)\n");
  printf("Grafo com arestas <= %.0f km: %d vertices, %d arestas\n\n", LIMITE_Q6, g->n,
         g->arestas);

  dijkstra(g, origem, dist, pai);

  if (dist[destino] == DBL_MAX)
  {
    printf("NAO existe rota com arestas de ate %.0f km.\n", LIMITE_Q6);
    /* Discussao: aumenta o limite de 1 em 1 km ate existir rota. */
    double limite = LIMITE_Q6;
    while (dist[destino] == DBL_MAX)
    {
      limite += 1.0;
      liberarGrafo(g);
      g = criarGrafo(&lista, limite);
      dijkstra(g, origem, dist, pai);
    }
    printf("A rota passa a existir com limite de %.0f km.\n\n", limite);
  }

  int n = montarCaminho(pai, destino, caminho);
  printf("     %-30s UF     Trecho\n", "Municipio");
  for (int i = 0; i < n; i++)
  {
    Municipio *m = &lista.itens[caminho[i]];
    printf("%3d. %-30s %-4s", i + 1, m->nome, m->uf);
    if (i > 0)
      printf(" %6.2f km", pesoAresta(g, caminho[i - 1], caminho[i]));
    printf("\n");
  }
  printf("\nDistancia total: %.2f km\n", dist[destino]);

  free(dist);
  free(pai);
  free(caminho);
  liberarGrafo(g);
  liberarLista(&lista);
}

/* ======================================================================== */
/* Questao 7: municipio com mais vizinhos (<= 15 km) em cada UF            */
/* ======================================================================== */

#define LIMITE_Q7 15.0

const char *UFS[] = {"RO", "AC", "AM", "RR", "PA", "AP", "TO", "MA", "PI",
                     "CE", "RN", "PB", "PE", "AL", "SE", "BA", "MG", "ES",
                     "RJ", "SP", "PR", "SC", "RS", "MS", "MT", "GO", "DF"};

void questao7(void)
{
  ListaMunicipios lista;
  if (!carregarMunicipios(NULL, &lista))
    return; /* NULL = todas as UFs */

  Grafo *g = criarGrafo(&lista, LIMITE_Q7);
  printf("Questao 7 - Municipio com mais vizinhos (arestas <= %.0f km) por UF\n", LIMITE_Q7);
  printf("Grafo: %d vertices, %d arestas\n\n", g->n, g->arestas);
  printf("UF  %-32s Codigo   Vizinhos  Outra UF\n", "Municipio");

  for (int u = 0; u < 27; u++)
  {
    const char *uf = UFS[u];

    /* 1a passada: maior grau entre os municipios da UF. */
    int maior = 0;
    for (int v = 0; v < g->n; v++)
      if (strcmp(lista.itens[v].uf, uf) == 0 && g->grau[v] > maior)
        maior = g->grau[v];

    if (maior == 0)
    {
      printf("%-3s (nenhum municipio tem vizinho a <= %.0f km: todos empatam com 0)\n", uf,
             LIMITE_Q7);
      continue;
    }

    /* 2a passada: mostra todos com esse grau (empates). */
    for (int v = 0; v < g->n; v++)
    {
      Municipio *m = &lista.itens[v];
      if (strcmp(m->uf, uf) != 0 || g->grau[v] != maior)
        continue;

      int outraUf = 0;
      for (Aresta *a = g->adj[v]; a; a = a->prox)
        if (strcmp(lista.itens[a->destino].uf, uf) != 0)
          outraUf++;

      printf("%-3s %-32s %-8d %8d %9d\n", uf, m->nome, m->codigo, maior, outraUf);
    }
  }

  liberarGrafo(g);
  liberarLista(&lista);
}

/* ======================================================================== */
/* Questao 8: caixeiro viajante com os 19 municipios do RN (A ou B)        */
/* ======================================================================== */
/*
 * Estrategia (o enunciado permite qualquer uma):
 *  1. Vizinho mais proximo: da cidade atual vai sempre para a nao visitada
 *     mais perto.
 *  2. 2-opt: melhora a rota invertendo trechos enquanto o total diminuir.
 *  3. Repete 1 e 2 comecando por cada uma das 19 cidades e fica com a melhor.
 *     Como a rota e um ciclo, no final ela e "girada" para comecar em Acari.
 */

#define N 8

typedef struct
{
  const char *nome;
  int codigo;
  double latitude, longitude;
} Cidade;

/* Tabela do enunciado. A posicao 0 (Mossoro) e o ponto de partida. */
const Cidade CIDADES[N] = {

    {"Mossoró", 2408003, -5.1875, -37.3442},
    {"Natal", 2401900, -5.795800, -35.201600},
    {"Parnamirim", 2403251, -5.9061, -35.2604},
    {"Macaíba", 2407104, -5.8601, -35.3498},
    {"São Gonçalo do Amarante",
     2412005, -5.7933, -35.3294},
    {"Ceará-Mirim", 2402600, -5.6339, -35.4258},
    {"Extremoz", 2403608,
     -5.7058, -35.3069},
    {"Caicó", 2402006,
     -6.4578, -37.0978},

    /* {"Acari", 2400109, -6.423950, -36.639350},
    {"Assú", 2400208, -5.592250, -37.005600},
    {"Afonso Bezerra", 2400307, -5.484150, -36.650150},
    {"Água Nova", 2400406, -6.208850, -38.314950},
    {"Alexandria", 2400505, -6.365650, -37.984400},
    {"Almino Afonso", 2400604, -6.156850, -37.748900},
    {"Alto do Rodrigues", 2400703, -5.342750, -36.687700},
    {"Angicos", 2400802, -5.642400, -36.516700},
    {"Antônio Martins", 2400901, -6.213250, -37.920050},
    {"Apodi", 2401008, -5.628800, -37.865950},
    {"Areia Branca", 2401107, -5.021650, -37.004300},
    {"Arez", 2401206, -6.195250, -35.204450},
    {"Baía Formosa", 2401404, -6.419300, -35.047900},
    {"Baraúna", 2401453, -5.081900, -37.627650},
    {"Barcelona", 2401503, -5.985350, -35.933300},
    {"Bento Fernandes", 2401602, -5.670900, -35.786900},
    {"Bodó", 2401651, -5.954100, -36.440700},
    {"Bom Jesus", 2401701, -6.005900, -35.593800},
    {"Brejinho", 2401800, -6.215850, -35.387900}, */

};

double D[N][N]; /* grafo completo como matriz de adjacencia */

/* Distancia total da rota (rota[0] .. rota[N], com rota[N] = rota[0]). */
double totalRota(const int rota[N + 1])
{
  double total = 0;
  for (int i = 0; i < N; i++)
    total += D[rota[i]][rota[i + 1]];
  return total;
}

void vizinhoMaisProximo(int rota[N + 1], int inicio)
{
  int visitado[N] = {0};
  rota[0] = inicio;
  visitado[inicio] = 1;
  for (int i = 1; i < N; i++)
  {
    int atual = rota[i - 1], melhor = -1;
    for (int j = 0; j < N; j++)
      if (!visitado[j] && (melhor == -1 || D[atual][j] < D[atual][melhor]))
        melhor = j;
    rota[i] = melhor;
    visitado[melhor] = 1;
  }
  rota[N] = inicio; /* fecha o ciclo */
}

/* 2-opt: troca as arestas (a,b) e (c,d) por (a,c) e (b,d), o que equivale a
 * inverter o trecho entre b e c. Repete enquanto alguma troca encurtar a rota. */
void doisOpt(int rota[N + 1])
{
  int melhorou = 1;
  while (melhorou)
  {
    melhorou = 0;
    for (int i = 1; i < N - 1; i++)
    {
      for (int j = i + 1; j < N; j++)
      {
        int a = rota[i - 1], b = rota[i], c = rota[j], d = rota[j + 1];
        double antes = D[a][b] + D[c][d];
        double depois = D[a][c] + D[b][d];
        if (depois < antes - 1e-9)
        {
          for (int x = i, y = j; x < y; x++, y--)
          { /* inverte rota[i..j] */
            int tmp = rota[x];
            rota[x] = rota[y];
            rota[y] = tmp;
          }
          melhorou = 1;
        }
      }
    }
  }
}

void questao8(void)
{
  for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++)
      D[i][j] = haversine(CIDADES[i].latitude, CIDADES[i].longitude, CIDADES[j].latitude,
                          CIDADES[j].longitude);

  int melhor[N + 1];
  double melhorTotal = -1;
  for (int inicio = 0; inicio < N; inicio++)
  {
    int rota[N + 1];
    vizinhoMaisProximo(rota, inicio);
    doisOpt(rota);
    if (melhorTotal < 0 || totalRota(rota) < melhorTotal)
    {
      melhorTotal = totalRota(rota);
      for (int i = 0; i <= N; i++)
        melhor[i] = rota[i];
    }
  }

  /* Gira o ciclo para comecar (e terminar) em Mossoró, que e a cidade 0. */
  int rota[N + 1], k = 0;
  while (melhor[k] != 0)
    k++;
  for (int i = 0; i < N; i++)
    rota[i] = melhor[(k + i) % N];
  rota[N] = 0;

  printf("Questao 8 - Caixeiro viajante (%d municipios, saindo de Mossoró)\n\n", N);
  printf("     %-20s     Trecho\n", "Municipio");
  for (int i = 0; i <= N; i++)
  {
    printf("%3d. %-20s", i + 1, CIDADES[rota[i]].nome);
    if (i > 0)
      printf(" %7.2f km", D[rota[i - 1]][rota[i]]);
    printf("\n");
  }
  printf("\nDistancia total: %.2f km\n", totalRota(rota));

  /* CSV para importar no Google My Maps (Criar mapa > Importar). */
  FILE *f = fopen("saida/q8_rota.csv", "w");
  if (f)
  {
    fprintf(f, "ordem,nome,latitude,longitude\n");
    for (int i = 0; i < N; i++)
      fprintf(f, "%d,%s,%.6f,%.6f\n", i + 1, CIDADES[rota[i]].nome, CIDADES[rota[i]].latitude,
              CIDADES[rota[i]].longitude);
    fclose(f);
    printf("\nPontos salvos em saida/q8_rota.csv (importe no Google My Maps).\n");
  }
  printf("A distancia e geografica (linha reta); a rodoviaria do Google Maps e maior.\n");
}

/* ======================================================================== */
/* Programa principal                                                       */
/* ======================================================================== */

int main(int argc, char *argv[])
{
  int q = (argc > 1) ? atoi(argv[1]) : 0; /* 0 = todas */

  if (q == 0 || q == 1)
  {
    questao1();
    printf("\n----------\n\n");
  }
  if (q == 0 || q == 2)
  {
    questao2();
    printf("\n----------\n\n");
  }
  if (q == 0 || q == 3)
  {
    questao3();
    printf("\n----------\n\n");
  }
  if (q == 0 || q == 5)
  {
    questao5();
    printf("\n----------\n\n");
  }
  if (q == 0 || q == 6)
  {
    questao6();
    printf("\n----------\n\n");
  }
  if (q == 0 || q == 7)
  {
    questao7();
    printf("\n----------\n\n");
  }
  if (q == 0 || q == 8)
  {
    questao8();
  }
  return 0;
}
