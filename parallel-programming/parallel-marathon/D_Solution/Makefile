FLAGS= -O3 -flto -fopenmp
CC=gcc

all: cyclic_reduction

cyclic_reduction: cyclic_reduction.c
	$(CC) $(FLAGS) cyclic_reduction.c -o cyclic_reduction -lm

clean:
	rm cyclic_reduction
