#include <iostream>
#include <string>
#include <vector>
#include "game.h"

using namespace std;

int main() {
    cout << "Witaj w Makao!\n";
    int number_of_players = 0;
    while(number_of_players < 2 || number_of_players > 4){
        cout << "Podaj liczbę graczy od 2 do 4:\n";
        cin >> number_of_players;
        if(number_of_players < 2 || number_of_players > 4){
            cout << "Podano złą liczbe graczy.\n";
        }
    }
    vector<unique_ptr<Player>> players;
    for(int i = 1; i <= number_of_players; ++i) {
        string name;
        cout << "Podaj imię gracza nr " << i << ": ";
        cin >> name;
        players.push_back(make_unique<Player>(name));
    }
    Game makao;
    makao.startGame(move(players));
    while(makao.state_of_game == 0){
        int number_of_actions = makao.print_actions();
        int action;
        cin >> action;
        if(action < 0 || action > number_of_actions){
            cout << "Zła akcja. Wybierz jeszcze raz\n";
            makao.print_actions();
        }
        else if(action == 0){
            makao.is_finished();
            makao.next_player();
            continue;
        }
        else if(action == number_of_actions - 1){
            makao.draw_card();
            makao.next_player();
        }
        else if(action == number_of_actions){
            if(makao.players[makao.current_player_index]->get_hand_size() == 1){
                makao.players[makao.current_player_index]->say_makao();
            }
            else cout << "Nie masz jednej karty.\n";
        }
        else{
            Card& preview = makao.players[makao.current_player_index]->peek_card(action - 1);
            if (makao.play_card(preview)){
                unique_ptr<Card> card = makao.players[makao.current_player_index]->play_a_card(action - 1);
                makao.stack.add_card(move((card)));
                makao.stack.getCardStack().back()->executeEffect(makao);
            }
            else cout << "Nie możesz zagrać tej karty\n";
        }
    }
}