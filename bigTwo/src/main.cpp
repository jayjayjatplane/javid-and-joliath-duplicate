#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <ctime>
#include "../include/Card.h"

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

// print single hand
void printHand(vector<Card> &hand)
{
    for (Card &card : hand)
        cout << card.cardToString() << " ";
    cout << endl;
}

// function to sort by pairs
void sortByPairs(vector<Card> playerHand)
{
}

// function to sort by triples
void sortByTriples(vector<Card> playerHand)
{
}

// function to sort by straight
void sortByStraights(vector<Card> playerHand)
{
}

// function to sort by flush
void sortByFlushes(vector<Card> playerHand)
{
}

// function to sort by full house
void sortByFullHouses(vector<Card> playerHand)
{
}

// function to sort by straight flush
void sortByStraightFlushes(vector<Card> playerHand)
{
}

int main()
{
    // initialise game deck
    vector<Card> deck = createDeck();
    shuffleDeck(deck);
    vector<vector<Card>> hands = deal(deck);

    // how to get player and their hand. we are player 1 at index 0
    vector<Card> player1 = hands[0];
    sortByPairs(player1);
    printHand(player1);
    sortByTriples(player1);
    printHand(player1);
    sortByStraights(player1);
    printHand(player1);
    sortByFlushes(player1);
    printHand(player1);
    sortByFullHouses(player1);
    printHand(player1);
    sortByStraightFlushes(player1);
    printHand(player1);

    // printHands(hands);
    return 0;
}