CXX = g++
CXXFLAGS = -std=c++17 -O3 -Wall -Wextra

code: main.cpp src.hpp
	$(CXX) $(CXXFLAGS) -o code main.cpp

clean:
	rm -f code *.out

.PHONY: clean
