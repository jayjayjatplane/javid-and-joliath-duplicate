// VISAC
#include <vector>
#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>
#include "../include/Optimiser.h"
#include "../include/Card.h"

using namespace std;

// phase 1: enumerate all possible sets from a hand

BigTwoOptimiser::BigTwoOptimiser() {}

void BigTwoOptimiser::addSingles(const vector<Card> &hand, vector<PlaySet> &outList)
{
    for (int cardPos = 0; cardPos < (int)hand.size(); cardPos++)
    {
        PlaySet ps;
        ps.kind = SingleSet;
        ps.topRank = hand[cardPos].getDigit();
        ps.topSuit = hand[cardPos].getSuit();
        ps.bitMask = (1u << cardPos);
        ps.indexList = {cardPos};
        ps.score = scoreFor(ps);
        outList.push_back(ps);
    }
}

void BigTwoOptimiser::addPairsTrips(const vector<Card> &hand, vector<PlaySet> &outList)
{
    vector<pair<int, int>> byRank;
    for (int cardPos = 0; cardPos < (int)hand.size(); cardPos++)
    {
        byRank.push_back({hand[cardPos].getDigit(), cardPos});
    }
    sort(byRank.begin(), byRank.end());

    int startPos = 0;
    while (startPos < (int)byRank.size())
    {
        int endPos = startPos;
        while (endPos < (int)byRank.size() && byRank[endPos].first == byRank[startPos].first)
        {
            endPos++;
        }
        int countRank = endPos - startPos;

        if (countRank >= 2)
        {
            for (int aPos = startPos; aPos < endPos; aPos++)
            {
                for (int bPos = aPos + 1; bPos < endPos; bPos++)
                {
                    int iA = byRank[aPos].second;
                    int iB = byRank[bPos].second;
                    PlaySet pairPs;
                    pairPs.kind = PairSet;
                    pairPs.topRank = byRank[bPos].first;
                    pairPs.topSuit = max(hand[iA].getSuit(), hand[iB].getSuit());
                    pairPs.bitMask = (1u << iA) | (1u << iB);
                    pairPs.indexList = {iA, iB};
                    pairPs.score = scoreFor(pairPs);
                    outList.push_back(pairPs);
                }
            }
        }
        if (countRank >= 3)
        {
            for (int aPos = startPos; aPos < endPos; aPos++)
            {
                for (int bPos = aPos + 1; bPos < endPos; bPos++)
                {
                    for (int cPos = bPos + 1; cPos < endPos; cPos++)
                    {
                        int iA = byRank[aPos].second;
                        int iB = byRank[bPos].second;
                        int iC = byRank[cPos].second;
                        PlaySet tripPs;
                        tripPs.kind = TripSet;
                        tripPs.topRank = byRank[cPos].first;
                        tripPs.topSuit = max(hand[iA].getSuit(), max(hand[iB].getSuit(), hand[iC].getSuit()));
                        tripPs.bitMask = (1u << iA) | (1u << iB) | (1u << iC);
                        tripPs.indexList = {iA, iB, iC};
                        tripPs.score = scoreFor(tripPs);
                        outList.push_back(tripPs);
                    }
                }
            }
        }
        startPos = endPos;
    }
}

void BigTwoOptimiser::addStraights(const vector<Card> &hand, const RuleSet &rules, vector<PlaySet> &outList)
{
    vector<pair<int, int>> rankIndex;
    for (int cardPos = 0; cardPos < (int)hand.size(); cardPos++)
    {
        rankIndex.push_back({hand[cardPos].getDigit(), cardPos});
    }
    sort(rankIndex.begin(), rankIndex.end());

    vector<int> uniqRank;
    vector<vector<int>> rankToPos(20);
    for (int pos = 0; pos < (int)rankIndex.size(); pos++)
    {
        int rankVal = rankIndex[pos].first;
        int handPos = rankIndex[pos].second;
        if (uniqRank.empty() || uniqRank.back() != rankVal)
        {
            uniqRank.push_back(rankVal);
        }
        rankToPos[rankVal].push_back(handPos);
    }

    for (int startPos = 0; startPos < (int)uniqRank.size(); startPos++)
    {
        for (int runLen = 5; runLen <= 13; runLen++)
        {
            int endRank = uniqRank[startPos] + runLen - 1;

            bool hasRun = true;
            for (int stepPos = 0; stepPos < runLen; stepPos++)
            {
                int wantRank = uniqRank[startPos] + stepPos;
                if (find(uniqRank.begin(), uniqRank.end(), wantRank) == uniqRank.end())
                {
                    hasRun = false;
                }
            }
            if (hasRun == false)
            {
                continue;
            }

            if (rules.allow2Straight == false && endRank >= 15)
            {
                continue;
            }
            if (rules.allowAStraight == false && endRank >= 14 && endRank < 15)
            {
                continue;
            }

            vector<int> pickList;
            unsigned int makeMask = 0u;
            int topRank = endRank;
            int topSuit = 0;

            for (int stepPos = 0; stepPos < runLen; stepPos++)
            {
                int wantRank = uniqRank[startPos] + stepPos;
                int choosePos = rankToPos[wantRank][0];
                pickList.push_back(choosePos);
                makeMask |= (1u << choosePos);
                if (wantRank == topRank)
                {
                    topSuit = max(topSuit, hand[choosePos].getSuit());
                }
            }
            PlaySet ps;
            ps.kind = StraightSet;
            ps.topRank = topRank;
            ps.topSuit = topSuit;
            ps.bitMask = makeMask;
            ps.indexList = pickList;
            ps.score = scoreFor(ps);
            outList.push_back(ps);
        }
    }
}

