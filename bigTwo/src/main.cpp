#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <ctime>

using namespace std;

// how to represent card. can change this into a class if needed. struct is simple for now
struct Card
{
    int digit; // 3–15 (3..10, 11=J, 12=Q, 13=K, 14=A, 15=2)
    int suit;  // 0=♣, 1=♦, 2=♥, 3=♠
};

// helper to display digit as text
string digitToString(int digit)
{
    if (digit <= 10)
    {
        return to_string(digit);
    }
    switch (digit)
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

// helper to display suit from number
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

// display a card
string cardToString(Card &c)
{
    return digitToString(c.digit) + suitToString(c.suit);
}

// create a deck
vector<Card> createDeck()
{
    vector<Card> deck;
    for (int digit = 3; digit <= 15; digit++)
    {
        for (int suit = 0; suit < 4; suit++)
        {
            deck.push_back({digit, suit});
        }
    }
    return deck;
}

// deal the deck (13 to 4 players)
vector<vector<Card>> deal(vector<Card> &deck)
{
    vector<vector<Card>> hands(4);
    for (int i = 0; i < 52; i++)
    {
        hands[i % 4].push_back(deck[i]);
    }
    return hands;
}

// for testing
void shuffleDeckFixed(vector<Card> &deck)
{
    // Use a fixed seed so shuffle order never changes
    mt19937 g(42); // you can pick any integer seed
    shuffle(deck.begin(), deck.end(), g);
}

// shuffle deck, uses Mersenne Twister (mt19937) and time to create random
void shuffleDeck(vector<Card> &deck)
{
    unsigned seed = static_cast<unsigned>(time(0));
    mt19937 g(seed);
    shuffle(deck.begin(), deck.end(), g);
}

// sort hand by digit then suit
bool cardCompare(const Card &a, const Card &b)
{
    if (a.digit == b.digit)
        return a.suit < b.suit;
    return a.digit < b.digit;
}

// print hands (probably make it better)
void printHands(vector<vector<Card>> &hands)
{
    for (int i = 0; i < 4; i++)
    {
        sort(hands[i].begin(), hands[i].end(), cardCompare);
        cout << "Player " << i + 1 << ": ";
        for (auto &c : hands[i])
            cout << cardToString(c) << " ";
        cout << "\n";
    }
}

int main()
{
    vector<Card> deck = createDeck();
    shuffleDeck(deck);

    vector<vector<Card>> hands = deal(deck);

    printHands(hands);
    return 0;
}