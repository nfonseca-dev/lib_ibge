/* Questao 2: dez municipios de RN, PB e CE mais proximos de Pau dos Ferros. */
#include <stdio.h>
#include <stdlib.h>

#include "cache.h"
#include "geo.h"

#define PAU_DOS_FERROS 2409407
#define TOP 10

/* Par municipio-distancia que sera ordenado. */
typedef struct {
  Municipio *municipio;
  double distancia;
} Par;

/* Comparador do qsort: ordem crescente de distancia. */
static int compararDistancia(const void *a, const void *b) {
  const Par *pa = a, *pb = b;
  if (pa->distancia < pb->distancia) return -1;
  if (pa->distancia > pb->distancia) return 1;
  return 0;
}

int main(void) {
  ListaMunicipios lista;
  if (!carregarMunicipios("RN PB CE", &lista)) return 1;

  int ref = buscarIndice(&lista, PAU_DOS_FERROS);
  if (ref < 0) return 1;
  Municipio *pdf = &lista.itens[ref];

  Par *pares = malloc(lista.quantidade * sizeof(Par));
  int n = 0;
  for (int i = 0; i < lista.quantidade; i++) {
    if (i == ref) continue; /* nao inclui Pau dos Ferros */
    Municipio *m = &lista.itens[i];
    pares[n].municipio = m;
    pares[n].distancia = haversine(pdf->latitude, pdf->longitude, m->latitude, m->longitude);
    n++;
  }
  qsort(pares, n, sizeof(Par), compararDistancia);

  printf("Questao 2 - %d municipios mais proximos de Pau dos Ferros\n", TOP);
  printf("(%d municipios de RN, PB e CE comparados)\n\n", n);
  printf("Pos  %-30s UF   Codigo    Distancia\n", "Municipio");
  for (int i = 0; i < TOP; i++) {
    Municipio *m = pares[i].municipio;
    printf("%3d  %-30s %-4s %-9d %6.2f km\n", i + 1, m->nome, m->uf, m->codigo,
           pares[i].distancia);
  }

  free(pares);
  liberarLista(&lista);
  return 0;
}
