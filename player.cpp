#include <iostream>
#include "player.h"

using namespace std;

Player::Player(string name_)
: name(name_)
{
};

string Player::say_makao(){
    return this->get_name() + " says: Makao!!!!\n";
};

void Player::set_name(string new_name){
    this->name = new_name;
}

string Player::get_name() const{
    return this->name;
}

void Player::add_to_hand(unique_ptr<Card> card){
    this->cards_in_hand.push_back(move(card));
}

unique_ptr<Card> Player::play_a_card(size_t id){
    if (id >= this->get_hand_size()) {
        throw out_of_range("Wrong id");
    }
    auto it = cards_in_hand.begin() + id;
    unique_ptr<Card> card = move(*it);
    cards_in_hand.erase(it);
    return card;
}

size_t Player::get_hand_size() const{
    return cards_in_hand.size();
}

unique_ptr<Card> Player::get_card_by_id(size_t id){
    auto it = cards_in_hand.begin() + id;
    unique_ptr<Card> card = (*it)->clone();
    return card;
}

Card& Player::peek_card(size_t id) const {
    return *cards_in_hand.at(id);
}
