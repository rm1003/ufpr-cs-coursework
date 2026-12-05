CXX = g++
FLAGS = -O3 -march=native -flto -fopenmp
LDFLAGS = -lm

RM=rm -f

EXEC=aco_p

all: $(EXEC)

$(EXEC):
	$(CXX) $(FLAGS) $(EXEC).cpp -c -o $(EXEC).o
	$(CXX) $(FLAGS) $(EXEC).o -o $(EXEC)

clean:
	$(RM) $(EXEC).o $(EXEC)