// VISAC
#ifndef OPTIMISER_H
#define OPTIMISER_H

#include <vector>
#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>
#include "Card.h"

using namespace std;

enum SetType
{
    SingleSet = 0,
    PairSet = 1,
    TripSet = 2,
    StraightSet = 3,
    FlushSet = 4,
    FullHouseSet = 5,
    FourKindSet = 6,
    StraightFlushSet = 7
};

struct PlaySet
{
    SetType kind;
    int topRank;
    int topSuit;
    unsigned int bitMask;
    vector<int> indexList;
    int score;
};

struct RuleSet
{
    bool allowAStraight;
    bool allow2Straight;
    int suitOrder[4];
};

class BigTwoOptimiser
{
public:
    BigTwoOptimiser();

    vector<PlaySet> listAllSets(const vector<Card> &hand, const RuleSet &rules);
    vector<PlaySet> listPairs(const vector<Card> &hand, const RuleSet &rules);
    vector<PlaySet> listTrips(const vector<Card> &hand, const RuleSet &rules);
    vector<PlaySet> listFiveSets(const vector<Card> &hand, const RuleSet &rules);
    vector<PlaySet> solvePackDp(const vector<Card> &hand, const RuleSet &rules);
    static string setTypeToText(SetType t);
    static void printSetList(const vector<Card> &hand, const vector<PlaySet> &list);

private:
    // phase 1  enumerating our hand sets
    void addSingles(const vector<Card> &hand, vector<PlaySet> &outList);
    void addPairsTrips(const vector<Card> &hand, vector<PlaySet> &outList);
    void addStraights(const vector<Card> &hand, const RuleSet &rules, vector<PlaySet> &outList);
    void addFlushes(const vector<Card> &hand, vector<PlaySet> &outList);
    void addFullHouses(const vector<Card> &hand, vector<PlaySet> &outList);
    void addFourKinds(const vector<Card> &hand, vector<PlaySet> &outList);
    void retagStraightFlush(const vector<Card> &hand, vector<PlaySet> &inOut);

    // phase 2  scoring (mine doesnt work atm i think)
    int scoreFor(const PlaySet &ps) const;
};

#endif
