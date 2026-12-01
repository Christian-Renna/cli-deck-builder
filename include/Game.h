#pragma once
#include "Player.h"
class Game {
  Player player;
  std::vector<Card> mainDeck, lineup, villains, kicks, weaknesses;
  bool refill();
public:
  Game();
  void run();
};
