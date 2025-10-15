#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>

#include "Player.h"
#include "Card.h"

Player::Player()
{
    numPairs = 0;
    numTriples = 0;
    numFlushes = 0;
    numStraights = 0;
}

Player::Player(std::vector<Card> &initialHand)
{
    hand = initialHand;
    numPairs = 0;
    numTriples = 0;
    numFlushes = 0;
    numStraights = 0;
}

// sort hand helper
bool sortHelper(Card &a, Card &b)
{
    return a.isLessThan(b);
}

void Player::sortHand() { sort(hand.begin(), hand.end(), sortHelper); }

void Player::analyseHand() {}

void Player::clearHand() {}

// counters

int Player::countPairs() { return 0; }

int Player::countTriples() { return 0; }

int Player::countFlushes() { return 0; }

int Player::countStraights() { return 0; }

// output/display

void Player::printHand()
{
    for (Card &card : hand)
    {
        std::cout << card.cardToString() << " ";
    }
    std::cout << std::endl;
}

void Player::printSummary() {}

// accsess

const std::vector<Card> &Player::getHand() { return hand; }

int Player::getNumPairs() { return numPairs; }

int Player::getNumTriples() { return numTriples; }

int Player::getNumFlushes() { return numFlushes; }

int Player::getNumStraights() { return numStraights; }