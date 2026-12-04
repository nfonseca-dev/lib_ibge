/* Questao 1: distancia entre Pau dos Ferros e Mossoro (consulta direta a API). */
#include <stdio.h>

#include "geo.h"
#include "ibge_api.h"

#define PAU_DOS_FERROS 2409407
#define MOSSORO 2408003

int main(void) {
  Municipio a, b;
  if (ibgeBuscarMunicipio(PAU_DOS_FERROS, &a) != IBGE_OK ||
      ibgeBuscarMunicipio(MOSSORO, &b) != IBGE_OK) {
    printf("Erro ao consultar a API do IBGE.\n");
    return 1;
  }

  printf("Questao 1 - Distancia entre duas cidades\n\n");
  printf("%-16s codigo %d  latitude %10.6f  longitude %10.6f\n", a.nome, a.codigo,
         a.latitude, a.longitude);
  printf("%-16s codigo %d  latitude %10.6f  longitude %10.6f\n", b.nome, b.codigo,
         b.latitude, b.longitude);

  double d = haversine(a.latitude, a.longitude, b.latitude, b.longitude);
  printf("\nDistancia: %.2f km\n", d);
  printf("\nEsta e a distancia de grande circulo (linha reta sobre a superficie da\n"
         "Terra, formula de Haversine com R = 6371 km). Nao e a distancia por\n"
         "rodovias, que costuma ser maior porque as estradas fazem curvas.\n");
  return 0;
}
