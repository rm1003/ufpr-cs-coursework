CFLAGS = -g -Wall -Wextra 
CC = gcc

all: testa_fila testa_pilha

testa_fila: testa_fila.o fila.o
	$(CC) $(CFLAGS) -o testa_fila testa_fila.o fila.o

testa_pilha: testa_pilha.o pilha.o
	$(CC) $(CFLAGS) -o testa_pilha testa_pilha.o pilha.o

testa_fila.o: testa_fila.c
	$(CC) $(CFLAGS) -c testa_fila.c

testa_pilha.o: testa_pilha.c
	$(CC) $(CFLAGS) -c testa_pilha.c

fila.o: fila.c
	$(CC) $(CFLAGS) -c fila.c

pilha.o: pilha.c
	$(CC) $(CFLAGS) -c pilha.c

clean:
	rm -f *.o testa_fila testa_pilha
