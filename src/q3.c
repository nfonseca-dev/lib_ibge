/* Questao 3: municipios do RN a no maximo 100 km de Mossoro e de Pau dos Ferros. */
#include <stdio.h>

#include "cache.h"
#include "geo.h"

#define PAU_DOS_FERROS 2409407
#define MOSSORO 2408003
#define RAIO_KM 100.0

int main(void) {
  ListaMunicipios lista;
  if (!carregarMunicipios("RN", &lista)) return 1;

  Municipio *mos = &lista.itens[buscarIndice(&lista, MOSSORO)];
  Municipio *pdf = &lista.itens[buscarIndice(&lista, PAU_DOS_FERROS)];

  printf("Questao 3 - Municipios do RN a <= %.0f km de Mossoro E de Pau dos Ferros\n\n",
         RAIO_KM);
  printf("%-30s %13s %18s\n", "Municipio", "d(Mossoro)", "d(Pau dos Ferros)");

  int encontrados = 0;
  for (int i = 0; i < lista.quantidade; i++) {
    Municipio *m = &lista.itens[i];
    double dMos = haversine(mos->latitude, mos->longitude, m->latitude, m->longitude);
    double dPdf = haversine(pdf->latitude, pdf->longitude, m->latitude, m->longitude);
    if (dMos <= RAIO_KM && dPdf <= RAIO_KM) {
      printf("%-30s %10.2f km %15.2f km\n", m->nome, dMos, dPdf);
      encontrados++;
    }
  }
  printf("\nTotal: %d municipio(s).\n", encontrados);

  liberarLista(&lista);
  return 0;
}
