CC = gcc
CFLAGS = -Wall -Iinclude
SRC = $(wildcard src/*.c)

visualizador: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o visualizador

clean:
	rm -f visualizador
