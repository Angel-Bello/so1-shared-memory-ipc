
CC = gcc

CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g

INCLUDE = -Isrc/common

BIN = bin

all: $(BIN)/programa_a $(BIN)/programa_b $(BIN)/programa_c $(BIN)/limpiar_ipc

$(BIN):
	mkdir -p $(BIN)

$(BIN)/programa_a: src/programa_a.c src/common/ipc.h | $(BIN)
	$(CC) $(CFLAGS) $(INCLUDE) src/programa_a.c -o $@

$(BIN)/programa_b: src/programa_b.c src/common/ipc.h | $(BIN)
	$(CC) $(CFLAGS) $(INCLUDE) src/programa_b.c -o $@

$(BIN)/programa_c: src/programa_c.c src/common/ipc.h | $(BIN)
	$(CC) $(CFLAGS) $(INCLUDE) src/programa_c.c -o $@

$(BIN)/limpiar_ipc: src/limpiar_ipc.c src/common/ipc.h | $(BIN)
	$(CC) $(CFLAGS) $(INCLUDE) src/limpiar_ipc.c -o $@

clean:
	rm -f $(BIN)/programa_a $(BIN)/programa_b $(BIN)/programa_c $(BIN)/limpiar_ipc

.PHONY: all clean
