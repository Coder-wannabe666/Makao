#include <iostream>
#include "card.h"
#include <stdexcept>
#include <memory>

using namespace std;

const char* InvalidCardValueException::what() const noexcept {
    return "Invalid card value";
}

const char* InvalidSuitException::what() const noexcept {
    return "Invalid suit correct: Kier(1), Karo(2), Trefl(3), Pik(4).";
}

Card::Card(Suit suit_, int val)
:value(val), suit(suit_)
{
    if(value < 1 || value > 13){
        throw InvalidCardValueException();
    }
    if (suit_ != Suit::Kier && suit_ != Suit::Karo &&
        suit_ != Suit::Trefl && suit_ != Suit::Pik) {
        throw InvalidSuitException();
    }
}

int Card::returnVal(){
    return value;
}

Suit Card::returnSuit(){
    return suit;
}

void Card::set_Suit(Suit suit_set){
    if (suit_set != Suit::Kier && suit_set != Suit::Karo &&
        suit_set != Suit::Trefl && suit_set != Suit::Pik) {
        throw InvalidSuitException();
    }
    this->suit = suit_set;
}

void Card::set_Val(int val) {
    if (val < 1 || val > 13) {
        throw InvalidCardValueException();
    }
    this->value = val;
}

string Card::valueToString() const {
    switch(value) {
        case 1: return "As";
        case 11: return "Walet";
        case 12: return "Dama";
        case 13: return "Król";
        default: return std::to_string(value);
    }
}

string Card::suitToString() const {
    switch(suit) {
        case Suit::Karo: return "Karo";
        case Suit::Kier: return "Kier";
        case Suit::Pik: return "Pik";
        case Suit::Trefl: return "Trefl";
        default: return "Unknown";
    }
}

string Card::toString() const{
    return valueToString() + " " + suitToString();
}