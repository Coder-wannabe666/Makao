#pragma once
#include "card.h"
#include "game.h"

template <int Value, Suit SuitType>
class BasicCard : public Card {
    static_assert(Value >= 5 && Value <= 10 || Value == 13, "BasicCard value must be between 5 and 10");
    public:
    BasicCard() : Card(SuitType, Value) {}
    void executeEffect(Game& game) override {}
    std::unique_ptr<Card> clone() const override{
        return std::make_unique<BasicCard>(*this);
    };
};

class Card2 : public Card{
    public:
        Card2(Suit s) : Card(s, 2) {}
        void executeEffect(Game& game) override;
        void set_Val(int val) = delete;
        std::unique_ptr<Card> clone() const override;
};

class TestCard : public Card {
    public:
        TestCard(Suit s, int v) : Card(s, v) {}
        void executeEffect(Game& game) override{};
        std::unique_ptr<Card> clone() const override;
};

class Card3: public Card{
    public:
        Card3(Suit s) : Card(s, 3){}
        void executeEffect(Game& game) override;
        void set_Val(int val) = delete;
        std::unique_ptr<Card> clone() const override;
};


class Card4: public Card{
    public:
        Card4(Suit s) : Card(s, 4){}
        void executeEffect(Game& game) override;
        void set_Val(int val) = delete;
        std::unique_ptr<Card> clone() const override;
};

class Jack: public Card{
    public:
        Jack(Suit s) : Card(s, 11) {};
        void executeEffect(Game& game) override;
        void set_Val(int val) = delete;
        std::unique_ptr<Card> clone() const override;
};

class Queen: public Card{
    public:
        Queen(Suit s) : Card(s, 12) {};
        void executeEffect(Game& game) override;
        void set_Val(int val) = delete;
        std::unique_ptr<Card> clone() const override;
};

class King: public Card{
    public:
        King(Suit s) : Card(s, 13) {};
        void set_Val(int val) = delete;
};

class King_red: public King{
    public:
        King_red() : King(Suit::Kier) {}
        void executeEffect(Game& game) override;
        std::unique_ptr<Card> clone() const override;
};

class King_black: public King{
    public:
        King_black() : King(Suit::Pik) {}
        void executeEffect(Game& game) override;
        std::unique_ptr<Card> clone() const override;
};

class Ace: public Card{
    public:
        Ace(Suit s) : Card(s, 1) {};
        void executeEffect(Game& game) override;
        std::unique_ptr<Card> clone() const override;
};
