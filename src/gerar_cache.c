/*
 * Gera data/municipios.csv usando a biblioteca IBGE.
 *
 * Uso: build/gerar_cache            (todos os municipios do Brasil)
 *      build/gerar_cache 24 25 23   (so RN, PB e CE)
 *
 * Os dois primeiros digitos do codigo IBGE sao o codigo da UF (24 = RN).
 * Cada ibgeBuscarMunicipio leva ~1-3 s, entao o programa grava linha a linha
 * e, se for interrompido, pula na proxima vez os municipios que ja estao no CSV.
 */
#include <stdio.h>
#include <stdlib.h>

#include "cache.h"
#include "ibge_api.h"

/* Dados repassados ao callback de ibgeListarMunicipios. */
typedef struct {
  int *codigos;
  int quantidade;
} Codigos;

/* Chamado uma vez para cada municipio listado: guarda o codigo. */
static int guardarCodigo(int codigo, const char *nome, void *contexto) {
  (void)nome;
  Codigos *c = contexto;
  c->codigos = realloc(c->codigos, (c->quantidade + 1) * sizeof(int));
  c->codigos[c->quantidade++] = codigo;
  return 1; /* 1 = continuar listando */
}

/* Verifica se a UF do codigo foi pedida na linha de comando. */
static int ufPedida(int codigo, int argc, char *argv[]) {
  if (argc == 1) return 1; /* sem argumentos: Brasil inteiro */
  for (int i = 1; i < argc; i++)
    if (codigo / 100000 == atoi(argv[i])) return 1;
  return 0;
}

int main(int argc, char *argv[]) {
  Codigos lista = {NULL, 0};
  if (ibgeListarMunicipios(guardarCodigo, &lista) != IBGE_OK) {
    printf("Erro ao listar municipios.\n");
    return 1;
  }

  ListaMunicipios jaSalvos;
  carregarMunicipios(NULL, &jaSalvos); /* pode estar vazio na primeira vez */

  FILE *csv = fopen(CAMINHO_CACHE, "a"); /* "a" = acrescenta no final */
  if (!csv) {
    printf("Nao foi possivel abrir %s\n", CAMINHO_CACHE);
    return 1;
  }

  int novos = 0, falhas = 0;
  for (int i = 0; i < lista.quantidade; i++) {
    int codigo = lista.codigos[i];
    if (!ufPedida(codigo, argc, argv) || buscarIndice(&jaSalvos, codigo) >= 0) continue;

    Municipio m;
    IbgeStatus status = ibgeBuscarMunicipio(codigo, &m);
    if (status != IBGE_OK) {
      printf("Falha em %d: %s\n", codigo, ibgeStatusMensagem(status));
      falhas++;
      continue;
    }
    fprintf(csv, "%d;%s;%s;%.6f;%.6f\n", m.codigo, m.nome, m.uf, m.latitude, m.longitude);
    fflush(csv); /* grava agora, para nao perder se o programa cair */
    printf("%d %s/%s\n", m.codigo, m.nome, m.uf);
    novos++;
  }

  printf("\n%d municipio(s) gravado(s), %d falha(s).\n", novos, falhas);
  fclose(csv);
  free(lista.codigos);
  liberarLista(&jaSalvos);
  return 0;
}
