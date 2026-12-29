// Alvaro Garcia Serrano
#include "pkp_poker_card.h"

PokerCard::PokerCard(Rank _rank, uint8_t suit_mask)
{
	suit = suit_mask;
	rank = _rank;

	// Will need to be hashed to be unique
	pkp_resource_id = (uint64_t)rank * 10 + (uint64_t)suit; // CHECKEAR ESTO, DARA PROBLEMAS AL TENER DOS CARTAS IGUALES

	const StringName suit_names[] = { "Spades", "Hearts", "Diamonds", "Clubs" };
	const StringName rank_names[] = { "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King", "Ace" };

	StringName name = rank_names[_rank];
	for (int i = 0; i < 4; i++)
	{
		if ((uint8_t(1) << i) & suit_mask) {
			name = name + suit_names[i];
		}
	}
	pkp_resource_name = name;
	//pkp_resource_name = StringName("PokerCard_" + rank_names[(int)rank] + "_" + suit_names[(int) suit - 1]);
}
