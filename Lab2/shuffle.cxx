/*
 * Name: Hayden Le
 * Email: hle3@scu.edu
 */
#include <iostream>
#include "card.h"
#include "deck.h"
#include <algorithm>

namespace lab2hle3 {
	// implement Fisher-Yates here
	void Deck::shuffle(void) 
	{
		for (int i=CARDS_PER_DECK-1; i>0; --i)
		{
			int j = std::rand() % (i+1);
			std::swap(cards[i], cards[j]);
		}
	}

	// deal out one card
	const Card &Deck::deal() 
	{
		// if not enough cards for hand, shuffle
		if (CARDS_PER_DECK - next < guard)
		{
			//std::cout << "\nReshuffling...\n\n";
			shuffle();
			next = 0;
		}
		return cards[next++];
	}
}

