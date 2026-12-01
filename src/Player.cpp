#include "Player.h"
#include <algorithm>
#include <iostream>
Player::Player(unsigned seed) : rng(seed) { //creates player w staring hand and starting deck
    for (int i = 0; i < 7; ++i) deck.push_back({"Punch", "Starter", 0, 1, 0, 0});
    for (int i = 0; i < 3; ++i) deck.push_back({"Vulnerability", "Starter", 0, 0, 0, 0});
    std::shuffle(deck.begin(), deck.end(), rng);
}
bool Player::drawOne() { //impements draw feture
    if (deck.empty()) {
        deck.swap(discard);
        std::shuffle(deck.begin(), deck.end(), rng);
    }
    if (deck.empty()) return false;
    hand.push_back(deck.back()); deck.pop_back();
    return true;
}
void Player::startTurn() { for (int i = 0; i < 5; ++i) drawOne(); }
int Player::playHand() { return playHand(false); }
int Player::playHand(bool interactive) {
    int power = 0;
    while (!hand.empty()) {
        Card card = hand.back(); hand.pop_back();
        played.push_back(card);
        power += card.power;
        std::cout << card.name << " (+" << card.power << " power)\n";
        for (int i = 0; i < card.draw; ++i) drawOne();
        if (interactive && card.destroy) destroyCard();
    }
    return power;
}
void Player::gain(Card card) { discard.push_back(card); }
void Player::endTurn() {
    discard.insert(discard.end(), hand.begin(), hand.end()); hand.clear();
    discard.insert(discard.end(), played.begin(), played.end()); played.clear();
}
int Player::score() const {
    int total = 0;
    for (const auto* pile : {&deck, &discard, &hand, &played})
        for (const Card& card : *pile) total += card.vp;
    return total;
}
bool Player::destroyCard() {
    if (hand.empty() && discard.empty()) return false; //only destoyes cards in hand or discard pile
    std::cout << "Destroy a card (0 to skip):\n";
    size_t n = 0;
    for (const auto* pile : {&hand, &discard})
        for (const Card& card : *pile) std::cout << ++n << ") " << card.name << '\n'; //displayes all cards you can destoy
    std::string input;
    if (!std::getline(std::cin, input)) return false; //picks card
    size_t choice;
    try { size_t used; choice = std::stoul(input, &used); if (used != input.size()) return false; }
    catch (const std::exception&) { return false; }
    if (choice == 0 || choice > n) return false;
    auto& pile = choice <= hand.size() ? hand : discard; // chooses which pile
    size_t index = choice <= hand.size() ? choice - 1 : choice - hand.size() - 1; // gets chosen card index
    std::cout << "Destroyed " << pile[index].name << '\n';
    pile.erase(pile.begin() + index); //poof gane
    return true;
}
void Player::showStats() const {
    std::cout << "\n=== Deck Statistics ===\n";
    std::cout << "Deck: " << deck.size() << '\n';
    std::cout << "Discard: " << discard.size() << '\n';
    std::cout << "Hand: " << hand.size() << '\n';
    std::cout << "Played: " << played.size() << '\n';
    std::cout << "Total cards: " << deck.size() + discard.size() + hand.size() + played.size() << '\n';
    std::cout << "Total VP: " << score() << '\n';
}