void BigTwoOptimiser::addFlushes(const vector<Card> &hand, vector<PlaySet> &outList)
{
    vector<int> suitBins[4];
    for (int cardPos = 0; cardPos < (int)hand.size(); cardPos++)
    {
        suitBins[hand[cardPos].getSuit()].push_back(cardPos);
    }
    for (int suitVal = 0; suitVal < 4; suitVal++)
    {
        vector<int> &binRef = suitBins[suitVal];
        sort(binRef.begin(), binRef.end());
        int sizeSuit = (int)binRef.size();
        if (sizeSuit < 5)
        {
            continue;
        }
        for (int aPos = 0; aPos < sizeSuit; aPos++)
        {
            for (int bPos = aPos + 1; bPos < sizeSuit; bPos++)
            {
                for (int cPos = bPos + 1; cPos < sizeSuit; cPos++)
                {
                    for (int dPos = cPos + 1; dPos < sizeSuit; dPos++)
                    {
                        for (int ePos = dPos + 1; ePos < sizeSuit; ePos++)
                        {
                            vector<int> pickList = {binRef[aPos], binRef[bPos], binRef[cPos], binRef[dPos], binRef[ePos]};
                            unsigned int makeMask = 0u;
                            int topRank = 0;
                            int topSuit = suitVal;
                            for (int usePos = 0; usePos < 5; usePos++)
                            {
                                makeMask |= (1u << pickList[usePos]);
                                topRank = max(topRank, hand[pickList[usePos]].getDigit());
                            }
                            PlaySet ps;
                            ps.kind = FlushSet;
                            ps.topRank = topRank;
                            ps.topSuit = topSuit;
                            ps.bitMask = makeMask;
                            ps.indexList = pickList;
                            ps.score = scoreFor(ps);
                            outList.push_back(ps);
                        }
                    }
                }
            }
        }
    }
}

