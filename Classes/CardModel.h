#ifndef CARD_MODEL_H
#define CARD_MODEL_H

#include <string>
#include <cmath>

enum class Suit {
    SPADE = 0,
    HEART = 1,
    CLUB = 2,
    DIAMOND = 3
};

struct CardModel {
    Suit suit;
    int rank;

    CardModel() : suit(Suit::SPADE), rank(1) {}
    CardModel(Suit s, int r) : suit(s), rank(r) {}

    std::string getRankStr() const {
        if (rank == 1) return "A";
        if (rank == 11) return "J";
        if (rank == 12) return "Q";
        if (rank == 13) return "K";
        return std::to_string(rank);
    }

    std::string getSuitStr() const {
        switch (suit) {
        case Suit::SPADE:   return "S";
        case Suit::HEART:   return "H";
        case Suit::CLUB:    return "C";
        case Suit::DIAMOND: return "D";
        }
        return "S";
    }

    std::string getId() const {
        return getSuitStr() + getRankStr();
    }

    bool canMatchWith(const CardModel& other) const {
        return std::abs(rank - other.rank) == 1;
    }

    bool operator==(const CardModel& other) const {
        return suit == other.suit && rank == other.rank;
    }
};

#endif
