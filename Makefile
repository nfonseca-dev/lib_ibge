# Compilacao da atividade.
# Os executaveis vao para build/ e encontram lib/libibge.so via rpath.

CC      = gcc
CFLAGS  = -Wall -Wextra -Iinclude -Isrc
LDFLAGS = -Llib -Wl,-rpath,'$$ORIGIN/../lib'
LDLIBS  = -libge -lm

QUESTOES = q1 q2 q3 q5 q6 q7 q8

.PHONY: all run clean teste cache-nordeste cache-brasil $(QUESTOES)

all: build/main build/gerar_cache build/teste_geo

# Programa principal: todos os algoritmos estao em main.c.
build/main: main.c
	mkdir -p build saida
	$(CC) $(CFLAGS) main.c $(LDFLAGS) $(LDLIBS) -o $@

# Ferramenta que gera data/municipios.csv consultando a API.
build/gerar_cache: src/gerar_cache.c src/cache.c
	mkdir -p build
	$(CC) $(CFLAGS) $^ $(LDFLAGS) $(LDLIBS) -o $@

build/teste_geo: tests/teste_geo.c src/geo.c
	mkdir -p build
	$(CC) $(CFLAGS) $^ $(LDFLAGS) $(LDLIBS) -o $@

# Confere o Haversine com o exemplo do enunciado (Natal x Pau dos Ferros).
teste: build/teste_geo
	./build/teste_geo

# Executa todas as questoes.
run: build/main
	./build/main

# make q1, make q6, ... executam so aquela questao.
$(QUESTOES): build/main
	./build/main $(subst q,,$@)

# Cache so com RN (24), PB (25) e CE (23).
cache-nordeste: build/gerar_cache
	./build/gerar_cache 24 25 23

# Cache com todos os municipios (necessario para a questao 7).
cache-brasil: build/gerar_cache
	./build/gerar_cache

clean:
	rm -rf build
