// Alvaro Garcia Serrano
#include "pkp_game_controller.h"
#include <godot_cpp/classes/engine.hpp>
#include <unordered_map>

String hand_to_string(GameController::HAND_TYPE type) {
	switch (type) {
		case GameController::HAND_TYPE::FIVE_KIND:
			return "FIVE_KIND";

		case GameController::HAND_TYPE::ROYAL_FLUSH:
			return "ROYAL_FLUSH";

		case GameController::HAND_TYPE::STRAIGHT_FLUSH:
			return "STRAIGHT_FLUSH";

		case GameController::HAND_TYPE::FOUR_KIND:
			return "FOUR_KIND";

		case GameController::HAND_TYPE::FULL_HOUSE:
			return "FULL_HOUSE";

		case GameController::HAND_TYPE::FLUSH:
			return "FLUSH";

		case GameController::HAND_TYPE::STRAIGHT:
			return "STRAIGHT";

		case GameController::HAND_TYPE::THREE_KIND:
			return "THREE_KIND";

		case GameController::HAND_TYPE::TWO_PAIR:
			return "TWO_PAIR";

		case GameController::HAND_TYPE::ONE_PAIR:
			return "ONE_PAIR";

		case GameController::HAND_TYPE::HIGH_CARD:
			return "HIGH_CARD";

		case GameController::HAND_TYPE::COUNT:
			return "UNKNOWN";

		default:
			return "UNKNOWN";
	}
}

template <typename T>
inline Vector<T> operator+(const Vector<T>& a, const Vector<T>& b) {
	Vector<T> result = a;
	result.reserve(a.size() + b.size());
	for (const T& n : b) {
		result.push_back(n);
	}
	return result;
}


