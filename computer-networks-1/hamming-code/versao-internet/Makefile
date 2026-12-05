# Makefile para Projeto Hamming

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
TARGET = hamming
OBJS = main.o file.o hammingCode.o helper.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

main.o: main.c file.h hammingCode.h helper.h
	$(CC) $(CFLAGS) -c main.c

file.o: file.c file.h hammingCode.h
	$(CC) $(CFLAGS) -c file.c

hammingCode.o: hammingCode.c hammingCode.h helper.h
	$(CC) $(CFLAGS) -c hammingCode.c

helper.o: helper.c helper.h
	$(CC) $(CFLAGS) -c helper.c

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean