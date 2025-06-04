#include <gtest/gtest.h>
#include <iostream>
#include "card.h"
#include <stdexcept>
#include "cards.h"
#include "game.h"
#include "player.h"
#include "card_stack.h"

using namespace std;

TEST(BasicCardTest, InitializationAndDefaults) {
    BasicCard<5, Suit::Kier> card;
    ASSERT_EQ(card.returnVal(), 5);
    ASSERT_EQ(card.returnSuit(), Suit::Kier);

    Game mockGame;
    EXPECT_NO_THROW(card.executeEffect(mockGame));
}

TEST(BasicCardTest, TemplateParametersVariations) {
    BasicCard<10, Suit::Pik> card1;
    ASSERT_EQ(card1.returnVal(), 10);
    ASSERT_EQ(card1.returnSuit(), Suit::Pik);

    BasicCard<5, Suit::Trefl> card2;
    ASSERT_EQ(card2.returnVal(), 5);
}

TEST(CardExceptionsTest, InvalidValueOnCreation) {
    EXPECT_THROW(TestCard(Suit::Kier, 0), InvalidCardValueException);
    EXPECT_THROW(TestCard(Suit::Karo, 14), InvalidCardValueException);
}

TEST(CardExceptionsTest, InvalidSuitOnCreation) {
    EXPECT_THROW(TestCard(static_cast<Suit>(0), 5), InvalidSuitException);
    EXPECT_THROW(TestCard(static_cast<Suit>(5), 5), InvalidSuitException);
}

TEST(CardExceptionsTest, InvalidValueViaSetter) {
    BasicCard<6, Suit::Trefl> card;
    EXPECT_THROW(card.set_Val(0), InvalidCardValueException);
    EXPECT_THROW(card.set_Val(14), InvalidCardValueException);
}

TEST(CardExceptionsTest, InvalidSuitViaSetter) {
    BasicCard<10, Suit::Pik> card;
    EXPECT_THROW(card.set_Suit(static_cast<Suit>(0)), InvalidSuitException);
    EXPECT_THROW(card.set_Suit(static_cast<Suit>(5)), InvalidSuitException);
}

TEST(Card2ExceptionsTest, InheritedValidation) {
    EXPECT_NO_THROW(Card2(Suit::Kier));
    EXPECT_THROW(Card2(static_cast<Suit>(5)), InvalidSuitException);
}

class PlayerTest : public ::testing::Test {
    protected:
        void SetUp() override {
            player = make_unique<Player>("Jan");
        }

        unique_ptr<Player> player;
};

TEST_F(PlayerTest, ConstructorSetsNameCorrectly) {
    ASSERT_EQ(player->get_name(), "Jan");
}

TEST_F(PlayerTest, SayMakaoReturnsCorrectString) {
    string expected = "Jan says: Makao!!!!\n";
    ASSERT_EQ(player->say_makao(), expected);
}

TEST_F(PlayerTest, SetNameChangesPlayerName) {
    player->set_name("Adam");
    ASSERT_EQ(player->get_name(), "Adam");
}

TEST_F(PlayerTest, AddToHandIncreasesHandSize) {
    auto card = make_unique<Card2>(Suit::Kier);
    player->add_to_hand(move(card));
    ASSERT_EQ(player->get_hand_size(), 1);
}

TEST_F(PlayerTest, PlayCardReducesHandSize) {
    player->add_to_hand(make_unique<Card2>(Suit::Kier));
    player->play_a_card(0);
    ASSERT_EQ(player->get_hand_size(), 0);
}

TEST_F(PlayerTest, PlayCardThrowsOnInvalidIndex) {
    EXPECT_THROW(player->play_a_card(0), out_of_range);
    player->add_to_hand(make_unique<Card2>(Suit::Kier));
    EXPECT_THROW(player->play_a_card(1), out_of_range);
}

class CardStackTest : public ::testing::Test {
    protected:
        void SetUp() override {
            card1 = make_unique<TestCard>(Suit::Kier, 5);
            card2 = make_unique<TestCard>(Suit::Karo, 7);
            card3 = make_unique<TestCard>(Suit::Trefl, 9);
        }

        CardStack stack;
        unique_ptr<Card> card1;
        unique_ptr<Card> card2;
        unique_ptr<Card> card3;
};

TEST_F(CardStackTest, InitialStackIsEmpty) {
    ASSERT_EQ(stack.get_stack_size(), 0);
}

TEST_F(CardStackTest, AddCardIncreasesSize) {
    stack.add_card(move(card1));
    ASSERT_EQ(stack.get_stack_size(), 1);
}

TEST_F(CardStackTest, DeleteByIdRemovesCard) {
    stack.add_card(move(card1));
    stack.add_card(move(card2));
    auto removed_card = stack.delete_by_id(0);
    ASSERT_EQ(stack.get_stack_size(), 1);
    ASSERT_EQ(removed_card->returnVal(), 5);
}

TEST_F(CardStackTest, DeleteByIdThrowsOnInvalidIndex) {
    EXPECT_THROW(stack.delete_by_id(-1), invalid_argument);
    EXPECT_THROW(stack.delete_by_id(0), invalid_argument);
}

TEST_F(CardStackTest, GetCardByIdReturnsCorrectCard) {
    stack.add_card(move(card1));
    auto retrieved_card = stack.get_card_by_id(0);
    ASSERT_EQ(retrieved_card->returnVal(), 5);
    ASSERT_EQ(stack.get_stack_size(), 1);

    auto retrieved_card2 = stack.get_card_by_id(0);
    ASSERT_EQ(retrieved_card2->returnVal(), 5);
    ASSERT_EQ(stack.get_stack_size(), 1);
}

