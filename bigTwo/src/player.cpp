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

int Player::countPairs()
{
    sortHand();
    int pairs = 0;
    int count = 1;

    for (size_t i = 1; i <= hand.size(); ++i)
    {
        if (i < hand.size() && hand[i].getDigit() == hand[i - 1].getDigit())
        {
            count++;
        }
        else
        {
            pairs += (count * (count - 1)) / 2;
            count = 1;
        }
    }

    return pairs;
}

int Player::countTriples()
{
    sortHand();
    int triples = 0;
    int count = 1;

    for (size_t i = 1; i <= hand.size(); ++i)
    {
        if (i < hand.size() && hand[i].getDigit() == hand[i - 1].getDigit())
        {
            count++;
        }
        else
        {
            // number of 3-card combinations from this rank
            triples += (count * (count - 1) * (count - 2)) / 6;
            count = 1;
        }
    }

    return triples;
}

int Player::countFlushes()
{
    int suitCount[4] = {0, 0, 0, 0}; // index 0=♣, 1=♦, 2=♥, 3=♠

    for (size_t i = 0; i < hand.size(); ++i)
    {
        int s = hand[i].getSuit();
        suitCount[s]++;
    }

    int flushes = 0;

    for (int i = 0; i < 4; ++i)
    {
        int c = suitCount[i];
        if (c >= 5)
            flushes += (c * (c - 1) * (c - 2) * (c - 3) * (c - 4)) / 120; // C(c,5)
    }

    return flushes;
}

int Player::countStraights()
{
    sortHand(); // sort by rank

    // Step 1: make arrays for rank counts
    int rankCount[13] = {0}; // 13 possible ranks (3,4,5,...,K,A,2)

    // count how many of each rank you have
    for (int i = 0; i < hand.size(); i++)
    {
        int r = hand[i].getDigit();
        if (r == 12)
            continue; // skip 2s (Big Two rule)
        rankCount[r]++;
    }

    int straights = 0;

    // Step 2: check all possible 5-card runs
    for (int start = 0; start <= 8; start++)
    {
        bool valid = true;
        int product = 1;

        for (int j = 0; j < 5; j++)
        {
            if (rankCount[start + j] == 0)
            {
                valid = false;
                break;
            }
            product *= rankCount[start + j];
        }

        if (valid)
        {
            straights += product;
        }
    }

    return straights;
}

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