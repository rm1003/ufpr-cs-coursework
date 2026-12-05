CC = gcc
CFLAGS = -Wall -Wextra -g -std=c99 -lrt
SRC = ppos_core.c pingpong-contab.c queue.c
SRC_P = ppos_core.c pingpong-contab-prio.c queue.c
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

prio:
	$(CC) $(CFLAGS) -DDEBUG -o $(EXEC) $(SRC_P)