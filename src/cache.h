#ifndef CACHE_H
#define CACHE_H

#include "ibge_api.h"

/* Arquivo com as coordenadas ja consultadas: codigo;nome;uf;latitude;longitude */
#define CAMINHO_CACHE "data/municipios.csv"

/* Vetor dinamico de municipios. */
typedef struct {
  Municipio *itens;
  int quantidade;
} ListaMunicipios;

/*
 * Le o cache e guarda em `lista` os municipios das UFs indicadas em `ufs`
 * (ex.: "RN PB CE"). Se `ufs` for NULL, carrega todos.
 * Retorna a quantidade carregada (0 se o arquivo nao existir).
 */
int carregarMunicipios(const char *ufs, ListaMunicipios *lista);

/* Posicao do municipio com esse codigo na lista, ou -1 se nao existir. */
int buscarIndice(const ListaMunicipios *lista, int codigo);

void liberarLista(ListaMunicipios *lista);

#endif
