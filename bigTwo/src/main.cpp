#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <ctime>
#include "../include/Card.h"
#include "../include/Player.h"

using namespace std;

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

// shuffle deck, uses Mersenne Twister (mt19937) and time to create random
void shuffleDeck(vector<Card> &deck)
{
    unsigned seed = static_cast<unsigned>(time(0));
    mt19937 g(seed);
    shuffle(deck.begin(), deck.end(), g);
}

// dont need for final --------------------------------------------------------------------------------------------------
// for testing
void shuffleDeckFixed(vector<Card> &deck)
{
    // Use a fixed seed so shuffle order never changes
    mt19937 g(42); // you can pick any integer seed
    shuffle(deck.begin(), deck.end(), g);
}

// sort hand by digit then suit
bool cardCompare(Card &a, Card &b)
{
    return a.isLessThan(b);
}

// print hands (probably make it better)
void printHands(vector<vector<Card>> &hands)
{
    for (int i = 0; i < 4; i++)
    {
        // Sort each player's hand
        sort(hands[i].begin(), hands[i].end(), cardCompare);

        cout << "Player " << i + 1 << ": ";

        // Display the sorted cards
        for (auto &c : hands[i])
        {
            cout << c.cardToString() << " ";
        }

        cout << "\n";
    }
}
// dont need for final --------------------------------------------------------------------------------------------------

int main()
{
    // initialise game deck
    vector<Card> deck = createDeck();
    shuffleDeck(deck);
    vector<vector<Card>> hands = deal(deck); // vector of all hands

    // how to get player and their hand. we are player 1 at index 0
    Player player1(hands[0]);
    player1.sortHand();
    player1.printHand();
    int numPairs = player1.countPairs();
    int numTriples = player1.countTriples();
    int numFlushes = player1.countFlushes();
    cout << "Pairs: " << numPairs << endl;
    cout << "Triples: " << numTriples << endl;
    cout << "Flushes: " << numFlushes << endl;

    int numStraights = player1.countStraights();
    cout << "Straights: " << numStraights << endl;

    // printHands(hands);
    return 0;
}