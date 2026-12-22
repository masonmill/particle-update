CXX = clang++
COMMON_FLAGS = -std=c++17 -Wall -Wextra -Wno-unused-parameter -g
TEST_FLAGS = $(COMMON_FLAGS) -O1 -fsanitize=address,undefined
BENCHMARK_FLAGS = $(COMMON_FLAGS) -O3

.PHONY: all test benchmark vectorize assembly clean

all: test benchmark

# Correctness tests, with checks for out-of-bounds access and undefined behavior
test: test_particles
	./test_particles

# Timing at -O3 against the 2 ms budget
benchmark: benchmark_particles
	./benchmark_particles

# Shows which loops in particles.cpp the compiler vectorized, and why it skipped others
vectorize:
	$(CXX) $(BENCHMARK_FLAGS) -Rpass=loop-vectorize -Rpass-missed=loop-vectorize -Rpass-analysis=loop-vectorize -c particles.cpp -o /dev/null

# Writes the generated assembly to particles.s
assembly:
	$(CXX) $(BENCHMARK_FLAGS) -g0 -S particles.cpp -o particles.s

test_particles: test_particles.cpp particles.cpp particles.h
	$(CXX) $(TEST_FLAGS) test_particles.cpp particles.cpp -o test_particles

benchmark_particles: benchmark_particles.cpp particles.cpp particles.h
	$(CXX) $(BENCHMARK_FLAGS) benchmark_particles.cpp particles.cpp -o benchmark_particles

clean:
	rm -rf test_particles benchmark_particles particles.s *.dSYM
