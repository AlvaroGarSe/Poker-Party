// Alvaro Garcia Serrano
#include "pkp_game_state.h"
#include "pkp_game_controller.h"

void GameState::initialize_poker_deck()
{
	const int suits = CARD_SUITS;
	const int ranks = CARD_NUMBERS;
	const int size = suits * ranks;

	// Initialize a temporal deck
	Vector<Ref<PokerCard>> pk_cards;
	pk_cards.resize(size);
	int idx = 0;
	for (int s = 0; s < suits; s++) {
		for (int r = (int)PokerCard::Rank::TWO; r < (int)PokerCard::Rank::COUNT; r++) {
			Ref<PokerCard> card = memnew(PokerCard((PokerCard::Rank)r, uint32_t(1) << s));
			pk_cards.set(idx, card);
			idx++;
		}
	}

	// Shuffle the temporal deck
	for (int i = 0; i < size; i++)
	{
		int r = i + rng->randi_range(0, size - 1 - i);

		Ref<PokerCard> card_aux = pk_cards[r];
		pk_cards.set(r, pk_cards[i]);
		pk_cards.set(i, card_aux);
	}

	poker_cards.clear();
	poker_deck.clear();
	poker_deck.resize(size);
	for (int i = 0; i < size; i++)
	{
		pk_cards[i]->instance_id = i;
		poker_cards[i] = pk_cards[i];
		poker_deck.set(i, i);
	}

	next_card_id = size;
}

inline const void GameState::shuffle_deck(Vector<int>& deck)
{
	const int size = deck.size();

	for (int i = 0; i < size; i++)
	{
		const int r = i + rng->randi_range(0, size - 1 - i);

		const int aux = deck[r];
		deck.set(r, deck[i]);
		deck.set(i, aux);
	}
}

void GameState::initialize_game_state()
{
	rng = Ref<RandomNumberGenerator>();
	rng.instantiate();
	rng->randomize(); // Create a random seed for the RandomNumberGenerator
	
	initialize_poker_deck();
}
