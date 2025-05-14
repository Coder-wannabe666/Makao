#include "cards.h"
#include "vector"
#include "memory"
#include "card_stack.h"

using namespace std;

void CardStack::setCardStack(vector<unique_ptr<Card>> array_){
    this->cards_in_stack = move(array_);
}

vector<unique_ptr<Card>> CardStack::getCardStack(){
    return move(this->cards_in_stack);
}

void CardStack::add_card(unique_ptr<Card> card){
    this->cards_in_stack.push_back(move(card));
}

unique_ptr<Card> CardStack::delete_by_id(int id){
    if(id >= get_stack_size() || id < 0){
        throw invalid_argument("Id is not correct");
    }
    auto it = cards_in_stack.begin() + id;
    unique_ptr<Card> card = move(*it);
    cards_in_stack.erase(it);
    return card;
}

unique_ptr<Card> CardStack::get_card_by_id(int id){
    auto it = cards_in_stack.begin() + id;
    unique_ptr<Card> card = move(*it);
    return card;
}

size_t CardStack::get_stack_size() const{
    return this->cards_in_stack.size();
}

unique_ptr<Card> CardStack::delete_from_the_top(){
    auto it = cards_in_stack.begin();
    unique_ptr<Card> card = move(*it);
    cards_in_stack.erase(it);
    return card;
}
