.PHONY = all clean bin opemmp
CXX = g++
FLAG = -std=c++17 -Wall -O3 -march=native -flto -FOMPT

all : bin

bin : ssp

clean:
	rm -rf *_ssp

ssp: s_ssp.cpp
	$(CXX) $(FLAG) s_ssp.cpp -o s_ssp

openmp: p_ssp.cpp
	$(CXX) $(FLAG) -fopenmp p_ssp.cpp -o p_ssp
