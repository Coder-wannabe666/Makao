#pragma once
#include "card.h"
#include "game.h"

template <int Value, Suit SuitType>
class BasicCard : public Card {
    static_assert(Value >= 5 && Value <= 10, "BasicCard value must be between 5 and 10");
    public:
    BasicCard() : Card(SuitType, Value) {}
    void executeEffect(class Game& game) override {}
};

class Card2 : public Card{
    public:
        Card2(Suit s) : Card(s, 2) {}
        void executeEffect(Game& game) override;
        void set_Val(int val) = delete;
};

class TestCard : public Card {
    public:
        TestCard(Suit s, int v) : Card(s, v) {}
        void executeEffect(Game& game) override {}
};

class Card3: Card{
    public:
        Card3(Suit s) : Card(s, 3){}
        void executeEffect(Game& game) override {}
        void set_Val(int val) = delete;
};


class Card4: Card{
    public:
        Card4(Suit s) : Card(s, 4){}
        void executeEffect(Game& game) override {}
        void set_Val(int val) = delete;
};

class Jack: Card{
    public:
        Jack(Suit s) : Card(s, 11) {};
        void executeEffect(Game& game) override {}
        void set_Val(int val) = delete;

};

class Queen: Card{
    public:
        Queen(Suit s) : Card(s, 12) {};
        void executeEffect(Game& game) override {}
        void set_Val(int val) = delete;

};

class King: Card{
    public:
        King(Suit s) : Card(s, 13) {};
        void set_Val(int val) = delete;

};

class King_red: King{
    public:
        void executeEffect(Game& game) override {};
};

class King_black: King{
    public:
        void executeEffect(Game& game) override {};
};

class Ace: Card{
    public:
        Ace(Suit s) : Card(s, 1) {};
        void executeEffect(Game& game) override {};
};