void GameController::start_game()
{
	/*Ref<PokerCard> hand[5];
	hand[0] = (memnew(PokerCard(PokerCard::ACE, PKP_SPADES_IDX)));
	hand[1] = (memnew(PokerCard(PokerCard::ACE, PKP_SPADES_IDX)));
	hand[2] = (memnew(PokerCard(PokerCard::ACE, PKP_SPADES_IDX)));
	hand[3] = (memnew(PokerCard(PokerCard::ACE, PKP_SPADES_IDX)));
	hand[4] = (memnew(PokerCard(PokerCard::JACK, PKP_SPADES_IDX)));*/

	game_state->player_states.push_back(memnew(PlayerState(1, 0)));
	game_state->player_states.push_back(memnew(PlayerState(2, 0)));
	game_state->player_states.push_back(memnew(PlayerState(3, 0)));
	game_state->player_states.push_back(memnew(PlayerState(4, 0)));

	deal_initial_cards_to_players();
	deal_poker_phase(GameController::DEAL_POKER_PHASE::PRE_FLOP);
	deal_poker_phase(GameController::DEAL_POKER_PHASE::FLOP);
	deal_poker_phase(GameController::DEAL_POKER_PHASE::TURN);
	deal_poker_phase(GameController::DEAL_POKER_PHASE::RIVER);
	print_game_state();
	const int num_players = game_state->player_states.size();

	if (0) {

	Vector<Ref<PokerCard>> hand;
	hand.push_back(memnew(PokerCard(PokerCard::ACE, PKP_DIAMONDS_MASK)));
	hand.push_back(memnew(PokerCard(PokerCard::ACE, PKP_HEARTS_MASK)));
	hand.push_back(memnew(PokerCard(PokerCard::ACE, PKP_HEARTS_MASK)));
	hand.push_back(memnew(PokerCard(PokerCard::ACE, PKP_HEARTS_MASK)));
	hand.push_back(memnew(PokerCard(PokerCard::ACE, PKP_HEARTS_MASK)));
	hand.push_back(memnew(PokerCard(PokerCard::ACE, PKP_HEARTS_MASK)));
	hand.push_back(memnew(PokerCard(PokerCard::ACE, PKP_HEARTS_MASK)));
	hand.push_back(memnew(PokerCard(PokerCard::ACE, PKP_HEARTS_MASK)));
	//hand.push_back(memnew(PokerCard(PokerCard::ACE, PKP_SPADES_MASK)));
	//hand.push_back(memnew(PokerCard(PokerCard::KING, PKP_SPADES_MASK)));
	//hand.push_back(memnew(PokerCard(PokerCard::QUEEN, PKP_SPADES_MASK)));
	hand.push_back(memnew(PokerCard(PokerCard::EIGHT, PKP_HEARTS_MASK)));
	//hand.push_back(memnew(PokerCard(PokerCard::EIGHT, PKP_HEARTS_MASK)));
	hand.push_back(memnew(PokerCard(PokerCard::JACK, PKP_CLUBS_MASK)));
	hand.push_back(memnew(PokerCard(PokerCard::ACE, PKP_HEARTS_MASK)));
	hand.push_back(memnew(PokerCard(PokerCard::TEN, PKP_SPADES_MASK)));
	hand.push_back(memnew(PokerCard(PokerCard::TEN, PKP_SPADES_MASK)));
	hand.push_back(memnew(PokerCard(PokerCard::NINE, PKP_SPADES_MASK)));
	//hand.push_back(memnew(PokerCard(PokerCard::EIGHT, PKP_SPADES_MASK)));
	//hand.push_back(memnew(PokerCard(PokerCard::SEVEN, PKP_SPADES_MASK)));
	//hand.push_back(memnew(PokerCard(PokerCard::SIX, PKP_SPADES_MASK)));
	//hand.push_back(memnew(PokerCard(PokerCard::FIVE, PKP_SPADES_MASK)));
	//hand.push_back(memnew(PokerCard(PokerCard::FOUR, PKP_SPADES_MASK)));
	//hand.push_back(memnew(PokerCard(PokerCard::THREE, PKP_SPADES_MASK)));
	//hand.push_back(memnew(PokerCard(PokerCard::TWO, PKP_SPADES_MASK)));
	//hand.push_back(memnew(PokerCard(PokerCard::ACE, PKP_SPADES_IDX)));
		printf("──────────── CARDS ────────────\n");
		for (Ref<PokerCard> card : hand) {
			String name = card->pkp_resource_name;
			printf("%s", name.utf8().get_data());
			printf("\n");
		}
	}
	Vector<HandResult> results;
	results.resize(num_players);
	printf("────────── BEST HANDS ──────────\n");
	for (int i = 0; i < num_players; i++)
	{
		printf("PLAYER %d: ", game_state->player_states[i]->player_id);
		Vector<Ref<PokerCard>> hand;
		for (int card_id : game_state->player_states[i]->poker_hand) {
			hand.push_back(game_state->poker_cards[card_id]);
		}
		for (int card_id : game_state->poker_board) {
			hand.push_back(game_state->poker_cards[card_id]);
		}
		GameController::HandResult result = evaluate_poker_hand(hand);
		printf(hand_to_string(result.hand_type).utf8().get_data());

		for (int card_id : result.scored_main_cards) {
			String name = game_state->poker_cards[card_id]->pkp_resource_name;
			printf(" %s", name.utf8().get_data());
			printf("   ");
		}

		if (result.scored_fill_cards.size() > 0) {
			printf("FILL( ");
			for (int card_id : result.scored_fill_cards) {
				String name = game_state->poker_cards[card_id]->pkp_resource_name;
				printf("%s", name.utf8().get_data());
				printf("   ");
			}
			printf(" )");
		}
		printf("\n");
		results.set(i, result);
	}
	
	// ────────────── RESULTS ────────────── //
	Vector<int> result_order = order_hand_results(results);
	printf("───────────── RESULTS ─────────────\n");
	printf("WINNER: PLAYER %d ── %s ── ", game_state->player_states[result_order[0]]->player_id, hand_to_string(results[result_order[0]].hand_type).utf8().get_data());
	for(int card_id : results[result_order[0]].scored_main_cards) {
		String name = game_state->poker_cards[card_id]->pkp_resource_name;
		printf("%s", name.utf8().get_data());
		printf("   ");
	}
	printf("\n");
	for (int i = 1; i < result_order.size(); i++)
	{
		printf("%d:      PLAYER %d ── %s ── ", i + 1, game_state->player_states[result_order[i]]->player_id, hand_to_string(results[result_order[i]].hand_type).utf8().get_data());
		for (int card_id : results[result_order[i]].scored_main_cards) {
			String name = game_state->poker_cards[card_id]->pkp_resource_name;
			printf("%s", name.utf8().get_data());
			printf("   ");
		}
		printf("\n");
	}

	//printf("────────────── WINNER ──────────\n");

	//for (int i = 0; i < game_state->player_states.size(); i++)
	//{
	//	printf("PLAYER %d: ", game_state->player_states[i]->player_id);
	//	for (int card_id : game_state->player_states[i]->poker_hand) {
	//		Ref<PokerCard> card = game_state->poker_cards[card_id];
	//		String name = card->pkp_resource_name;
	//		printf("%s", name.utf8().get_data());
	//		printf("   ");
	//	}
	//	printf("\n");
	//}

	
}

