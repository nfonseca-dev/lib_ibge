/* Confere o Haversine com o exemplo do enunciado: Natal x Pau dos Ferros. */
#include <math.h>
#include <stdio.h>

#include "geo.h"

int main(void) {
  double d = haversine(-5.801900, -35.222700, -6.102950, -38.158300);
  double esperado = 326.38;
  int ok = fabs(d - esperado) < 0.005;
  printf("Natal x Pau dos Ferros: %.2f km (esperado %.2f) -> %s\n", d, esperado,
         ok ? "OK" : "FALHOU");
  /* Distancia de um ponto para ele mesmo deve ser zero. */
  double zero = haversine(-6.1, -38.1, -6.1, -38.1);
  printf("Mesmo ponto: %.6f km -> %s\n", zero, zero == 0.0 ? "OK" : "FALHOU");
  return (ok && zero == 0.0) ? 0 : 1;
}
