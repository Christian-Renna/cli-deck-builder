#include "Card.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

std::vector<Card> loadCards(const std::string& path) {
  std::ifstream file(path);
  if (!file) throw std::runtime_error("Cannot open " + path);
    std::vector<Card> cards;
    std::string line;
    std::getline(file, line);
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream row(line);
        std::string name, type, cost, power, vp, draw, count, destroy;
        std::getline(row, name, ','); std::getline(row, type, ',');
        std::getline(row, cost, ','); std::getline(row, power, ',');
        std::getline(row, vp, ','); std::getline(row, draw, ',');
        std::getline(row, count, ',');
        std::getline(row, destroy, ',');
        Card card{name, type, std::stoi(cost), std::stoi(power), std::stoi(vp), std::stoi(draw), destroy.empty() ? 0 : std::stoi(destroy)};
        for (int i = 0; i < std::stoi(count); ++i) cards.push_back(card);
    }
    if (cards.size() < 5) throw std::runtime_error("Need at least five main deck cards");
    return cards;
    }