GameController::HandResult GameController::evaluate_poker_hand(Vector<Ref<PokerCard>> cards)
{
	std::vector<int> by_rank[CARD_NUMBERS]; // Quantity of cards (saving the index) of each number -> 3: [2,3,4] -> The cards 2, 3 and 4 are 3
	std::vector<int> by_suit[CARD_SUITS]; // index of cards of each suit -> SPADES: 2,4,5
	const int n = cards.size();
	for (int i = 0; i < n; i++) {
		const int r = cards[i]->rank;
		const int s = cards[i]->suit;
		if (r < 0 || r > 13) {
			HandResult result;
			result.hand_type = HAND_TYPE::COUNT;
			return HandResult();
		}
		by_rank[r].push_back(i);
		if (s & PKP_SPADES_MASK) {
			by_suit[PKP_SPADES_IDX].push_back(i);
		}
		if (s & PKP_HEARTS_MASK) {
			by_suit[PKP_HEARTS_IDX].push_back(i);
		}
		if (s & PKP_DIAMONDS_MASK) {
			by_suit[PKP_DIAMONDS_IDX].push_back(i);
		}
		if (s & PKP_CLUBS_MASK) {
			by_suit[PKP_CLUBS_IDX].push_back(i);
		}

	}
	HandResult result;

	// FIVE OF A KIND
	const int k5 = check_repeated_numbers(by_rank, 5);
	if (k5 != -1) {
		result.hand_type = HAND_TYPE::FIVE_KIND;
		result.scored_main_cards = get_card_ids_with_rank(k5, 5, by_rank, cards);
		return result;
	}

	// ROYAL FLUSH + STRAIGHT FLUSH
	for (int s = 0; s < CARD_SUITS; s++)
	{
		if (by_suit[s].size() < 5) continue;

		uint32_t rank_mask = 0;
		for (int idx : by_suit[s]) {
			const int rank = cards[idx]->rank;
			rank_mask |= (uint32_t(1) << (CARD_NUMBERS - 1 - rank)); // Mask in inverse order: 2345678...KA
		}
		if (uint32_t(1) & rank_mask) {
			rank_mask |= (uint32_t(1) << CARD_NUMBERS); // If it has an AS marks it also before the 2 to for straights like A2345
		}
		for (int i = 0; i < CARD_NUMBERS - 5; i++)
		{
			if (((uint32_t(0b11111) << i) & rank_mask) == (uint32_t(0b11111) << i)) {
				if (i == 0) {
					result.hand_type = HAND_TYPE::ROYAL_FLUSH;
					/*uint64_t score_mask = 0;
					for (int j = 0; j < 5; j++)
					{
						score_mask |= scored_cards_mask_rank(12 - j, 1, by_rank);
					}
					result.scored_main_cards_mask = score_mask;*/
					Vector<int> score_cards_ids;
					score_cards_ids.reserve(5);
					for (int j = 0; j < 5; j++)
					{
						score_cards_ids.push_back(get_card_id_of_rank_suit(12 - j, s, by_rank, by_suit));
					}
					result.scored_main_cards = score_cards_ids;
					return result;
				}
				else {
					result.hand_type = HAND_TYPE::STRAIGHT_FLUSH;
					//uint64_t score_mask = 0;
					//for (int j = 0; j < 5; j++)
					//{
					//	score_mask |= scored_cards_mask_rank(12 - j - i, 1, by_rank);
					//}
					//result.scored_main_cards_mask = score_mask;
					Vector<int> score_cards_ids;
					score_cards_ids.reserve(5);
					for (int j = 0; j < 5; j++)
					{
						score_cards_ids.push_back(get_card_id_of_rank_suit(12 - j - i, s, by_rank, by_suit));
					}
					result.scored_main_cards = score_cards_ids;
					return result;
				}
			}
		}
	}

	// FOUR OF A KIND
	const int k4 = check_repeated_numbers(by_rank, 4);
	if (k4 != -1) {
		result.hand_type = HAND_TYPE::FOUR_KIND;
		//result.scored_main_cards_mask = scored_cards_mask_rank(k4, 4, by_rank);
		//result.scored_fill_cards_mask = fill_scored_cards({ k4 }, 1, by_rank);
		result.scored_main_cards = get_card_ids_with_rank(k4, 4, by_rank, cards);
		result.scored_fill_cards = get_filled_cards_ids({ k4 }, 1, by_rank, cards);
		return result;
	}
	
	// FULL HOUSE
	const int fh1 = check_repeated_numbers(by_rank, 3);
	if (fh1 != -1) {
		const int fh2 = check_repeated_numbers(by_rank, 2, fh1);
		if (fh2 != -1) {
			result.hand_type = HAND_TYPE::FULL_HOUSE;
			//result.scored_main_cards_mask = scored_cards_mask_rank(fh1, 3, by_rank);
			//result.scored_main_cards_mask |= scored_cards_mask_rank(fh2, 2, by_rank);

			result.scored_main_cards = get_card_ids_with_rank(fh1, 3, by_rank, cards) + get_card_ids_with_rank(fh2, 2, by_rank, cards);
			result.scored_fill_cards = get_filled_cards_ids({ k4 }, 1, by_rank, cards);
			return result;
		}
	}
	
	// FLUSH
	for (int s = 0; s < CARD_SUITS; s++) {
		if (by_suit->size() >= 5) {
			int flush_ranks[5] = { -1, -1, -1, -1, -1 };
			int smallest_rank = -1;
			for (int i = 0; i < by_suit->size(); i++) {
				if (cards[by_suit[s][i]]->rank > smallest_rank) {
					smallest_rank = cards[by_suit[s][i]]->rank;
					for (int j = 0; j < 5; j++) {
						if (flush_ranks[j] < smallest_rank) {
							flush_ranks[j] = smallest_rank;
						}
					}
				}
			}
			//uint32_t score_mask = 0;
			//for (int i = 0; i < 5; i++)
			//{
			//	score_mask |= scored_cards_mask_rank(flush_ranks[i], 1, by_rank);
			//}
			//result.scored_main_cards_mask = score_mask;

			Vector<int> score_cards_ids;
			score_cards_ids.reserve(5);
			for (int i = 0; i < 5; i++)
			{
				score_cards_ids.push_back(get_card_id_of_rank_suit(flush_ranks[i], s, by_rank, by_suit));
			}
			result.scored_main_cards = score_cards_ids;
			result.hand_type = HAND_TYPE::FLUSH;
			return result;
		}
	}

	// STRAIGHT
	uint32_t rank_mask = 0;
	for (int s = 0; s < CARD_SUITS; s++)
	{
		for (int idx : by_suit[s]) {
			const int rank = cards[idx]->rank;
			rank_mask |= (uint32_t(1) << (CARD_NUMBERS - 1 - rank)); // Mask in inverse order: 2345678...KA
		}
	}
	if (uint32_t(1) & rank_mask) {
		rank_mask |= (uint32_t(1) << CARD_NUMBERS); // If it has an AS marks it also before the 2 to for straights like A2345
	}
	for (int i = 0; i < CARD_NUMBERS; i++)
	{
		if (((uint32_t(0b11111) << i) & rank_mask) == (uint32_t(0b11111) << i)) {
			result.hand_type = HAND_TYPE::STRAIGHT;
			/*uint64_t score_mask = 0;
			for (int j = 0; j < 5; j++)
			{
				score_mask |= scored_cards_mask_rank(12 - j - i, 1, by_rank);
			}
			result.scored_main_cards_mask = score_mask;*/

			Vector<int> score_cards_ids;
			score_cards_ids.reserve(5);
			for (int j = 0; j < 5; j++)
			{
				score_cards_ids.push_back(get_card_ids_with_rank(12 - j - i, 1, by_rank, cards)[0]);
			}
			result.scored_main_cards = score_cards_ids;
			return result;
		}
	}

	// THREE OF A KIND
	const int k3 = check_repeated_numbers(by_rank, 3);
	if (k3 != -1) {
		result.hand_type = HAND_TYPE::THREE_KIND;
		//result.scored_main_cards_mask = scored_cards_mask_rank(k3, 3, by_rank);
		//result.scored_fill_cards_mask = fill_scored_cards({ k3 }, 2, by_rank);
		result.scored_main_cards = get_card_ids_with_rank(k3, 3, by_rank, cards);
		result.scored_fill_cards = get_filled_cards_ids({ k3 }, 2, by_rank, cards);
		return result;
	}

	// TWO PAIR
	const int p2big = check_repeated_numbers(by_rank, 2);
	if (p2big != -1) {
		const int p2small = check_repeated_numbers(by_rank, 2, p2big);
		if (p2small != -1) {
			result.hand_type = HAND_TYPE::TWO_PAIR;
			//result.scored_main_cards_mask = scored_cards_mask_rank(p2big, 2, by_rank);
			//result.scored_main_cards_mask |= scored_cards_mask_rank(p2small, 2, by_rank);
			//result.scored_fill_cards_mask = fill_scored_cards({ p2big, p2small }, 1, by_rank);
			result.scored_main_cards = get_card_ids_with_rank(p2big, 2, by_rank, cards) + get_card_ids_with_rank(p2small, 2, by_rank, cards);
			result.scored_fill_cards = get_filled_cards_ids({ p2big, p2small }, 1, by_rank, cards);
			return result;
		}
	}

	// ONE PAIR
	const int p1 = check_repeated_numbers(by_rank, 2);
	if (p1 != -1) {
		result.hand_type = HAND_TYPE::ONE_PAIR;
		//result.scored_main_cards_mask = scored_cards_mask_rank(p1, 2, by_rank);
		//result.scored_fill_cards_mask = fill_scored_cards({ p1 }, 3, by_rank);

		result.scored_main_cards = get_card_ids_with_rank(p1, 2, by_rank, cards);
		result.scored_fill_cards = get_filled_cards_ids({ p1 }, 3, by_rank, cards);
		return result;
	}
	
	// HIGH CARD
	for (int i = 0; i < CARD_NUMBERS; i++)
	{
		if (rank_mask & (uint32_t(1) << i)) { // Use the previously calculated mask of ranks
			result.hand_type = HAND_TYPE::HIGH_CARD;
			//result.scored_main_cards_mask = scored_cards_mask_rank(12 - i, 1, by_rank);
			//result.scored_fill_cards_mask = fill_scored_cards({ i }, 4, by_rank);

			result.scored_main_cards = get_card_ids_with_rank(12 - i, 1, by_rank, cards);
			result.scored_fill_cards = get_filled_cards_ids({ i }, 4, by_rank, cards);
			return result;
		}
	}
	return result;
}

