/*
 * Questao 8: caixeiro viajante com os 19 municipios do RN iniciados por A ou B,
 * saindo de Acari e voltando a Acari.
 *
 * Estrategia (o enunciado permite qualquer uma):
 *  1. Vizinho mais proximo: a partir da cidade atual, vai sempre para a cidade
 *     ainda nao visitada mais perto.
 *  2. 2-opt: melhora a rota invertendo trechos enquanto isso diminuir o total.
 *  3. Repete 1 e 2 comecando por cada uma das 19 cidades e fica com a melhor.
 *     Como a rota e um ciclo, no final ela e "girada" para comecar em Acari.
 */
#include <stdio.h>

#include "geo.h"

#define N 19

typedef struct {
  const char *nome;
  int codigo;
  double latitude, longitude;
} Cidade;

/* Tabela do enunciado. A posicao 0 (Acari) e o ponto de partida. */
static const Cidade CIDADES[N] = {
    {"Acari", 2400109, -6.423950, -36.639350},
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
    {"Brejinho", 2401800, -6.215850, -35.387900},
};

static double D[N][N]; /* grafo completo como matriz de adjacencia */

/* Distancia total da rota (rota[0] .. rota[N], com rota[N] = rota[0]). */
static double totalRota(const int rota[N + 1]) {
  double total = 0;
  for (int i = 0; i < N; i++) total += D[rota[i]][rota[i + 1]];
  return total;
}

static void vizinhoMaisProximo(int rota[N + 1], int inicio) {
  int visitado[N] = {0};
  rota[0] = inicio;
  visitado[inicio] = 1;
  for (int i = 1; i < N; i++) {
    int atual = rota[i - 1], melhor = -1;
    for (int j = 0; j < N; j++)
      if (!visitado[j] && (melhor == -1 || D[atual][j] < D[atual][melhor])) melhor = j;
    rota[i] = melhor;
    visitado[melhor] = 1;
  }
  rota[N] = inicio; /* fecha o ciclo */
}

/*
 * 2-opt: troca as arestas (a,b) e (c,d) por (a,c) e (b,d), o que equivale a
 * inverter o trecho entre b e c. Repete enquanto alguma troca encurtar a rota.
 */
static void doisOpt(int rota[N + 1]) {
  int melhorou = 1;
  while (melhorou) {
    melhorou = 0;
    for (int i = 1; i < N - 1; i++) {
      for (int j = i + 1; j < N; j++) {
        int a = rota[i - 1], b = rota[i], c = rota[j], d = rota[j + 1];
        double antes = D[a][b] + D[c][d];
        double depois = D[a][c] + D[b][d];
        if (depois < antes - 1e-9) {
          for (int x = i, y = j; x < y; x++, y--) { /* inverte rota[i..j] */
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

int main(void) {
  for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++)
      D[i][j] = haversine(CIDADES[i].latitude, CIDADES[i].longitude, CIDADES[j].latitude,
                          CIDADES[j].longitude);

  int melhor[N + 1];
  double melhorTotal = -1;
  for (int inicio = 0; inicio < N; inicio++) {
    int rota[N + 1];
    vizinhoMaisProximo(rota, inicio);
    doisOpt(rota);
    if (melhorTotal < 0 || totalRota(rota) < melhorTotal) {
      melhorTotal = totalRota(rota);
      for (int i = 0; i <= N; i++) melhor[i] = rota[i];
    }
  }

  /* Gira o ciclo para comecar (e terminar) em Acari, que e a cidade 0. */
  int rota[N + 1], k = 0;
  while (melhor[k] != 0) k++;
  for (int i = 0; i < N; i++) rota[i] = melhor[(k + i) % N];
  rota[N] = 0;

  printf("Questao 8 - Caixeiro viajante (%d municipios, saindo de Acari)\n\n", N);
  printf("     %-20s     Trecho\n", "Municipio");
  for (int i = 0; i <= N; i++) {
    printf("%3d. %-20s", i + 1, CIDADES[rota[i]].nome);
    if (i > 0) printf(" %7.2f km", D[rota[i - 1]][rota[i]]);
    printf("\n");
  }
  printf("\nDistancia total: %.2f km\n", totalRota(rota));

  /* CSV para importar no Google My Maps (Criar mapa > Importar). */
  FILE *f = fopen("saida/q8_rota.csv", "w");
  if (f) {
    fprintf(f, "ordem,nome,latitude,longitude\n");
    for (int i = 0; i < N; i++)
      fprintf(f, "%d,%s,%.6f,%.6f\n", i + 1, CIDADES[rota[i]].nome, CIDADES[rota[i]].latitude,
              CIDADES[rota[i]].longitude);
    fclose(f);
    printf("\nPontos salvos em saida/q8_rota.csv (importe no Google My Maps).\n");
  }
  printf("A distancia e geografica (linha reta); a rodoviaria do Google Maps e maior.\n");
  return 0;
}
