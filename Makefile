CC = gcc
CFLAGS = -Wall -Iinclude
SRC = $(wildcard src/*.c)
SRC_SIN_MAIN = $(filter-out src/main.c, $(SRC))

visualizador: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o visualizador

pruebas: tests/pruebas.c $(SRC_SIN_MAIN)
	$(CC) $(CFLAGS) tests/pruebas.c $(SRC_SIN_MAIN) -o pruebas
	./pruebas > pruebas.log
	@if grep -q "FALLA\|fallas" pruebas.log; then echo "HAY FALLAS (ver pruebas.log)"; exit 1; else echo "TODAS LAS PRUEBAS OK (detalle en pruebas.log)"; fi

clean:
	rm -f visualizador pruebas pruebas.log
