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