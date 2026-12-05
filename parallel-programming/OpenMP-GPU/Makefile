.PHONY = all clean bin opemmp

CXX = g++
FLAG = -Wall -O3 -march=native
#OFLAG = -ffast-math -fivopts -fopt-info-vec -fopt-info-vec-missed
CUDAFLAG = -fno-lto -fopenmp -fstack-protector
all : ssp

clean:
	rm -rf ssp mpi_ssp

ssp: ssp.cpp
	$(CXX) $(OFLAG) $(CUDAFLAG) $(FLAG) ssp.cpp -o ssp

cpu: mpi_ssp.cpp
	$(CXX) $(OFLAG) $(CUDAFLAG) $(FLAG) mpi_ssp.cpp -o mpi_ssp