#include "Game.h"
#include <algorithm>
#include <iostream>
#include <sstream>
Game::Game() : mainDeck(loadCards("data/cards.csv")) { //this is constutor for the game and makes the main deck, kick and weakness stack, and villan stack ,and lineup
    std::mt19937 rng(std::random_device{}());
    std::shuffle(mainDeck.begin(), mainDeck.end(), rng);
    refill();
    kicks.assign(16, {"Kick", "Super Power", 3, 2, 1, 0});
    weaknesses.assign(20, {"Weakness", "Weakness", 0, 0, -1, 0});
    villains = {{"Darkseid", "Super-Villain", 11, 5, 6, 0},{"Brainiac", "Super-Villain", 11, 5, 6, 0},{"Lex Luthor", "Super-Villain", 10, 4, 5, 0},{"The Joker", "Super-Villain", 10, 4, 5, 0},{"Black Manta", "Super-Villain", 8, 3, 4, 0},{"Ra's al Ghul", "Super-Villain", 8, 3, 4, 0}};
}
bool Game::refill() { //this refils the lineup
    while (lineup.size() < 5 && !mainDeck.empty()) {
        lineup.push_back(mainDeck.back()); mainDeck.pop_back();
    }
    return lineup.size() == 5;
}
void Game::run() {
    const std::vector<std::string> heroes = {"Batman", "Superman", "Wonder Woman", "The Flash", "Aquaman"};
    std::cout << "Choose your hero:\n";
    for (size_t i = 0; i < heroes.size(); ++i) std::cout << i + 1 << ") " << heroes[i] << '\n'; // print heroes
    std::string selection;
    if (!std::getline(std::cin, selection)) return; // check input
    int hero = 0; // default batman
    if (selection.size() == 1 && selection[0] >= '1' && selection[0] <= '5') hero = selection[0] - '1'; // get hero index
    std::cout << "Playing as " << heroes[hero] << " (simplified hero ability)\n";
    int heroBonus = 0; // extra power
    bool finished = false; // game status
    for (int turn = 1; turn <= 30 && !finished; ++turn) { // max 30 turns
        std::cout << "\n=== TURN " << turn << " ===\n";
        player.startTurn(); // draw hand
        heroBonus = 0; // reset bonus
        if (hero == 0 || hero == 1) heroBonus = 1; // batman and superman +1 power
        if (hero == 2 && turn % 2 == 0) player.drawOne(); // wonder woman draws on even turns
        if (hero == 3) player.drawOne(); // flash draws extra card
        if (hero == 4 && turn % 2 == 0) heroBonus = 2; // aquaman +2 on even turns
        int power = player.playHand(true) + heroBonus; // get total power
        while (!finished) { // buying loop
            std::cout << "\nPower: " << power << " | VP: " << player.score() << '\n'; // display power and vp
            for (size_t i = 0; i < lineup.size(); ++i) { // go through lineup
                const Card& c = lineup[i]; // reference card
                std::cout << i + 1 << ") " << c.name << " [cost " << c.cost << ", power " << c.power << ", draw " << c.draw << ", destroy " << c.destroy << "]\n"; // print card stats
            }
            if (!kicks.empty()) std::cout << "6) Kick [cost 3] (" << kicks.size() << " left)\n"; // display kicks
            if (!villains.empty()) std::cout << "7) " << villains.back().name << " [cost " << villains.back().cost << "]\n"; // display top villain
            std::cout << "8) Deck statistics\n";
            std::cout << "0) End turn | q) Quit\nChoice: ";
            std::string input;
            if (!std::getline(std::cin, input) || input == "q") { finished = true; break; } // quit game
            std::istringstream parser(input); // parse user input
            int choice; char extra;
            if (!(parser >> choice) || parser >> extra) { std::cout << "Invalid choice.\n"; continue; } // check valid integer
            if (choice == 0) break; // end turn
            if (choice == 8) {
                player.showStats();
                continue; // return to buying menu
            }
            Card card;
            if (choice >= 1 && choice <= static_cast<int>(lineup.size())) card = lineup[choice - 1]; // buy lineup card
            else if (choice == 6 && !kicks.empty()) card = kicks.back(); // buy kick
            else if (choice == 7 && !villains.empty()) card = villains.back(); // buy villain
            else { std::cout << "Invalid choice.\n"; continue; } // invalid card choice
            if (power < card.cost) { std::cout << "Not enough power.\n"; continue; } // check enough power
            power -= card.cost; // subtract cost
            player.gain(card); // add to discard
            std::cout << "Gained " << card.name << '\n';
            if (choice == 6) kicks.pop_back(); // remove kick
            else if (choice == 7) { villains.pop_back(); if (villains.empty()) finished = true; } // remove villain and check ending
            else { lineup.erase(lineup.begin() + choice - 1); if (!refill()) finished = true; } // remove card and refill lineup
        }
        player.endTurn(); // discard and end turn
    }
    std::cout << "\nGame over! Final VP: " << player.score() << "\nVillains defeated: " << 6 - villains.size() << "/6\n"; // final score
}




