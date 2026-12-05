CC = gcc
CFLAGS = -Wall -Wextra -g -std=c99 -lrt
SRC = ppos_core.c pingpong-preempcao.c queue.c
SRC_S = ppos_core.c pingpong-preempcao-stress.c queue.c
OBJ = $(SRC:.c=.o)
EXEC = ppos

all: $(EXEC)

debug:
	$(CC) $(CFLAGS) -DDEBUG -o $(EXEC) $(SRC)

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXEC)

stress:
	$(CC) $(CFLAGS) -DDEBUG -o $(EXEC) $(SRC_S)