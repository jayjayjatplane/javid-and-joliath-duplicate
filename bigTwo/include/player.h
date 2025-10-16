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

public:
    Player();
    Player(std::vector<Card> &initialHand);

    // --- Core functionality ---
    void sortHand();
    void analyseHand(); // fill in rank/suit counts and find combos
    void clearHand();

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
