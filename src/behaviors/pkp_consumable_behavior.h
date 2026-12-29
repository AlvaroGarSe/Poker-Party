// Alvaro Garcia Serrano
#ifndef PKP_POKER_CARD
#define PKP_POKER_CARD

#include <pkp_resource.h>

using namespace godot;

class PKP_PokerCard : public PKPResouce {
    GDCLASS(PKP_PokerCard, PKPResouce);
public:
    enum class Suit : int {
        SPADE,
        CLUB,
        HEART,
        DIAMOND,
        COUNT
    };  

    enum class Rank : int {
        TWO = 2,
        THREE,
        FOUR,
        FIVE,
        SIX,
        SEVEN,
        EIGHT,
        NINE,
        TEN,
        JACK,
        QUEEN,
        KING,
        ACE,
        COUNT
    };


    Suit suit;
    Rank rank;

    uint64_t modify_flags;

    PKP_PokerCard(Rank rank, Suit suit);
    PKP_PokerCard() {}

protected:
    static void _bind_methods() {

    }

};

#endif // !PKP_POKER_CARD
