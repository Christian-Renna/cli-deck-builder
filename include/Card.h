#pragma once
#include <string>
#include <vector>

struct Card {
  std::string name, type;
  int cost, power, vp, draw;
  int destroy = 0;
};
std::vector<Card> loadCards(const std::string& path);

