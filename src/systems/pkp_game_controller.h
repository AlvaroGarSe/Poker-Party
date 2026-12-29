// Alvaro Garcia Serrano
#ifndef PKP_GAME_CONTROLLER
#define PKP_GAME_CONTROLLER

#include <godot_cpp/classes/node.hpp>
#include "pkp_game_state.h"
#include <vector>

#define CARD_NUMBERS 13
#define CARD_SUITS 4

using namespace godot;

// TODO:
//		- STRAIGHTS probablemente vayan mal con escaleras con As seguido del dos

class GameController : public Node {
    GDCLASS(GameController, Node);
public:
	enum class HAND_TYPE {
		FIVE_KIND,
		ROYAL_FLUSH,
		STRAIGHT_FLUSH,
		FOUR_KIND,
		FULL_HOUSE,
		FLUSH,
		STRAIGHT,
		THREE_KIND,
		TWO_PAIR,
		ONE_PAIR,
		HIGH_CARD,
		COUNT
	};

	enum class DEAL_POKER_PHASE {
		PRE_FLOP,
		FLOP,
		TURN,
		RIVER,
		COUNT
	};

	struct HandResult {
		HAND_TYPE hand_type = HAND_TYPE::COUNT;
		//uint64_t scored_main_cards_mask = 0; // Probablemente habra que cambiar a un vector de ids
		//uint64_t scored_fill_cards_mask = 0;

		Vector<int> scored_main_cards;
		Vector<int> scored_fill_cards;

		HandResult() {}
	};


    Ref<GameState> game_state = nullptr;

    void start_game();

	HandResult evaluate_poker_hand(Vector<Ref<PokerCard>> cards);
	int compare_hands(std::vector<int> players);

    // ─────────────── POKER FUNCTIONALITY ─────────────── //
    //void initialize_poker_deck();
	void deal_initial_cards_to_players();
	void deal_poker_phase(DEAL_POKER_PHASE phase);

    void _ready() override;

private:
	// Functions to check poker hands
	int check_repeated_numbers(std::vector<int> *by_rank, int num_cards, int skip = -1);
	uint64_t scored_cards_mask_rank(int rank, int num, std::vector<int>* by_rank);
	uint64_t fill_scored_cards(std::vector<int> skip, int num, std::vector<int>* by_rank);
	Vector<int> get_card_ids_with_rank(int rank, int num, std::vector<int>* by_rank, Vector<Ref<PokerCard>> cards);
	Vector<int> get_filled_cards_ids(std::vector<int> skip, int num, std::vector<int>* by_rank, Vector<Ref<PokerCard>> cards);
	int get_card_id_of_rank_suit(int rank, int suit, std::vector<int>* by_rank, std::vector<int>* by_suit);

	Vector<int> order_hand_results(Vector<HandResult> results);
	int is_hand_result_stronger(HandResult result1, HandResult result2); // -1 = first is stronger, 0 = equal, 1 = second is stronger

	int pop_top_poker_card();
	// Helpers
	void print_game_state();
	Vector<Ref<PokerCard>> transform_mask_into_cards(uint64_t mask); // ONLY FOR POKER CARDS

protected:
    static void _bind_methods() {

    }

};

#endif // !PKP_GAME_CONTROLLER
