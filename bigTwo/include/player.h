#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>

#include "Card.h"

class Player
{
private:
    std::vector<Card> hand;

    int numPairs;
    int numTriples;
    int numFlushes;
    int numStraights;

    // helper data structures
    std::map<int, int> rankCount;  // e.g. 3:2 means two 3s
    std::map<char, int> suitCount; // e.g. 'H':5 means 5 hearts

public:
    Player();
    Player(std::vector<Card> &initialHand);

    // --- Core functionality ---
    void sortHand();    // sort cards by rank/suit
    void analyseHand(); // fill in rank/suit counts and find combos
    void clearHand();   // reset for reuse

    // counts
    int countPairs();
    int countTriples();
    int countFlushes();
    int countStraights();

    // output/display
    void printHand();
    void printSummary();

    // access
    const std::vector<Card> &getHand();
    int getNumPairs();
    int getNumTriples();
    int getNumFlushes();
    int getNumStraights();
};

#endif
