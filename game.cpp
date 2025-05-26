#include "game.h"
#include <iostream>
#include "player.h"

using namespace std;


void Game::startGame(vector<unique_ptr<class Player>>&& players_tab) {
    players = move(players_tab);
    deck.setCardStack({});
    stack.setCardStack({});
    state_of_game = 0;

//    for (int val = 5; val <= 10; ++val) {
//        for (int s = 1; s <= 4; ++s) {
//            Suit suit = static_cast<Suit>(s);
//           deck.add_card(make_unique<BasicCard<int, Suit>>(val, suit));
//        }
//    }
    std::vector<std::unique_ptr<Card>> cards;

    for (int suit = 1; suit <= 4; ++suit) {
        for (int value = 5; value <= 10; ++value) {
            switch (suit) {
                case 1:
                    switch (value) {
                        case 5: cards.push_back(std::make_unique<BasicCard<5, Suit::Kier>>()); break;
                        case 6: cards.push_back(std::make_unique<BasicCard<6, Suit::Kier>>()); break;
                        case 7: cards.push_back(std::make_unique<BasicCard<7, Suit::Kier>>()); break;
                        case 8: cards.push_back(std::make_unique<BasicCard<8, Suit::Kier>>()); break;
                        case 9: cards.push_back(std::make_unique<BasicCard<9, Suit::Kier>>()); break;
                        case 10: cards.push_back(std::make_unique<BasicCard<10, Suit::Kier>>()); break;
                    }
                    break;
                case 2:
                    switch (value) {
                        case 5: cards.push_back(std::make_unique<BasicCard<5, Suit::Karo>>()); break;
                        case 6: cards.push_back(std::make_unique<BasicCard<6, Suit::Karo>>()); break;
                        case 7: cards.push_back(std::make_unique<BasicCard<7, Suit::Karo>>()); break;
                        case 8: cards.push_back(std::make_unique<BasicCard<8, Suit::Karo>>()); break;
                        case 9: cards.push_back(std::make_unique<BasicCard<9, Suit::Karo>>()); break;
                        case 10: cards.push_back(std::make_unique<BasicCard<10, Suit::Karo>>()); break;
                    }
                    break;
                case 3:
                    switch (value) {
                        case 5: cards.push_back(std::make_unique<BasicCard<5, Suit::Trefl>>()); break;
                        case 6: cards.push_back(std::make_unique<BasicCard<6, Suit::Trefl>>()); break;
                        case 7: cards.push_back(std::make_unique<BasicCard<7, Suit::Trefl>>()); break;
                        case 8: cards.push_back(std::make_unique<BasicCard<8, Suit::Trefl>>()); break;
                        case 9: cards.push_back(std::make_unique<BasicCard<9, Suit::Trefl>>()); break;
                        case 10: cards.push_back(std::make_unique<BasicCard<10, Suit::Trefl>>()); break;
                    }
                    break;
                case 4:
                    switch (value) {
                        case 5: cards.push_back(std::make_unique<BasicCard<5, Suit::Pik>>()); break;
                        case 6: cards.push_back(std::make_unique<BasicCard<6, Suit::Pik>>()); break;
                        case 7: cards.push_back(std::make_unique<BasicCard<7, Suit::Pik>>()); break;
                        case 8: cards.push_back(std::make_unique<BasicCard<8, Suit::Pik>>()); break;
                        case 9: cards.push_back(std::make_unique<BasicCard<9, Suit::Pik>>()); break;
                        case 10: cards.push_back(std::make_unique<BasicCard<10, Suit::Pik>>()); break;
                    }
                    break;
            }
        }
    }
    cards.push_back(make_unique<BasicCard<13, Suit::Karo>>());
    cards.push_back(make_unique<BasicCard<13, Suit::Trefl>>());
    deck.setCardStack(move(cards));

    for (int s = 1; s <= 4; ++s) {
        Suit suit = static_cast<Suit>(s);
        deck.add_card(make_unique<Card2>(suit));
        deck.add_card(make_unique<Card3>(suit));
        deck.add_card(make_unique<Card4>(suit));
        deck.add_card(make_unique<Jack>(suit));
        deck.add_card(make_unique<Queen>(suit));
        if (suit == Suit::Kier){
            deck.add_card(make_unique<King_red>());
        }
        else if(suit == Suit::Pik){
            deck.add_card(make_unique<King_black>());
        }
        deck.add_card(make_unique<Ace>(suit));
    }

    deck.shuffle_stack();

    int cards_per_player = 5;
    for (int i = 0; i < cards_per_player; ++i) {
        for (auto& player : players) {
            if (deck.get_stack_size() != 0) {
                player->add_to_hand(std::move(*deck.getCardStack().begin()));
                deck.delete_from_the_top();
            }
        }
    }
    if (deck.getCardStack().empty()) reshuffle();
    stack.add_card(move(deck.getCardStack().back()));
    deck.delete_from_the_top();
    current_suit = stack.getCardStack().back()->returnSuit();
    current_value = stack.getCardStack().back()->returnVal();

    current_player_index = 0;
}


