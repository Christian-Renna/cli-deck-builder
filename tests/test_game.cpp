#include "Player.h"
#include <cassert>
#include <iostream>
int main() {
    Player player(42);
    assert(player.score() == 0);
    player.startTurn(); int first = player.playHand(); player.endTurn();
    player.startTurn(); int second = player.playHand(); player.endTurn();
    assert(first + second == 7);
    player.startTurn(); assert(player.playHand() >= 2); player.endTurn();
    player.gain({"Kick", "Super Power", 3, 2, 1, 0});
    player.gain({"Weakness", "Weakness", 0, 0, -1, 0});
    assert(player.score() == 0);
    assert(loadCards("data/cards.csv").size() == 39);
    std::cout << "Tests passed\n";
}
