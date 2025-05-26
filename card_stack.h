#pragma once
#include "cards.h"
#include "vector"
#include "memory"
#include "card.h"

class CardStack{
    private:
        vector<unique_ptr<Card>> cards_in_stack;
    public:
        void setCardStack(vector<unique_ptr<Card>> array_);
        vector<unique_ptr<Card>> getCardStack();
        void add_card(unique_ptr<Card> card);
        unique_ptr<Card> delete_by_id(int id);
        unique_ptr<Card> get_card_by_id(int id);
        size_t get_stack_size() const;
        unique_ptr<Card> delete_from_the_top();
        void shuffle_stack();
};