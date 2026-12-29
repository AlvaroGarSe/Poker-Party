// Alvaro Garcia Serrano
#ifndef PKP_GAME_STATE
#define PKP_GAME_STATE

#include <godot_cpp/classes/ref_counted.hpp>
#include <resources/pkp_poker_card.h>
#include "pkp_player_state.h"
#include "godot_cpp/classes/random_number_generator.hpp"

using namespace godot;

class GameState : public RefCounted {
    GDCLASS(GameState, RefCounted);
public:
    Ref<RandomNumberGenerator> rng = nullptr;

    Vector<Ref<PlayerState>> player_states;
    //Vector<Ref<PokerCard>> poker_deck;
	HashMap<int, Ref<PokerCard>> poker_cards; // instance_id -> card
    // Save the ids of the poker cards
    Vector<int> poker_deck;
    Vector<int> poker_board;
    Vector<int> poker_discard;

    int next_card_id = 0;

    int round;
    int stage;

    void initialize_poker_deck();

    const inline void shuffle_deck(Vector<int>& deck);

    void initialize_game_state();

protected:
    static void _bind_methods() {

    }

};

#endif // !PKP_GAME_STATE
