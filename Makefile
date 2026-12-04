# Compilacao dos programas da atividade.
# Os executaveis vao para build/ e encontram lib/libibge.so via rpath.

CC      = gcc
CFLAGS  = -Wall -Wextra -Iinclude -Isrc
LDFLAGS = -Llib -Wl,-rpath,'$$ORIGIN/../lib'
LDLIBS  = -libge -lm
COMUM   = src/geo.c

.PHONY: all clean teste

all: build/teste_geo

build/teste_geo: tests/teste_geo.c $(COMUM)
	mkdir -p build
	$(CC) $(CFLAGS) $< $(COMUM) $(LDFLAGS) $(LDLIBS) -o $@

# Confere o Haversine com o exemplo do enunciado (Natal x Pau dos Ferros).
teste: build/teste_geo
	./build/teste_geo

clean:
	rm -rf build