void BigTwoOptimiser::addFullHouses(const vector<Card> &hand, vector<PlaySet> &outList)
{
    vector<pair<int, int>> byRank;
    for (int cardPos = 0; cardPos < (int)hand.size(); cardPos++)
    {
        byRank.push_back({hand[cardPos].getDigit(), cardPos});
    }
    sort(byRank.begin(), byRank.end());

    vector<vector<int>> buckets;
    int scanPos = 0;
    while (scanPos < (int)byRank.size())
    {
        int walkPos = scanPos;
        vector<int> bucket;
        while (walkPos < (int)byRank.size() && byRank[walkPos].first == byRank[scanPos].first)
        {
            bucket.push_back(byRank[walkPos].second);
            walkPos++;
        }
        buckets.push_back(bucket);
        scanPos = walkPos;
    }

    for (int aPos = 0; aPos < (int)buckets.size(); aPos++)
    {
        for (int bPos = 0; bPos < (int)buckets.size(); bPos++)
        {
            if (aPos == bPos)
            {
                continue;
            }
            if ((int)buckets[aPos].size() >= 3 && (int)buckets[bPos].size() >= 2)
            {
                int n3 = (int)buckets[aPos].size();
                int n2 = (int)buckets[bPos].size();
                for (int xPos = 0; xPos < n3; xPos++)
                {
                    for (int yPos = xPos + 1; yPos < n3; yPos++)
                    {
                        for (int zPos = yPos + 1; zPos < n3; zPos++)
                        {
                            for (int uPos = 0; uPos < n2; uPos++)
                            {
                                for (int vPos = uPos + 1; vPos < n2; vPos++)
                                {
                                    vector<int> pickList = {buckets[aPos][xPos], buckets[aPos][yPos], buckets[aPos][zPos], buckets[bPos][uPos], buckets[bPos][vPos]};
                                    unsigned int makeMask = 0u;
                                    int topRank = max(hand[buckets[aPos][xPos]].getDigit(), max(hand[buckets[aPos][yPos]].getDigit(), hand[buckets[aPos][zPos]].getDigit()));
                                    int topSuit = 0;
                                    for (int usePos = 0; usePos < 5; usePos++)
                                    {
                                        makeMask |= (1u << pickList[usePos]);
                                        topSuit = max(topSuit, hand[pickList[usePos]].getSuit());
                                    }
                                    PlaySet ps;
                                    ps.kind = FullHouseSet;
                                    ps.topRank = topRank;
                                    ps.topSuit = topSuit;
                                    ps.bitMask = makeMask;
                                    ps.indexList = pickList;
                                    ps.score = scoreFor(ps);
                                    outList.push_back(ps);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void BigTwoOptimiser::addFourKinds(const vector<Card> &hand, vector<PlaySet> &outList)
{
    vector<pair<int, int>> byRank;
    for (int cardPos = 0; cardPos < (int)hand.size(); cardPos++)
    {
        byRank.push_back({hand[cardPos].getDigit(), cardPos});
    }
    sort(byRank.begin(), byRank.end());

    int scanPos = 0;
    while (scanPos < (int)byRank.size())
    {
        int walkPos = scanPos;
        vector<int> indexList;
        while (walkPos < (int)byRank.size() && byRank[walkPos].first == byRank[scanPos].first)
        {
            indexList.push_back(byRank[walkPos].second);
            walkPos++;
        }
        if ((int)indexList.size() == 4)
        {
            unsigned int makeMask = 0u;
            for (int usePos = 0; usePos < 4; usePos++)
            {
                makeMask |= (1u << indexList[usePos]);
            }
            PlaySet ps;
            ps.kind = FourKindSet;
            ps.topRank = hand[indexList[3]].getDigit();
            ps.topSuit = max(max(hand[indexList[0]].getSuit(), hand[indexList[1]].getSuit()), max(hand[indexList[2]].getSuit(), hand[indexList[3]].getSuit()));
            ps.bitMask = makeMask;
            ps.indexList = indexList;
            ps.score = scoreFor(ps);
            outList.push_back(ps);
        }
        scanPos = walkPos;
    }
}

void BigTwoOptimiser::retagStraightFlush(const vector<Card> &hand, vector<PlaySet> &inOut)
{
    for (int setPos = 0; setPos < (int)inOut.size(); setPos++)
    {
        if (inOut[setPos].kind == StraightSet)
        {
            int suitRef = hand[inOut[setPos].indexList[0]].getSuit();
            bool allSame = true;
            for (int usePos = 1; usePos < (int)inOut[setPos].indexList.size(); usePos++)
            {
                if (hand[inOut[setPos].indexList[usePos]].getSuit() != suitRef)
                {
                    allSame = false;
                }
            }
            if (allSame == true)
            {
                inOut[setPos].kind = StraightFlushSet;
                inOut[setPos].score = scoreFor(inOut[setPos]);
            }
        }
    }
}

// phase 2: dp over subsets to pack the hand into best-scoring disjoint sets

int BigTwoOptimiser::scoreFor(const PlaySet &ps) const
{
    int baseScore = 0;
    if (ps.kind == SingleSet)
    {
        baseScore = -1;
    }
    if (ps.kind == PairSet)
    {
        baseScore = 2;
    }
    if (ps.kind == TripSet)
    {
        baseScore = 3;
    }
    if (ps.kind == StraightSet)
    {
        baseScore = 5;
    }
    if (ps.kind == FlushSet)
    {
        baseScore = 4;
    }
    if (ps.kind == FullHouseSet)
    {
        baseScore = 6;
    }
    if (ps.kind == FourKindSet)
    {
        baseScore = 7;
    }
    if (ps.kind == StraightFlushSet)
    {
        baseScore = 9;
    }

    int bonusScore = 0;
    if (ps.kind == SingleSet && (ps.topRank == 14 || ps.topRank == 15))
    {
        bonusScore = 1;
    }
    int finalScore = baseScore + bonusScore;
    return finalScore;
}

vector<PlaySet> BigTwoOptimiser::listAllSets(const vector<Card> &hand, const RuleSet &rules)
{
    vector<PlaySet> outList;
    addSingles(hand, outList);
    addPairsTrips(hand, outList);
    addStraights(hand, rules, outList);
    addFlushes(hand, outList);
    addFullHouses(hand, outList);
    addFourKinds(hand, outList);
    retagStraightFlush(hand, outList);
    return outList;
}

vector<PlaySet> BigTwoOptimiser::listPairs(const vector<Card> &hand, const RuleSet &rules)
{
    vector<PlaySet> allList = listAllSets(hand, rules);
    vector<PlaySet> outList;
    for (int pos = 0; pos < (int)allList.size(); pos++)
    {
        if (allList[pos].kind == PairSet)
        {
            outList.push_back(allList[pos]);
        }
    }
    return outList;
}

vector<PlaySet> BigTwoOptimiser::listTrips(const vector<Card> &hand, const RuleSet &rules)
{
    vector<PlaySet> allList = listAllSets(hand, rules);
    vector<PlaySet> outList;
    for (int pos = 0; pos < (int)allList.size(); pos++)
    {
        if (allList[pos].kind == TripSet)
        {
            outList.push_back(allList[pos]);
        }
    }
    return outList;
}

vector<PlaySet> BigTwoOptimiser::listFiveSets(const vector<Card> &hand, const RuleSet &rules)
{
    vector<PlaySet> allList = listAllSets(hand, rules);
    vector<PlaySet> outList;
    for (int pos = 0; pos < (int)allList.size(); pos++)
    {
        SetType k = allList[pos].kind;
        if (k == StraightSet || k == FlushSet || k == FullHouseSet || k == FourKindSet || k == StraightFlushSet)
        {
            outList.push_back(allList[pos]);
        }
    }
    return outList;
}

vector<PlaySet> BigTwoOptimiser::solvePackDp(const vector<Card> &hand, const RuleSet &rules)
{
    vector<PlaySet> setList = listAllSets(hand, rules);

    int cardCount = (int)hand.size();
    int wholeMask = 1 << cardCount;

    vector<int> bestScore(wholeMask, -1000000);
    vector<int> fromMask(wholeMask, -1);
    vector<int> choosePos(wholeMask, -1);
    bestScore[0] = 0;

    for (int usedMask = 0; usedMask < wholeMask; usedMask++)
    {
        if (bestScore[usedMask] == -1000000)
        {
            continue;
        }
        for (int setPos = 0; setPos < (int)setList.size(); setPos++)
        {
            unsigned int sMask = setList[setPos].bitMask;
            if ((usedMask & (int)sMask) == 0)
            {
                int nextMask = usedMask | (int)sMask;
                int newScore = bestScore[usedMask] + setList[setPos].score;
                if (newScore > bestScore[nextMask])
                {
                    bestScore[nextMask] = newScore;
                    fromMask[nextMask] = usedMask;
                    choosePos[nextMask] = setPos;
                }
            }
        }
    }

    int bestMask = 0;
    int keepScore = -1000000;
    for (int usedMask = 0; usedMask < wholeMask; usedMask++)
    {
        int s = bestScore[usedMask];
        if (s > keepScore)
        {
            keepScore = s;
            bestMask = usedMask;
        }
        else
        {
            if (s == keepScore)
            {
                int usedA = __builtin_popcount((unsigned int)usedMask);
                int usedB = __builtin_popcount((unsigned int)bestMask);
                if (usedA > usedB)
                {
                    bestMask = usedMask;
                }
            }
        }
    }

    vector<PlaySet> outPack;
    int walkMask = bestMask;
    while (walkMask != 0 && fromMask[walkMask] != -1)
    {
        int pos = choosePos[walkMask];
        if (pos >= 0)
        {
            outPack.push_back(setList[pos]);
        }
        walkMask = fromMask[walkMask];
    }
    reverse(outPack.begin(), outPack.end());
    return outPack;
}

// phase 3: helpers to print results

string BigTwoOptimiser::setTypeToText(SetType t)
{
    if (t == SingleSet)
    {
        return "single";
    }
    if (t == PairSet)
    {
        return "pair";
    }
    if (t == TripSet)
    {
        return "trip";
    }
    if (t == StraightSet)
    {
        return "straight";
    }
    if (t == FlushSet)
    {
        return "flush";
    }
    if (t == FullHouseSet)
    {
        return "full house";
    }
    if (t == FourKindSet)
    {
        return "four kind";
    }
    return "straight flush";
}

void BigTwoOptimiser::printSetList(const vector<Card> &hand, const vector<PlaySet> &list)
{
    for (int pos = 0; pos < (int)list.size(); pos++)
    {
        const PlaySet &ps = list[pos];
        cout << setTypeToText(ps.kind) << " : ";
        for (int jPos = 0; jPos < (int)ps.indexList.size(); jPos++)
        {
            int id = ps.indexList[jPos];
            cout << hand[id].cardToString() << " ";
        }
        cout << "(score=" << ps.score << ")" << "\n";
    }
}
