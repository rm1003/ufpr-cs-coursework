FLAGS= -O3 -march=native -flto -fopenmp
EXEC=rtm
CC=gcc
all: $(EXEC)

$(EXEC): $(EXEC).c
	$(CC) $(FLAGS) $(EXEC).c -c -o $(EXEC).o -lm
	$(CC) $(FLAGS) $(EXEC).o -o $(EXEC) -lm

clean:
	rm -f *.o $(EXEC)
