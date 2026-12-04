# Compilacao dos programas da atividade.
# Os executaveis vao para build/ e encontram lib/libibge.so via rpath.

CC      = gcc
CFLAGS  = -Wall -Wextra -Iinclude -Isrc
LDFLAGS = -Llib -Wl,-rpath,'$$ORIGIN/../lib'
LDLIBS  = -libge -lm
COMUM   = src/geo.c src/cache.c src/grafo.c

QUESTOES = q1 q2 q3 q5 q6 q7 q8

.PHONY: all clean teste cache-nordeste cache-brasil questoes $(QUESTOES)

all: $(addprefix build/,$(QUESTOES) gerar_cache teste_geo)

build/%: src/%.c $(COMUM) src/*.h
	mkdir -p build saida
	$(CC) $(CFLAGS) $< $(COMUM) $(LDFLAGS) $(LDLIBS) -o $@

build/teste_geo: tests/teste_geo.c $(COMUM)
	mkdir -p build
	$(CC) $(CFLAGS) $< $(COMUM) $(LDFLAGS) $(LDLIBS) -o $@

# Confere o Haversine com o exemplo do enunciado (Natal x Pau dos Ferros).
teste: build/teste_geo
	./build/teste_geo

# Cache so com RN (24), PB (25) e CE (23).
cache-nordeste: build/gerar_cache
	./build/gerar_cache 24 25 23

# Cache com todos os municipios (necessario para a questao 7).
cache-brasil: build/gerar_cache
	./build/gerar_cache

# make q1, make q2, ... compilam e executam a questao.
$(QUESTOES): %: build/%
	./build/$@

questoes: $(QUESTOES)

clean:
	rm -rf build
