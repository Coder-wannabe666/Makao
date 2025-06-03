#pragma once
#include <iostream>
#include "card.h"
#include "cards.h"
#include <vector>
#include <memory>
#include "player.h"
#include "card_stack.h"

using namespace std;

class Game{
    public:
        vector<unique_ptr<class Player>> players;
        CardStack deck;
        CardStack stack;
        int current_player_index;
        int current_value;
        Suit current_suit;
        int state_of_game;
        int request = 0;

        void startGame(vector<unique_ptr<class Player>>&& players_tab);
        void forceNextPlayerToDraw(int cards);
        void stopQueue();
        void request_card();
        void all_on_queen();
        void five_forward();
        void five_backward();
        void change_color();
        void reshuffle();
        bool play_card(Card& card);
        void is_finished();
        void print_active_player_hand();
        void print_active_card();
        void print_actions();
        void next_player();
        void draw_card();
        Player& get_current_player();
        void change_current_card();
};