int GameController::compare_hands(std::vector<int> players)
{
	ERR_FAIL_COND_V_MSG(game_state == nullptr, -1, "Game state is nullptr");
	std::unordered_map<int, HandResult> hand_results;
	
	//for (int player_idx : players) {

	//	//hand_results[player_idx] = evaluate_poker_hand();
	//}

	return 0;
}

void GameController::deal_initial_cards_to_players()
{
	// POR AQUI -- REPARTIR A JUGADORES 
	// IGUAL VACIAR MANOS 

	const int num_players = game_state->player_states.size();
	if (game_state->poker_deck.size() < num_players * 2) {
		ERR_FAIL();
	}

	for (int i = 0; i < game_state->player_states.size(); i++)
	{
		game_state->player_states[i]->poker_hand.push_back(pop_top_poker_card());
		game_state->player_states[i]->poker_hand.push_back(pop_top_poker_card());
	}

}

void GameController::deal_poker_phase(DEAL_POKER_PHASE phase)
{
	switch (phase)
	{
	case GameController::DEAL_POKER_PHASE::PRE_FLOP:
		break;
	case GameController::DEAL_POKER_PHASE::FLOP:
		game_state->poker_board.push_back(pop_top_poker_card());
		game_state->poker_board.push_back(pop_top_poker_card());
		game_state->poker_board.push_back(pop_top_poker_card());
		break;
	case GameController::DEAL_POKER_PHASE::TURN:
		game_state->poker_board.push_back(pop_top_poker_card());
		break;
	case GameController::DEAL_POKER_PHASE::RIVER:
		game_state->poker_board.push_back(pop_top_poker_card());
		break;
	case GameController::DEAL_POKER_PHASE::COUNT:
		break;
	default:
		break;
	}
}

