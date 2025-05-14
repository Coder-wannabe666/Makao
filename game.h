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
        CardStack cardstack;

        int forceNextPlayerToDraw(int cards);
        void stopQueue();
        void request_card();
        void all_on_queen();
        void five_forward();
        void five_backward();
        void change_color();
};