CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
game:
	$(CXX) $(CXXFLAGS) src/*.cpp -o game
test:
	$(CXX) $(CXXFLAGS) src/Card.cpp src/Player.cpp src/Game.cpp tests/test_game.cpp -o test_game
	./test_game
clean:
	rm -f game test_game
.PHONY: game test clean