void GameController::_ready()
{
	UtilityFunctions::print("PokerManager listo");
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	game_state = memnew(GameState());
	game_state->initialize_game_state();

	UtilityFunctions::print("Cartas en la baraja: ", (int)game_state->poker_deck.size());

	start_game();
}

int GameController::check_repeated_numbers(std::vector<int> *by_rank, int num_cards, int skip)
{
	for (int i = CARD_NUMBERS - 1; i >= 0; i--)
	{
		if (i == skip) continue;
		if (by_rank[i].size() >= num_cards) {
			return i;
		}
	}

	return -1;
}

uint64_t GameController::scored_cards_mask_rank(int rank, int num, std::vector<int>* by_rank)
{
	uint64_t mask = 0;
	for (int i = 0; i < num && i < by_rank[rank].size(); i++) {
		mask |= (uint64_t(1) << by_rank[rank][i]);
	}
	return mask;
}

uint64_t GameController::fill_scored_cards(std::vector<int> skip, int num, std::vector<int>* by_rank)
{
	// IMPLEMENT LOGIC ABOUT SELECTING WITH WHICH CART YOU WANT TO SCORE - Also in hands like 5_kind, straight, (also 4_kind and two_pair)
	uint64_t mask = 0;

	for (int i = CARD_NUMBERS - 1; i > 0 && num > 0; i--)
	{
		if (std::find(skip.begin(), skip.end(), i) != skip.end()) continue; // Skip that number
		if (by_rank[i].size() <= 0) continue;
		num--;
		const int idx = by_rank[i][0];
		mask |= uint64_t(1) << idx;
	}
	return mask;
}