TEST_F(CardStackTest, DeleteFromTopRemovesFirstCard) {
    stack.add_card(move(card1));
    stack.add_card(move(card2));
    auto top_card = stack.delete_from_the_top();
    ASSERT_EQ(top_card->returnVal(), 5);
    ASSERT_EQ(stack.get_stack_size(), 1);
}

TEST_F(CardStackTest, SetAndGetCardStack) {
    vector<unique_ptr<Card>> cards;
    cards.push_back(make_unique<TestCard>(Suit::Pik, 10));
    cards.push_back(make_unique<TestCard>(Suit::Trefl, 8));

    stack.setCardStack(move(cards));
    auto retrieved_stack = stack.getCardStack();

    ASSERT_EQ(retrieved_stack.size(), 2);
    ASSERT_EQ(retrieved_stack[0]->returnVal(), 10);

    auto retrieved_stack2 = stack.getCardStack();
    ASSERT_EQ(retrieved_stack2.size(), 2);
    ASSERT_EQ(retrieved_stack2[0]->returnVal(), 10);

}


TEST(EffectCardsTest, Card2Effect) {
    Game game;
    vector<unique_ptr<Player>> players;
    players.push_back(make_unique<Player>("Player1"));
    players.push_back(make_unique<Player>("Player2"));

    vector<unique_ptr<Card>> deckCards;
    for (int i = 0; i < 10; ++i) {
        deckCards.push_back(make_unique<TestCard>(Suit::Kier, 5));
    }
    game.deck.setCardStack(move(deckCards));
    game.players = move(players);
    game.current_player_index = 0;

    size_t initialHandSize = game.players[1]->get_hand_size();

    Card2 card(Suit::Kier);
    card.executeEffect(game);

    EXPECT_EQ(game.players[1]->get_hand_size(), initialHandSize + 2);
}

TEST(EffectCardsTest, Card3Effect) {
    Game game;
    vector<unique_ptr<Player>> players;
    players.push_back(make_unique<Player>("Player1"));
    players.push_back(make_unique<Player>("Player2"));

    vector<unique_ptr<Card>> deckCards;
    for (int i = 0; i < 10; ++i) {
        deckCards.push_back(make_unique<TestCard>(Suit::Karo, 5));
    }
    game.deck.setCardStack(move(deckCards));
    game.players = move(players);
    game.current_player_index = 0;

    size_t initialHandSize = game.players[1]->get_hand_size();

    Card3 card(Suit::Karo);
    card.executeEffect(game);

    EXPECT_EQ(game.players[1]->get_hand_size(), initialHandSize + 3);
}

TEST(EffectCardsTest, Card4Effect) {
    Game game;
    vector<unique_ptr<Player>> players;
    players.push_back(make_unique<Player>("Player1"));
    players.push_back(make_unique<Player>("Player2"));
    game.players = move(players);
    game.current_player_index = 0;

    Card4 card(Suit::Trefl);
    card.executeEffect(game);
    game.next_player();
    EXPECT_EQ(game.current_player_index, 0);
}

TEST(EffectCardsTest, JackEffect) {
    Game game;
    vector<unique_ptr<Player>> players;
    players.push_back(make_unique<Player>("Player1"));
    players.push_back(make_unique<Player>("Player2"));
    game.players = move(players);
    game.current_player_index = 0;

    stringstream input("8");
    streambuf* origCin = cin.rdbuf(input.rdbuf());

    Jack card(Suit::Pik);
    card.executeEffect(game);

    cin.rdbuf(origCin);

    EXPECT_EQ(game.current_value, 8);
}

TEST(EffectCardsTest, QueenEffect) {
    Game game;
    Queen card(Suit::Kier);
    card.executeEffect(game);
    EXPECT_EQ(game.current_value, 12);
}

TEST(EffectCardsTest, KingRedEffect) {
    Game game;
    vector<unique_ptr<Player>> players;
    players.push_back(make_unique<Player>("Player1"));
    players.push_back(make_unique<Player>("Player2"));

    vector<unique_ptr<Card>> deckCards;
    for (int i = 0; i < 10; ++i) {
        deckCards.push_back(make_unique<TestCard>(Suit::Kier, 5));
    }
    game.deck.setCardStack(move(deckCards));
    game.players = move(players);
    game.current_player_index = 0;

    size_t initialHandSize = game.players[1]->get_hand_size();

    King_red card;
    card.executeEffect(game);

    EXPECT_EQ(game.players[1]->get_hand_size(), initialHandSize + 5);
}

TEST(EffectCardsTest, KingBlackEffect) {
    Game game;
    vector<unique_ptr<Player>> players;
    players.push_back(make_unique<Player>("Player1"));
    players.push_back(make_unique<Player>("Player2"));
    players.push_back(make_unique<Player>("Player3"));

    vector<unique_ptr<Card>> deckCards;
    for (int i = 0; i < 10; ++i) {
        deckCards.push_back(make_unique<TestCard>(Suit::Kier, 5));
    }
    game.deck.setCardStack(move(deckCards));
    game.players = move(players);
    game.current_player_index = 1;

    size_t initialHandSize = game.players[0]->get_hand_size();

    King_black card;
    card.executeEffect(game);

    EXPECT_EQ(game.players[0]->get_hand_size(), initialHandSize + 5);
}

TEST(EffectCardsTest, AceEffect) {
    Game game;
    vector<unique_ptr<Player>> players;
    players.push_back(make_unique<Player>("Player1"));
    game.players = move(players);
    game.current_player_index = 0;

    stringstream input("3");
    streambuf* origCin = cin.rdbuf(input.rdbuf());

    Ace card(Suit::Trefl);
    card.executeEffect(game);

    cin.rdbuf(origCin);

    EXPECT_EQ(game.current_suit, Suit::Trefl);
}


int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}