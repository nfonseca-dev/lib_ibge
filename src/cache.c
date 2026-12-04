#include "cache.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int carregarMunicipios(const char *ufs, ListaMunicipios *lista) {
  lista->itens = NULL;
  lista->quantidade = 0;

  FILE *arquivo = fopen(CAMINHO_CACHE, "r");
  if (!arquivo) {
    fprintf(stderr, "Cache %s nao encontrado. Rode: make cache-brasil\n", CAMINHO_CACHE);
    return 0;
  }

  int capacidade = 0;
  Municipio m;
  memset(&m, 0, sizeof(m));
  /* %[^;] le tudo ate o proximo ';' (o nome pode ter espacos). */
  while (fscanf(arquivo, "%d;%99[^;];%2[^;];%lf;%lf\n", &m.codigo, m.nome, m.uf,
                &m.latitude, &m.longitude) == 5) {
    if (ufs != NULL && strstr(ufs, m.uf) == NULL) continue; /* UF fora do filtro */

    if (lista->quantidade == capacidade) { /* vetor cheio: dobra o tamanho */
      capacidade = capacidade ? capacidade * 2 : 256;
      lista->itens = realloc(lista->itens, capacidade * sizeof(Municipio));
      if (!lista->itens) {
        fprintf(stderr, "Sem memoria.\n");
        exit(1);
      }
    }
    lista->itens[lista->quantidade++] = m;
  }
  fclose(arquivo);
  return lista->quantidade;
}

int buscarIndice(const ListaMunicipios *lista, int codigo) {
  for (int i = 0; i < lista->quantidade; i++)
    if (lista->itens[i].codigo == codigo) return i;
  return -1;
}

void liberarLista(ListaMunicipios *lista) {
  free(lista->itens);
  lista->itens = NULL;
  lista->quantidade = 0;
}
