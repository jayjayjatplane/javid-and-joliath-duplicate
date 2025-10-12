#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <ctime>

using namespace std;

// how to represent card. can change this into a class if needed. struct is simple for now
struct Card
{
    int rank; // 3–15 (3..10, 11=J, 12=Q, 13=K, 14=A, 15=2)
    int suit; // 0=♣, 1=♦, 2=♥, 3=♠
};

// helper to display rank as text
string rankToString(int rank)
{
    if (rank <= 10)
    {
        return to_string(rank);
    }
    switch (rank)
    {
    case 11:
        return "J";
    case 12:
        return "Q";
    case 13:
        return "K";
    case 14:
        return "A";
    case 15:
        return "2";
    default:
        return "?";
    }
}

// helper to display suit as symbol
string suitToString(int suit)
{
    switch (suit)
    {
    case 0:
        return "♣";
    case 1:
        return "♦";
    case 2:
        return "♥";
    case 3:
        return "♠";
    default:
        return "?";
    }
}

int main()
{
    return 0;
}