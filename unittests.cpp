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
    player->add_to_hand(std::make_unique<Card2>(Suit::Kier));
    EXPECT_THROW(player->play_a_card(1), out_of_range);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}