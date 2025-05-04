#pragma once
#include "cards.h"
#include "game.h"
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
    size_t get_hand_size();
    void add_to_hand(unique_ptr<Card> card);
    unique_ptr<Card> play_a_card(int id);

};