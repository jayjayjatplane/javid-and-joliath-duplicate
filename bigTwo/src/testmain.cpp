// VISAC
#include <vector>
#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>
#include <random>
#include <ctime>
#include "../include/Card.h"
#include "../include/Player.h"
#include "../include/Optimiser.h"

using namespace std;

// phase 1: make deck, shuffle, deal and show my hand

vector<Card> createDeck()
{
    vector<Card> deck;
    for (int rankVal = 3; rankVal <= 15; rankVal++)
    {
        for (int suitVal = 0; suitVal < 4; suitVal++)
        {
            Card c(rankVal, suitVal);
            deck.push_back(c);
        }
    }
    return deck;
}

void shuffleDeck(vector<Card> &deck)
{
    unsigned int seedVal = (unsigned int)time(0);
    mt19937 randGen(seedVal);
    shuffle(deck.begin(), deck.end(), randGen);
}

vector<vector<Card>> dealHands(vector<Card> &deck)
{
    vector<vector<Card>> hands(4);
    for (int cardPos = 0; cardPos < 52; cardPos++)
    {
        hands[cardPos % 4].push_back(deck[cardPos]);
    }
    return hands;
}

int main()
{
    vector<Card> deck = createDeck();
    shuffleDeck(deck);
    vector<vector<Card>> hands = dealHands(deck);

    Player me(hands[0]);
    me.sortHand();
    me.printHand();

    // phase 2: enumerate simple lists then run dp pack

    BigTwoOptimiser opt;

    RuleSet rules;
    rules.allowAStraight = true;
    rules.allow2Straight = false;
    rules.suitOrder[0] = 1;
    rules.suitOrder[1] = 0;
    rules.suitOrder[2] = 2;
    rules.suitOrder[3] = 3;

    const vector<Card> &myHand = me.getHand();

    vector<PlaySet> pairList = opt.listPairs(myHand, rules);
    vector<PlaySet> tripList = opt.listTrips(myHand, rules);
    vector<PlaySet> fiveList = opt.listFiveSets(myHand, rules);

    cout << "pairs!" << endl;
    BigTwoOptimiser::printSetList(myHand, pairList);
    cout << "tripel!" << endl;
    BigTwoOptimiser::printSetList(myHand, tripList);
    cout << "five card combos" << endl;
    BigTwoOptimiser::printSetList(myHand, fiveList);

    vector<PlaySet> bestPack = opt.solvePackDp(myHand, rules);
    cout << "dp best hand" << endl;
    BigTwoOptimiser::printSetList(myHand, bestPack);

    return 0;
}