void Game::forceNextPlayerToDraw(int cards){
    int index = (current_player_index == players.size()) ? 0 : current_player_index + 1;
    for (int i = 1; i <= cards; ++i){
        if (deck.getCardStack().empty()) reshuffle();
        players[index]->add_to_hand(move(*deck.getCardStack().begin()));
        deck.delete_from_the_top();
    }
}

void Game::stopQueue(){
    current_player_index = (current_player_index == players.size()) ? 0 : current_player_index + 1;
}

void Game::request_card(){

};


void Game::all_on_queen(){
    current_value = 12;
};

void Game::five_forward(){
    int index = (current_player_index == players.size()) ? 0 : current_player_index + 1;
    for (int i = 1; i <= 5; ++i){
        if (deck.getCardStack().empty()) reshuffle();
        players[index]->add_to_hand(std::move(*deck.getCardStack().begin()));
        deck.delete_from_the_top();
    }
};

void Game::five_backward(){
    int index = (current_player_index == 0) ? players.size() : current_player_index - 1;
    for (int i = 1; i <= 5; ++i){
        if (deck.getCardStack().empty()) reshuffle();
        players[index]->add_to_hand(std::move(*deck.getCardStack().begin()));
        deck.delete_from_the_top();
    }
};

void Game::change_color(){
    int suit;
    std::cout << "Choose suit: Kier(1), Karo(2), Trefl(3), Pik(4)\n";
    std::cin >> suit;
    if (suit < 1 || suit > 4){
        throw InvalidSuitException();
    }
    current_value = 0;
    current_suit = Suit(suit);
};

void Game::reshuffle(){
    for(int i = 1; i < stack.get_stack_size(); ++i){
        deck.add_card(stack.get_card_by_id(0));
        stack.delete_from_the_top();
    }
    deck.shuffle_stack();
}

bool Game::play_card(Card& card){
    return card.returnVal() == current_value ||
    card.returnSuit() == current_suit ||
    card.returnVal() == 12 ||
    current_value == 12;
}

void Game::is_finished(){
    if(players[current_player_index]->get_hand_size() == 0){
        state_of_game = 1;
    }
}

void Game::print_active_player_hand() {
    Player& player = *players[current_player_index];
    cout << "Karty gracza " << player.get_name() << ":\n";

    for (size_t i = 1; i <= player.get_hand_size(); ++i) {
        const auto& card = player.get_card_by_id(i-1);
        cout << i << ". " << card->valueToString() << " " << card->suitToString() << "\n";
    }
}

void Game::print_active_card(){
    cout << "Karta na stole: " << stack.getCardStack().back()->valueToString()
        << " " << stack.getCardStack().back()->suitToString() << "\n";
}

int Game::print_actions(){
    cout << "-------------------\n";
    print_active_card();
    cout << "0. Zakończ turę\n";
    print_active_player_hand();
    int number = players[current_player_index]->get_hand_size();
    int draw = number + 1;
    int sayMakao = number + 2;
    cout << draw << ". Dobierz kartę\n";
    cout << sayMakao << ". Powiedz makao\n";
    return sayMakao;
}

void Game::next_player(){
    current_player_index = (current_player_index == players.size()) ? 0 : current_player_index + 1;
}

void Game::draw_card(){
    if (deck.getCardStack().empty()) reshuffle();
    players[current_player_index]->add_to_hand(move(*deck.getCardStack().begin()));
    deck.delete_from_the_top();
}