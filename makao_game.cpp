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
        makao.print_actions();
        int action;
        cin >> action;
        if(action < 1 || action > 3){
            cout << "Zła akcja. Wybierz jeszcze raz\n";
            continue;
        }
        else if(action == 2){
            makao.draw_card();
            if(makao.request == 0){
                makao.change_current_card();
            }
            makao.next_player();
        }
        else if(action == 3){
            if(makao.get_current_player().get_hand_size() == 1){
                makao.get_current_player().say_makao();
            }
            else cout << "Nie masz jednej karty.\n";
        }
        else{
            cout << "Którą kartę chcesz zagrać:\n";
            makao.print_active_player_hand();
            int card_number;
            cin.clear();
            cin >> card_number;
            if(card_number == makao.get_current_player().get_hand_size() + 1){
                continue;
            }
            else if(card_number < 1 || card_number > makao.get_current_player().get_hand_size()){
                cout << "Nie masz takiej karty\n";
                continue;
            }
            else{
                Card& preview = makao.get_current_player().peek_card(card_number - 1);
                if (makao.play_card(preview)){
                    unique_ptr<Card> card = makao.get_current_player().play_a_card(card_number - 1);
                    makao.stack.add_card(move((card)));
                    if(makao.request == 0){
                        makao.change_current_card();
                    }
                    makao.stack.getCardStack().back()->executeEffect(makao);
                    makao.next_player();
                }
                else{
                    cout << "Nie możesz zagrać tej karty\n";
                };
            }
            
        }
    }
    unique_ptr<Player> winner = move(makao.players[(makao.current_player_index - 1 + players.size()) % players.size()]);
    cout << "Gratulacje wygrywa gracz " << winner->get_name();
    return 0;
}