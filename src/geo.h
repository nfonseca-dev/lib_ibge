#ifndef GEO_H
#define GEO_H

/* Raio medio da Terra usado pela atividade, em quilometros. */
#define RAIO_TERRA_KM 6371.0

/* Converte um angulo de graus para radianos. */
double grausParaRadianos(double graus);

/*
 * Distancia de grande circulo (formula de Haversine), em km, entre dois pontos
 * dados em graus. Nao e a distancia por rodovias.
 */
double haversine(double lat1, double lon1, double lat2, double lon2);

#endif
