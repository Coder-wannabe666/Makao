#include "cards.h"
#include "game.h"

void Card2::executeEffect(Game& game){
    game.forceNextPlayerToDraw(2);
}

void Card3::executeEffect(Game& game){
    game.forceNextPlayerToDraw(3);
}

void Card4::executeEffect(Game& game){
    game.stopQueue();
}

void Jack::executeEffect(Game& game){
    game.request_card();
}

void Queen::executeEffect(Game& game){
    game.all_on_queen();
}

void King_red::executeEffect(Game& game){
    game.five_forward();
}

void King_black::executeEffect(Game& game){
    game.five_backward();
}

void Ace::executeEffect(Game& game){
    game.change_color();
}

std::unique_ptr<Card> Card2::clone() const{
    return std::make_unique<Card2>(*this);
};

std::unique_ptr<Card> Card3::clone() const{
    return std::make_unique<Card3>(*this);
};

std::unique_ptr<Card> Card4::clone() const{
    return std::make_unique<Card4>(*this);
};

std::unique_ptr<Card> Jack::clone() const{
    return std::make_unique<Jack>(*this);
};

std::unique_ptr<Card> Queen::clone() const{
    return std::make_unique<Queen>(*this);
};

std::unique_ptr<Card> King_black::clone() const{
    return std::make_unique<King_black>(*this);
};

std::unique_ptr<Card> King_red::clone() const{
    return std::make_unique<King_red>(*this);
};

std::unique_ptr<Card> Ace::clone() const{
    return std::make_unique<Ace>(*this);
};

std::unique_ptr<Card> TestCard::clone() const{
    return std::make_unique<TestCard>(*this);
};