Vector<int> GameController::get_card_ids_with_rank(int rank, int num, std::vector<int>* by_rank, Vector<Ref<PokerCard>> cards)
{
	Vector<int> card_ids;
	card_ids.resize(num);
	for (int i = 0; i < num && i < by_rank[rank].size(); i++) {
		card_ids.set(i, cards[by_rank[rank][i]]->instance_id);
	}
	return card_ids;
}

Vector<int> GameController::get_filled_cards_ids(std::vector<int> skip, int num, std::vector<int>* by_rank, Vector<Ref<PokerCard>> cards)
{
	// IMPLEMENT LOGIC ABOUT SELECTING WITH WHICH CART YOU WANT TO SCORE - Also in hands like 5_kind, straight, (also 4_kind and two_pair)
	Vector<int> card_ids;
	card_ids.resize(num);

	for (int i = CARD_NUMBERS - 1; i > 0 && num > 0; i--)
	{
		if (std::find(skip.begin(), skip.end(), i) != skip.end()) continue; // Skip that number
		if (by_rank[i].size() <= 0) continue;
		num--;
		const int idx = by_rank[i][0];
		card_ids.set(card_ids.size() - num - 1, cards[idx]->instance_id);
	}
	return card_ids;
}

int GameController::get_card_id_of_rank_suit(int rank, int suit, std::vector<int>* by_rank, std::vector<int>* by_suit)
{
	for (int i = 0; i < by_rank[rank].size(); i++)
	{
		const int card_id = by_rank[rank][i];
		if (std::find(by_suit[suit].begin(), by_suit[suit].end(), card_id) != by_suit[suit].end()) {
			return card_id;
		}
	}
	ERR_FAIL_COND_V("COULD NOT FOUND A CARD OF THAT TYPE", -1);
}

