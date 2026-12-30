CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic

gestion_parc: *.cpp *.h
	$(CXX) $(CXXFLAGS) *.cpp -o gestion_parc

clean:
	rm -f gestion_parc
