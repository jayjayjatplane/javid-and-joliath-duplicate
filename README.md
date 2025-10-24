# javid-and-joliath
PSSD Group Assignment:
🂡 Big 2 — Greedy Hand Analyzer & Play Suggestion Tool

Big 2 is a C++ tool that helps players find the best possible play from their hand in the card game Big 2 (also known as Chor Dai Dee or Deuces).

Instead of simulating a full game, this project focuses on decision support — you tell the program what type of move you want to make (e.g. single, pair, straight, full house, etc.), and it uses a greedy algorithm to pick the best possible combination of cards for that play.

The goal is to model how a “greedy” player might choose cards — always taking the strongest valid option for the current choice — and to study how effective this decision-making style is.

Project Overview
This project explores greedy algorithms in the context of Big 2 strategy.
It doesn’t play the game turn by turn — instead, it helps analyze your hand to find optimal card selections given your current decision.

It’s useful for:
Testing hand evaluation logic
Studying greedy strategy performance
Understanding card combination hierarchies
Assisting players in making quick, strong plays

Core Concept
In Big 2, players must choose from many possible plays — singles, pairs, three-of-a-kind, or 5-card poker-like hands.
This tool focuses on one key question:
“If I want to play a pair (or straight, etc.), which cards from my hand should I use to make the strongest valid play?”

It uses greedy evaluation:
Identify all legal plays of the chosen type.
Rank them by strength (based on Big 2 hierarchy).
Return the best one immediately

This reflects a greedy decision-making process: always pick the strongest valid move without considering future rounds or card conservation.

How it works:
You can either input your hand manually or the program will give you a randomised hand of 13 cards. You may choose a play type of what you want to play first (e.g. single, pair, triple, straight, flush, fullhouse, fourkind, straightflush)
The program searches your hand for all valid combinations of that type.
Each combination is ranked according to Big 2 strength (based on card values and suit priority).
The strongest valid combination is selected and returned with the rest of the hand in order of how you should play. 

How to run:
g++ bigTwo/src/*.cpp -IbigTwo/include -o run