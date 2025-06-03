#pragma once
#include <iostream>
#include <stdexcept>
#include <memory>

using namespace std;

enum class Suit { Kier = 1, Karo = 2, Trefl = 3, Pik = 4 };

class InvalidCardValueException : public std::exception {
    public:
        const char* what() const noexcept override;
    };

class InvalidSuitException : public std::exception {
    public:
        const char* what() const noexcept override;
    };

class Card
{
protected:
    Suit suit;
    int value;
public:
    virtual ~Card() = default;
    Card(Suit suit_, int val);
    Card(const Card&) = default;
    Card& operator=(const Card&) = default;
    Card(Card&&) = default;
    Card& operator=(Card&&) = default;

    int returnVal();
    Suit returnSuit();

    void set_Suit(Suit suit_set);
    void set_Val(int value);

    virtual void executeEffect(class Game& game) = 0;
    virtual std::unique_ptr<Card> clone() const = 0;

    string valueToString() const;
    string suitToString() const;
    string toString() const;
};


