#include "cards.h"
#include "game.h"

void Card2::executeEffect(Game& game){
    game.forceNextPlayerToDraw(2);
}