Vector<int> GameController::order_hand_results(Vector<HandResult> results)
{
	std::vector<int> by_type_hand[(int)GameController::HAND_TYPE::COUNT]; // Index of the hand results of each type, then will be ordered
	for (int i = 0; i < results.size(); i++)
	{
		const int idx = (int)results[i].hand_type;
		if (by_type_hand[idx].size() <= 0) {
			by_type_hand[idx].push_back(i);
		}
		else {
			const int size = by_type_hand[idx].size();
			for (int j = 0; j < size; j++)
			{
				int comparison = 1;
				while (comparison == 1) {
					comparison = is_hand_result_stronger(results[i], results[by_type_hand[idx][j]]);
					switch (comparison)
					{
					case -1: // The new hand is stronger than the current one, insert before it
						by_type_hand[idx].insert(by_type_hand[idx].begin() + j, i);
						break;
					case 0: // The new hand is equal to the current one, insert before it and manage tie cases
						// ────────────────────────────── MANAGE TIE CASES ────────────────────────────── //
						by_type_hand[idx].insert(by_type_hand[idx].begin() + j, i);
						break;
					case 1:
						if (j == by_type_hand[idx].size() - 1) { // Check if there are no more hands to compare, if so exit the loop and insert it at the end
							by_type_hand[idx].push_back(i);
							comparison = 2; // Exit the loop
						}
						break;
					default: // The new hand is weaker than the current one, continue to the next one
						break;
					}
				}
			}
		}
	}
	Vector<int> ordered_results;
	ordered_results.reserve(results.size());
	for (int i = 0; i < (int)GameController::HAND_TYPE::COUNT; i++)
	{
		for (int j = 0; j < by_type_hand[i].size(); j++)
		{
			ordered_results.push_back(by_type_hand[i][j]);
		}
	}

	return ordered_results;
}

