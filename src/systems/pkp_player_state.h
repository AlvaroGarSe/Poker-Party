// Alvaro Garcia Serrano
#ifndef PKP_PLAYER_STATE
#define PKP_PLAYER_STATE

#include <godot_cpp/classes/ref_counted.hpp>

using namespace godot;

class PlayerState : public RefCounted {
    GDCLASS(PlayerState, RefCounted);
public:
    uint32_t player_id;
    int chips;
    Vector<int> poker_hand; // ids of the poker cards in hand
    // Cards
    // consumables
    // items

    PlayerState() {
        player_id = 0;
        chips = 0;
	}

    PlayerState(uint32_t p_player_id, int p_chips) {
        player_id = p_player_id;
        chips = p_chips;
	}

protected:
    static void _bind_methods() {

    }

};

#endif // !PKP_PLAYER_STATE
