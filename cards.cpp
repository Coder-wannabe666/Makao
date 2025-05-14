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