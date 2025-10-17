// VISAC
#ifndef CARD_H
#define CARD_H

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class Card
{
private:
    int digit;
    int suit;

public:
    Card();
    Card(int d, int s);

    int getDigit() const;
    int getSuit() const;
    void setDigit(int d);
    void setSuit(int s);

    string digitToString(int d) const;
    string suitToString(int s) const;
    string cardToString() const;

    bool isLessThan(const Card &other) const;
};

#endif
