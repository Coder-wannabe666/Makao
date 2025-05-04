Makao
Bartłomiej Chojnowski
Wiktor Trawiński

Założenia:
Naszym Priorytetem jest zrobienie działającej gry w makao, chcemy zrobić możliwość gry na bota
graczy może być od 2 do 4 w tym 1 do 3 to boty, oraz zrobienie GUI

Card:
atrybuty:
value
suit
metody:
returnVal
returnSuit
set_Suit
set_Val
executeEffect

TestCard, dziedziczy po Card
klasa testowa

BasicCard, dziedziczy po Card
metody:
executeEffect

Card_2, dziedziczy po Card
metody:
add_2

Card_3, dziedziczy po Card
metody:
add_3

Card_4, dziedziczy po Card
metody:
stop

Jack, dziedziczy po Card
metody:
request

Queen, dziedziczy po Card
metody:
cancel

King_Red, dziedziczy po Card
metody:
add_5_forward

King_Black, dziedziczy po Card
metody:
add_5_backward

Ace, dziedziczy po Card
metody:
change_color

Card_stack:
atrybuty:
current_cards
metody:
setter całej tablicy
getter całej tablicy
add_card
delete_by_id
getter karty konkretnej

Player:
atrybuty:
cards_in_hand
name
metody:
say_makao
set_name
get_name
get_hand_size
add_to_hand
play_a_card

Game:
atrybuty:
players
stack
metody:
start_game
forceNextPlayerToDraw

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
Frontend:
Rozszerzenie klasy Game
Wyświetlenie karty
Wyświetlenie stosu
Wyświetlenie kart na ręce
Upgrade Wizualny

Milestones:
Możliwość rozegrania gry
Możliowość rozegrania gry z GUI

1-Kier
2-Karo
3-Trefl
4-Pik
