// Alvaro Garcia Serrano
#ifndef PKP_POKER_CARD
#define PKP_POKER_CARD

#include "pkp_instance_resource.h"

#define PKP_SPADES_IDX      0
#define PKP_HEARTS_IDX      1
#define PKP_DIAMONDS_IDX    2
#define PKP_CLUBS_IDX       3
#define PKP_SPADES_MASK     (1ULL << PKP_SPADES_IDX)
#define PKP_HEARTS_MASK     (1ULL << PKP_HEARTS_IDX)
#define PKP_DIAMONDS_MASK   (1ULL << PKP_DIAMONDS_IDX)
#define PKP_CLUBS_MASK      (1ULL << PKP_CLUBS_IDX)


using namespace godot;

class PokerCard : public PKPInstanceResource {
    GDCLASS(PokerCard, PKPInstanceResource);
public:
    enum Rank : int {
        TWO = 0,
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

    uint8_t suit;
    Rank rank;

    uint64_t modify_flags;

    PokerCard() {}
    PokerCard(Rank rank, uint8_t suit_mask);

protected:
    static void _bind_methods() {

    }

};

#endif // !PKP_POKER_CARD
