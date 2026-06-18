CXX      = clang++
CXXFLAGS = -std=c++17 -O2 -march=native -Wall -Wextra

all: benchmark cache_fragment_benchmark mixed_type_cache_fragment_benchmark

benchmark: benchmark.cpp
	$(CXX) $(CXXFLAGS) -o benchmark benchmark.cpp

cache_fragment_benchmark: cache_fragment_benchmark.cpp
	$(CXX) $(CXXFLAGS) -o cache_fragment_benchmark cache_fragment_benchmark.cpp

mixed_type_cache_fragment_benchmark: mixed_type_cache_fragment_benchmark.cpp
	$(CXX) $(CXXFLAGS) -o mixed_type_cache_fragment_benchmark mixed_type_cache_fragment_benchmark.cpp

run: benchmark
	./benchmark

run-cache: cache_fragment_benchmark
	./cache_fragment_benchmark

run-mixed: mixed_type_cache_fragment_benchmark
	./mixed_type_cache_fragment_benchmark

clean:
	rm -f benchmark cache_fragment_benchmark mixed_type_cache_fragment_benchmark
	rm -f results.md cache_fragment_benchmark.md mixed_type_cache_fragment_benchmark.md
