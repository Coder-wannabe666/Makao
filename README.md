Makao
Bartłomiej Chojnowski
Wiktor Trawiński

Założenia:
Naszym Priorytetem jest zrobienie działającej gry w makao, chcemy zrobić możliwość gry na bota
graczy może być od 2 do 4 w tym 1 do 3 to boty, oraz zrobienie GUI

Card:
atrybuty:
int value - Wartość od 1 do 13, 1 As 2-10 analogicznie do kart, 11 walet, 12 Królowa, 13 Król
Suit suit - 1-Kier 2-Karo 3-Trefl 4-Pik
metody:
int returnVal() - zwraca wartość karty
Suit returnSuit() - zwraca suit
void set_Suit(Suit suit_set) - ustawia suit
void set_Val(int value) - ustawia wartość karty
virtual void executeEffect(class Game& game) = 0 - wywołuje efekt
virtual std::unique_ptr<Card> clone() const = 0; - klonuje pointer

TestCard, dziedziczy po Card
klasa testowa
void executeEffect(Game& game) override {} -pusty execute effect
std::unique_ptr<Card> TestCard::clone() const{
    return std::make_unique<TestCard>(*this);
}; - klonuje pointer

BasicCard, dziedziczy po Card
template <int Value, Suit SuitType> - template do tworzenia BasicCard
Value od 5 do 10
metody:
void executeEffect(class Game& game) override {} - pusty execute effect
std::unique_ptr<Card> BasicCard::clone() const{
    return std::make_unique<TestCard>(*this);
}; - klonuje pointer

Card_2, dziedziczy po Card
Value = 2
metody:
void Card2::executeEffect(Game& game){
    game.forceNextPlayerToDraw(2);
} - wywołanie forceNextPlayerToDraw
void set_Val(int val) = delete;
std::unique_ptr<Card> Card2::clone() const{
    return std::make_unique<Card2>(*this);
}; - klonuje pointer


Card_3, dziedziczy po Card
Value = 3
metody:
void Card3::executeEffect(Game& game){
    game.forceNextPlayerToDraw(3);
}
std::unique_ptr<Card> Card3::clone() const{
    return std::make_unique<Card3>(*this);
}; - klonuje pointer

Card_4, dziedziczy po Card
Value = 4
metody:
void Card4::executeEffect(Game& game){
    game.StopQueue();
}
std::unique_ptr<Card> Card4::clone() const{
    return std::make_unique<Card4>(*this);
}; - klonuje pointer

Jack, dziedziczy po Card
Value = 11
metody:
void Jack::executeEffect(Game& game){
    game.request_card();
}
std::unique_ptr<Card> Jack::clone() const{
    return std::make_unique<Jack>(*this);
}; - klonuje pointer

Queen, dziedziczy po Card
Value = 12
metody:
void Queen::executeEffect(Game& game){
    game.all_on_queen();
}
std::unique_ptr<Card> Queen::clone() const{
    return std::make_unique<Queen>(*this);
}; - klonuje pointer

King, dziedziczy po Card
Value = 13

King_Red, dziedziczy po King
metody:
void King_red::executeEffect(Game& game){
    game.five_forward();
}
std::unique_ptr<Card> King_red::clone() const{
    return std::make_unique<King_red>(*this);
}; - klonuje pointer

King_Black, dziedziczy po King
metody:
void King_black::executeEffect(Game& game){
    game.five_backward();
}
std::unique_ptr<Card> King_black::clone() const{
    return std::make_unique<King_black>(*this);
}; - klonuje pointer

Ace, dziedziczy po Card
metody:
void Ace::executeEffect(Game& game){
    game.change_color();
}
std::unique_ptr<Card> Ace::clone() const{
    return std::make_unique<Ace>(*this);
}; - klonuje pointer

Card_stack:
atrybuty:
vector<unique_ptr<Card>> cards_in_stack - karty na stosie
metody:
void setCardStack(vector<unique_ptr<Card>> array_) - ustawia karty na stosie na konkretny vector
vector<unique_ptr<Card>> getCardStack() - zwraca stos kart
void add_card(unique_ptr<Card> card) - dodaje kartę na stos
unique_ptr<Card> delete_by_id(int id) - usuwanie karty z  stosu kart po id
unique_ptr<Card> get_card_by_id(int id) - zwracanie karty z stosu po ID
size_t get_stack_size() const - zwraca wielkość stosu
unique_ptr<Card> delete_from_the_top() - usuwanie karty z góry stosu kart

Player:
atrybuty:
vector<unique_ptr<Card>> cards_in_hand - karty na ręce
string name - nazwa gracza
metody:
string say_makao() - zwraca string mówiący makao z nazwą gracza
void set_name(string new_name) - ustawia name
string get_name() const - zwraca name
size_t get_hand_size() - zwraca ilość kart na ręce
void add_to_hand(unique_ptr<Card> card) - dodaje kartę do ręki
unique_ptr<Card> play_a_card(int id) - zwraca zagraną kartę oraz usuwa ją z ręki

Game:
atrybuty:
players
stack
metody:
start_game
int forceNextPlayerToDraw(int cards);
void StopQueue();
void all_on_queen();
void five_forward();
void five_backward();
void change_color();

Wyjątki:
InvalidCardValueException - Zła wartość karty
InvalidSuitException - Zły suit

Podział obowiązków:
Backend: Bartłomiej Chojnowski
Frontend: Wiktor Trawiński

Zestaw Zadań do wykonania:
Backend:
Zrobienie klasy Card
Zrobienie wstępnej klasy Game
Zrobienie wstępnej klasy Player
Zrobienie wstępnej klasy Cardstack
Dodanie róznych klas dziedziczących po Card
Uzupełnienie Player i Cardstack
Rozszerzenie klasy Game
Frontend:
Rozszerzenie klasy Game
Wyświetlenie karty
Wyświetlenie stosu
Wyświetlenie kart na ręce
Upgrade Wizualny

Milestones:
Możliwość rozegrania gry
Możliowość rozegrania gry z GUI


