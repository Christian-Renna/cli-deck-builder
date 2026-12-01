#pragma once
#include "Card.h"
#include <random>
class Player {
    std::vector<Card> deck, discard, hand, played;
    std::mt19937 rng;
public:
    explicit Player(unsigned seed = std::random_device{}());
    bool drawOne();
    void startTurn();
    int playHand();
    void gain(Card card);
    bool destroyCard();
    int playHand(bool interactive);
    void endTurn();
    int score() const;
    void showStats() const;
};



