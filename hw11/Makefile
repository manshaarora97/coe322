CXX = g++
CXXOPTS = .
CXXFLAGS = -std=c++17 -O2 -I$(CXXOPTS)

all: walk_vec walk_array

walk_vec: walk_vec.cpp
	$(CXX) $(CXXFLAGS) walk_vec.cpp -o walk_vec

walk_array: walk_array.cpp
	$(CXX) $(CXXFLAGS) walk_array.cpp -o walk_array

clean:
	rm -f walk_vec walk_array
