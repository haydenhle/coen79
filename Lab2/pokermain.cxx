/*
 * CSEN 79 Lab: Poker Statistics
 */
#include <ctime>
#include <iomanip>
#include <iostream>
#include <cstring>
#include <cmath>
#include "card.h"
#include "deck.h"
#include "poker.h"

#include <unordered_set>

using namespace std;
using namespace lab2hle3;

// edit
// Generate one sample hand for each rank
void pokerHands(Poker &poker) {
	/*
	 * Loop until you have found one of each rank.
	 * Print that "sample hand"
	 */

	std::unordered_set<Poker::Rank> foundRanks;

	// loop until found ranks array is size of poker array
	while (foundRanks.size() < Poker::POKER_ARRAY_SIZE)
	{
		// deal hands 
		poker.dealHand();
		Poker::Rank rank = poker.rankHand();

		// if rank we haven't seen before
		if (foundRanks.find(rank) == foundRanks.end())
		{
			std::cout << Poker::RankNames[rank] << ": " << poker << std::endl;
			foundRanks.insert(rank);
		}
	}
}

// edit
// Collect statistics for each rank of Poker
void pokerStats(Poker &poker) 
{
	const int num_hands = 5000000;
	int rankCounter[Poker::POKER_ARRAY_SIZE] = {0};

	time_t tmark = clock();			// ready, get set, go!

	// loop to deal hands
	for (int i=0; i < num_hands; ++i)
	{
		poker.dealHand();
		Poker::Rank rank = poker.rankHand();
		rankCounter[rank]++;
	}
	tmark = clock() - tmark;	// stop the clock

	// change time to seconds
	double time = static_cast<double>(tmark) / CLOCKS_PER_SEC;

	// cout the stats
	std::cout << "Dealt " << num_hands << " hands. Elapsed Time: " << time << " seconds." << std::endl;
	std::cout << std::setw(20) << "Rank" << std::setw(15) << "Occurrences" << std::setw(15) << "Percentage" << std::endl;
    for (int i = 0; i < Poker::POKER_ARRAY_SIZE; ++i) 
	{
        double percentage = (static_cast<double>(rankCounter[i]) / num_hands) * 100.0;
        std::cout << std::setw(20) << Poker::RankNames[i] << std::setw(15) << rankCounter[i] << std::setw(14) << std::fixed << std::setprecision(2) << percentage << "%" << std::endl;
    }
}

int main(void) {
	Poker poker;
	cout << "Sample hand for each Rank:" << endl;
	pokerHands(poker);
	cout << endl << "Statistics:" << endl;
	pokerStats(poker);

	return EXIT_SUCCESS;
}
