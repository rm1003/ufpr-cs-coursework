CC = g++
FLAGS = -O3 -march=native -flto -fopenmp
LDFLAGS =

RM=rm -f

EXEC=nQueens

all: $(EXEC)

$(EXEC):
	$(CC) $(FLAGS) $(EXEC).cpp -c -o $(EXEC).o
	$(CC) $(FLAGS) $(EXEC).o -o $(EXEC) $(LDFLAGS)

clean:
	$(RM) $(EXEC).o $(EXEC)
