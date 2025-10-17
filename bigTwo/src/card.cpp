// VISAC
#include <vector>
#include <iostream>
#include <string>
#include <algorithm>
#include "Card.h"

using namespace std;

Card::Card() : digit(0), suit(0) {}
Card::Card(int d, int s) : digit(d), suit(s) {}

int Card::getDigit() const { return digit; }
int Card::getSuit() const { return suit; }
void Card::setDigit(int d) { digit = d; }
void Card::setSuit(int s) { suit = s; }

// helper to display digit as text
string Card::digitToString(int d) const
{
    if (d <= 10)
    {
        string out = to_string(d);
        return out;
    }
    string out = "?";
    if (d == 11)
    {
        out = "J";
    }
    if (d == 12)
    {
        out = "Q";
    }
    if (d == 13)
    {
        out = "K";
    }
    if (d == 14)
    {
        out = "A";
    }
    if (d == 15)
    {
        out = "2";
    }
    return out;
}

// helper to display suit from number
string Card::suitToString(int s) const
{
    string out = "?";
    if (s == 0)
    {
        out = "♣";
    }
    if (s == 1)
    {
        out = "♦";
    }
    if (s == 2)
    {
        out = "♥";
    }
    if (s == 3)
    {
        out = "♠";
    }
    return out;
}

string Card::cardToString() const
{
    string out = digitToString(digit) + suitToString(suit);
    return out;
}

bool Card::isLessThan(const Card &other) const
{
    if (digit == other.getDigit())
    {
        bool res = suit < other.getSuit();
        return res;
    }
    bool res = digit < other.getDigit();
    return res;
}
