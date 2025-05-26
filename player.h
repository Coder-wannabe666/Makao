#pragma once
#include "cards.h"
#include <vector>
#include <memory>
#include <string>

using namespace std;

class Player{
    private:
    string name;
    vector<unique_ptr<Card>> cards_in_hand;
    public:

    explicit Player(string name_);
    string say_makao();
    void set_name(string new_name);
    string get_name() const;
    size_t get_hand_size() const;
    void add_to_hand(unique_ptr<Card> card);
    unique_ptr<Card> play_a_card(size_t id);
    unique_ptr<Card> get_card_by_id(size_t id);
    Card& peek_card(size_t id) const;

};