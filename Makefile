# Compilacao dos programas da atividade.
# Os executaveis vao para build/ e encontram lib/libibge.so via rpath.

CC      = gcc
CFLAGS  = -Wall -Wextra -Iinclude -Isrc
LDFLAGS = -Llib -Wl,-rpath,'$$ORIGIN/../lib'
LDLIBS  = -libge -lm
COMUM   = src/geo.c src/cache.c

.PHONY: all clean teste cache-nordeste cache-brasil

all: build/gerar_cache build/teste_geo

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

clean:
	rm -rf build
