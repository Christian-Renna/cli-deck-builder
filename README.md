# cli-deck-builder
Command-line deck-building game in C++ inspired by DC Deck-Building (class project)

## The Problem

theres not really an easy way to play DC deck building online and playing irl needs the whole setup + other people. so this is a simple terminal version of the main loop (shuffle, draw, buy cards) so you can play solo and mess around w different deck strategies

## How It Works

pick a superhero, shuffle your starting deck and draw cards to get power. use power to buy cards from the lineup, kick pile or supervillain stack. cards you buy go into your discard pile and get shuffled back into your deck when it runs out. the goal is to build a better deck and get as much VP as possible

![system diagram](docs/Untitled%20Diagram.drawio.png)

## roadmap

### MVP
- [x] starting deck: 7 punch, 3 vulnerability
- [x] shuffle deck, draw 5 card hand
- [x] play hand to get power
- [x] line up of 5 cards you can buy w power (refills when you buy)
- [x] discard pile reshuffles into deck when deck runs out
- [x] game ends after 30 turns, when lineup cant refill or all supervillains are defeated
- [x] score = total VP of all owned cards

### additional features (v2+)
- [x] supervillains / boss fights
- [x] kick pile
- [x] card effects (draw extra, destroy cards etc)
- [x] 5 superheroes w simplified abilities
- [x] deck stats (added on feature/deck-stats branch)
- [x] basic unit tests

### future plans
- [ ] 2 player hot seat
- [ ] basic AI opponent
- [ ] save/load
- [ ] more cards and effects
- [ ] attacks and defenses

## tech stack
- C++17
- just the standard library (vector, random, algorithm, fstream, iostream, sstream)
- g++ + makefile
- card data stored in a csv file (data/cards.csv), game state is just in memory
- git + github
- Ubuntu/WSL

## how to run

install the needed tools on Ubuntu

sudo apt update
sudo apt install git build-essential

clone the repo

git clone https://github.com/Christian-Renna/cli-deck-builder.git
cd cli-deck-builder

compile and run

make
./game

run tests

make test

## controls
- 1-5 = buy cards from lineup
- 6 = buy kick
- 7 = buy supervillain
- 8 = show deck stats
- 0 = end turn
- q = quit

## example input/output

entering 8 during the buying phase

```
Choice: 8

=== Deck Statistics ===
Deck: 5
Discard: 0
Hand: 0
Played: 5
Total cards: 10
Total VP: 0
```

result of a full game i played as the flash in 12 turns

```
Game over! Final VP: 40
Villains defeated: 6/6
```

unit tests passed before and after merging the deck stats branch

## folders
- src/ - code
- include/ - headers
- data/ - cards.csv
- tests/ - tests
- docs/ - eisenhower matrix + system diagram

## changes from original plan

ended up adding 6 supervillains, kicks, 5 superheroes and some basic card effects. also added deck stats on a seperate branch to see how your deck changes as you play.

card effects and superhero abilities are simplified. weaknesses exist but arent used yet, and theres no attacks or defenses.

## Demo

[Video walkthrough](https://youtu.be/ng2m8kEAgk8)
