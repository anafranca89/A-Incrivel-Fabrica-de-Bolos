CXXFLAGS = -std=c++17 -Wall -pthread

all: $(wildcard *.cpp) $(wildcard *.h)
	$(CXX) $(CXXFLAGS) *.cpp -o fabricaBolo
run:
	./fabricaBolo
clean:
	rm -f fabricaBolo