// Returns -1 if result1 is stronger, 1 if result2 is stronger, 0 if they are equal
int GameController::is_hand_result_stronger(HandResult result1, HandResult result2)
{
	if (result1.hand_type > result2.hand_type) {
		return -1;
	} else if (result1.hand_type < result2.hand_type) {
		return 1;
	}

	switch (result1.hand_type) {
	case GameController::HAND_TYPE::FIVE_KIND:
	case GameController::HAND_TYPE::FOUR_KIND:
	case GameController::HAND_TYPE::THREE_KIND:
	case GameController::HAND_TYPE::ONE_PAIR:
	case GameController::HAND_TYPE::HIGH_CARD:
	case GameController::HAND_TYPE::ROYAL_FLUSH:
	case GameController::HAND_TYPE::STRAIGHT_FLUSH:
	case GameController::HAND_TYPE::FLUSH:
	case GameController::HAND_TYPE::STRAIGHT:
	case GameController::HAND_TYPE::TWO_PAIR:
		for (int i = 0; i < result1.scored_main_cards.size(); i++)
		{
			const int r1 = result1.scored_main_cards[i];
			const int r2 = result2.scored_main_cards[i];
			const int rank1 = game_state->poker_cards[r1]->rank;
			const int rank2 = game_state->poker_cards[r2]->rank;

			if (rank1 > rank2) {
				return -1;
			} else if (rank1 < rank2) {
				return 1;
			}
		}

		if (result1.scored_fill_cards.size() != result2.scored_fill_cards.size()) {
			return result1.scored_fill_cards.size() > result2.scored_fill_cards.size() ? -1 : 1;
		}

		for (int i = 0; i < result1.scored_fill_cards.size(); i++)
		{
			const int r1 = result1.scored_fill_cards[i];
			const int r2 = result2.scored_fill_cards[i];
			const int rank1 = game_state->poker_cards[r1]->rank;
			const int rank2 = game_state->poker_cards[r2]->rank;

			if (rank1 > rank2) {
				return -1;
			}
			else if (rank1 < rank2) {
				return 1;
			}
		}
		return 0;
	case GameController::HAND_TYPE::FULL_HOUSE:
	{
		HashMap<int, int> d1; // rank -> count
		HashMap<int, int> d2; // rank -> count

		for (int i = 0; i < 5; i++)
		{
			const int r1 = result1.scored_fill_cards[i];
			const int r2 = result2.scored_fill_cards[i];
			const int rank1 = game_state->poker_cards[r1]->rank;
			const int rank2 = game_state->poker_cards[r2]->rank;

			d1[rank1]++;
			d2[rank2]++;
		}

		int t1 = -1; // Rank of the trio
		int p1 = -1; // Rank of the pair
		int t2 = -1;
		int p2 = -1;

		for (const auto& [rank, count] : d1)
		{
			if (count == 3) {
				t1 = rank;
			}
			else if (count == 2) {
				p1 = rank;
			}
		}
		for (const auto& [rank, count] : d2)
		{
			if (count == 3) {
				t2 = rank;
			}
			else if (count == 2) {
				p2 = rank;
			}
		}

		if (t1 > t2) {
			return -1;
		}
		else if (t1 < t2) {
			return 1;
		}
		else {
			if (p1 > p2) {
				return -1;
			}
			else if (p1 < p2) {
				return 1;
			}
		}
		return 0;

	}
	default:
		return 0;
	}
	return 0;
}

int GameController::pop_top_poker_card()
{
	if (game_state->poker_deck.is_empty()) return -1;
	const int aux = game_state->poker_deck[0];
	game_state->poker_deck.remove_at(0);
	return aux;
}

void GameController::print_game_state()
{
	printf("────────────────────────── GAME STATE CARDS ──────────────────────────\n");
	printf("────────────────── POKER ───────────────────\n");
	printf("PLAYERS\n");
	for (int i = 0; i < game_state->player_states.size(); i++)
	{
		printf("PLAYER %d: ", game_state->player_states[i]->player_id);
		for (int card_id : game_state->player_states[i]->poker_hand) {
			Ref<PokerCard> card = game_state->poker_cards[card_id];
			String name = card->pkp_resource_name;
			printf("%s", name.utf8().get_data());
			printf("   ");
		}
		printf("\n");
	}

	printf("BOARD\n");
	for (int card_id : game_state->poker_board) {
		Ref<PokerCard> card = game_state->poker_cards[card_id];
		String name = card->pkp_resource_name;
		printf("%s", name.utf8().get_data());
		printf("   ");
	}
	printf("\n");

}

Vector<Ref<PokerCard>> GameController::transform_mask_into_cards(uint64_t mask)
{
	Vector<Ref<PokerCard>> r;
	for (int i = 0; i < 63; i++)
	{
		if ((uint64_t(1) << i) & mask) {
			r.push_back(game_state->poker_cards[i]);
		}
	}
	return r;
}
