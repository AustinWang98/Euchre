// Project UID 1d9f47bfc76643019cfbf037641defe1

#include "Player.h"
#include "unit_test_framework.h"


#include <iostream>

using namespace std;
Card two_dia = Card(Card::RANK_TWO, Card::SUIT_DIAMONDS);
Card three_dia = Card(Card::RANK_THREE, Card::SUIT_DIAMONDS);
Card nine_dia = Card(Card::RANK_NINE, Card::SUIT_DIAMONDS);
Card ten_dia = Card(Card::RANK_TEN, Card::SUIT_DIAMONDS);
Card eight_dia = Card(Card::RANK_EIGHT, Card::SUIT_DIAMONDS);
Card four_club = Card(Card::RANK_FOUR, Card::SUIT_CLUBS);
Card five_hearts = Card(Card::RANK_FIVE, Card::SUIT_HEARTS);
Card six_club = Card(Card::RANK_SIX, Card::SUIT_CLUBS);
Card five_spades = Card(Card::RANK_FIVE, Card::SUIT_SPADES);
Card ace_heart = Card(Card::RANK_ACE, Card::SUIT_HEARTS);
Card six_spades = Card(Card::RANK_SIX, Card::SUIT_SPADES);
Card seven_spades = Card(Card::RANK_SEVEN, Card::SUIT_SPADES);
Card jack_club = Card(Card::RANK_JACK, Card::SUIT_CLUBS);
Card ace_spades = Card(Card::RANK_ACE, Card::SUIT_SPADES);
Card jack_spade = Card(Card::RANK_JACK, Card::SUIT_SPADES);
Card jack_dia = Card(Card::RANK_JACK, Card::SUIT_DIAMONDS);
Card queen_heart = Card(Card::RANK_QUEEN, Card::SUIT_HEARTS);
Card ten_heart = Card(Card::RANK_TEN, Card::SUIT_HEARTS);
Card queen_spade = Card(Card::RANK_QUEEN, Card::SUIT_SPADES);
Card king_spade = Card(Card::RANK_KING, Card::SUIT_SPADES);
Card jack_heart = Card(Card::RANK_JACK, Card::SUIT_HEARTS);


TEST(test_player_get_name) {
    Player * alice = Player_factory("Alice", "Simple");
    ASSERT_EQUAL("Alice", alice->get_name());

    delete alice;
}


TEST(test_make_trump2_2same_color_notrump){
    //round two one same color but not face
    Player *test2 = Player_factory("test2", "Simple");
    string trump_test_5;
    test2 -> add_card(three_dia);
    test2 -> add_card(six_spades);
    test2 -> add_card(jack_spade);
    test2 -> add_card(seven_spades);
    test2 -> add_card(five_spades);
    ASSERT_FALSE(test2 -> make_trump(ace_heart, false, 2, trump_test_5));
   // ASSERT_EQUAL(trump_test_5, Card::SUIT_HEARTS);
    delete test2;
}
TEST(test_make_trump3_1j_1nonfacet){
    Player *test3 = Player_factory("test3", "Simple");
    string trump_test_3;
    //one second j and one non-face trump
    test3 -> add_card(two_dia);
    test3 -> add_card(three_dia);
    test3 -> add_card(four_club);
    test3 -> add_card(six_spades);
    test3 -> add_card(jack_club);
    ASSERT_FALSE(test3 -> make_trump(five_spades, false, 1, trump_test_3));
   // ASSERT_EQUAL(trump_test_3, Card::SUIT_SPADES);
    delete test3;
}

TEST(test_make_trump4_r1_1j_one_trump){
    Player *test4 = Player_factory("test4", "Simple");
    string trump_test_4;
    //one second j and one face trump
    test4 -> add_card(two_dia);
    test4 -> add_card(three_dia);
    test4 -> add_card(four_club);
    test4 -> add_card(ace_spades);
    test4 -> add_card(jack_club);
    ASSERT_TRUE(test4 -> make_trump(five_spades, false, 1, trump_test_4));
    ASSERT_EQUAL(trump_test_4, Card::SUIT_SPADES);
    delete test4;
}

TEST(test_make_trump6_r1_two_trump_nonface){
    Player *test6 = Player_factory("test6", "Simple");
    string trump_test_6;
    //two nonface trump
    test6 -> add_card(two_dia);
    test6 -> add_card(three_dia);
    test6 -> add_card(four_club);
    test6 -> add_card(ace_spades);
    test6 -> add_card(jack_club);
    ASSERT_FALSE(test6 -> make_trump(ace_heart, false, 1, trump_test_6));
   
    delete test6;
}

TEST(test_make_trump7){
    Player *test7 = Player_factory("test7", "Simple");
    string trump_test_7;
    test7 -> add_card(queen_heart);
    test7 -> add_card(two_dia);
    test7 -> add_card(jack_club);
    test7 -> add_card(ten_heart);
    test7 -> add_card(jack_spade);
    ASSERT_TRUE(test7 -> make_trump(three_dia, false, 2, trump_test_7));
    ASSERT_EQUAL(trump_test_7, Card::SUIT_HEARTS);
    delete test7;
}

TEST(test_make_trump8){
    Player *test8 = Player_factory("test8", "Simple");
    string trump_test_8;
    string trump_test_9;
    test8 -> add_card(three_dia);
    test8 -> add_card(two_dia);
    test8 -> add_card(jack_dia);
    test8 -> add_card(ten_heart);
    test8 -> add_card(queen_heart);
    ASSERT_FALSE(test8 -> make_trump(jack_spade, false, 2, trump_test_8));
   // ASSERT_EQUAL(trump_test_8, Card::SUIT_SPADES);
    //screw the dealer
    ASSERT_TRUE(test8 -> make_trump(jack_spade, true, 2, trump_test_9));
    ASSERT_EQUAL(trump_test_9, Card::SUIT_CLUBS);
    delete test8;
}
TEST(test_make_trump14_r2_two_trumpface_2j){
    Player *test7 = Player_factory("test7", "Simple");
    string trump_test_7;
    test7 -> add_card(jack_heart);
    test7 -> add_card(two_dia);
    test7 -> add_card(jack_dia);
    test7 -> add_card(ten_heart);
    test7 -> add_card(jack_spade);
    ASSERT_TRUE(test7 -> make_trump(three_dia, false, 2, trump_test_7));
    ASSERT_EQUAL(trump_test_7, Card::SUIT_HEARTS);
    delete test7;
}
TEST(test_make_trump15_r2_two_trumpface_1j){
    Player *test7 = Player_factory("test7", "Simple");
    string trump_test_7;
    test7 -> add_card(jack_heart);
    test7 -> add_card(two_dia);
    test7 -> add_card(queen_heart);
    test7 -> add_card(ten_heart);
    test7 -> add_card(five_spades);
    ASSERT_TRUE(test7 -> make_trump(three_dia, false, 2, trump_test_7));
    ASSERT_EQUAL(trump_test_7, Card::SUIT_HEARTS);
    delete test7;
}
TEST(test_make_trump15_r2_haveto_make){
    Player *test7 = Player_factory("test7", "Simple");
    string trump_test_7;
    test7 -> add_card(jack_club);
    test7 -> add_card(two_dia);
    test7 -> add_card(five_hearts);
    test7 -> add_card(ten_heart);
    test7 -> add_card(five_spades);
    ASSERT_TRUE(test7 -> make_trump(three_dia, true, 2, trump_test_7));
    ASSERT_EQUAL(trump_test_7, Card::SUIT_HEARTS);
    delete test7;
}
TEST(test_make_trump16_r2_previous_jack){
    Player *test7 = Player_factory("test7", "Simple");
    string trump_test_7;
    test7 -> add_card(jack_dia);
    test7 -> add_card(two_dia);
    test7 -> add_card(five_spades);
    test7 -> add_card(ten_heart);
    test7 -> add_card(five_spades);
    ASSERT_TRUE(test7 -> make_trump(three_dia, false, 2, trump_test_7));
    ASSERT_EQUAL(trump_test_7, Card::SUIT_HEARTS);
    delete test7;
}


TEST(test_make_trump_r1_all_nface_ntrump){
    Player *test = Player_factory("test", "Simple");
    string trump_test_1;
    string trump_test_2;
    //all non-face non-trump cards and round 1
    test -> add_card(two_dia);
    test -> add_card(three_dia);
    test -> add_card(four_club);
    test -> add_card(five_hearts);
    test -> add_card(six_club);
    ASSERT_FALSE(test -> make_trump(five_spades, false, 1, trump_test_1));
   // ASSERT_EQUAL(trump_test_1, Card::SUIT_SPADES);
    //two non-face trump
    ASSERT_FALSE(test -> make_trump(jack_dia, true, 1, trump_test_2));
   // ASSERT_EQUAL(trump_test_2, Card::SUIT_DIAMONDS);
    delete test;
   
}
TEST(test_make_trump9_r1_all_trump_or_nontrump){
    Player *test = Player_factory("test", "Simple");
    string trump_test_1;
    string trump_test_2;
    test -> add_card(ace_spades);
    test -> add_card(king_spade);
    test -> add_card(queen_spade);
    test -> add_card(jack_spade);
    test -> add_card(jack_club);
    //all trump
    ASSERT_TRUE(test -> make_trump(five_spades, false, 1, trump_test_1));
    ASSERT_EQUAL(trump_test_1, Card::SUIT_SPADES);
    //all non trump
    ASSERT_FALSE(test -> make_trump(jack_dia, true, 1, trump_test_2));
   
    delete test;
   
}
TEST(test_make_trump10_r1_four_trump_threeface){
    Player *test = Player_factory("test", "Simple");
    string trump_test_1;
    test -> add_card(ace_spades);
    test -> add_card(five_hearts);
    test -> add_card(queen_spade);
    test -> add_card(jack_spade);
    test -> add_card(six_spades);
    //all trump
    ASSERT_TRUE(test -> make_trump(five_spades, false, 1, trump_test_1));
    ASSERT_EQUAL(trump_test_1, Card::SUIT_SPADES);
    delete test;
}
TEST(test_make_trump11_r1_two_trump_1j_threeface){
    Player *test = Player_factory("test", "Simple");
    string trump_test_1;
    test -> add_card(ace_spades);
    test -> add_card(five_hearts);
    test -> add_card(ten_heart);
    test -> add_card(jack_spade);
    test -> add_card(jack_club);
    //all trump
    ASSERT_TRUE(test -> make_trump(five_spades, true, 1, trump_test_1));
    ASSERT_EQUAL(trump_test_1, Card::SUIT_SPADES);
    delete test;
   
}
TEST(test_make_trump12_r1_one_trump_2j_twoface){
    Player *test = Player_factory("test", "Simple");
    string trump_test_1;
    test -> add_card(ace_spades);
    test -> add_card(five_hearts);
    test -> add_card(ten_heart);
    test -> add_card(jack_dia);
    test -> add_card(jack_club);
    //all trump
    ASSERT_TRUE(test -> make_trump(five_spades, false, 1, trump_test_1));
    ASSERT_EQUAL(trump_test_1, Card::SUIT_SPADES);
    delete test;
   
}
TEST(test_make_trump13_r1_one_trump_1j_3nonfacet){
    Player *test = Player_factory("test", "Simple");
    string trump_test_1;
    test -> add_card(three_dia);
    test -> add_card(nine_dia);
    test -> add_card(jack_heart);
    test -> add_card(jack_dia);
    test -> add_card(eight_dia);
    //all trump
    ASSERT_TRUE(test -> make_trump(two_dia, false, 1, trump_test_1));
    ASSERT_EQUAL(trump_test_1, Card::SUIT_DIAMONDS);
    delete test;
   
}
TEST(test_make_trump14_r1_all_nextsuit){
    Player *test = Player_factory("test", "Simple");
    string trump_test_1;
    test -> add_card(three_dia);
    test -> add_card(nine_dia);
    test -> add_card(ten_dia);
    test -> add_card(jack_dia);
    test -> add_card(eight_dia);
    //all trump
    ASSERT_FALSE(test -> make_trump(jack_heart, false, 1, trump_test_1));
   
    delete test;
   
}
TEST(add_and_discard){
    //upcard is the lowest
    Player *test = Player_factory("test", "Simple");
    Player *test2 = Player_factory("test2", "Simple");
    Player *test3 =  Player_factory("test3", "Simple");
    test -> add_card(ace_spades);
    test -> add_card(jack_spade);
    test -> add_card(seven_spades);
    test -> add_card(jack_club);
    test -> add_card(six_spades);
    test -> add_and_discard(five_spades);
    Card lead = Card(Card::RANK_FIVE, Card::SUIT_HEARTS);
    Card play = test -> play_card(lead, Card::SUIT_HEARTS);
    ASSERT_EQUAL(play, six_spades);
    //how to test the discard card???
    delete test;
    //add a right bower
    test2 -> add_card(ace_spades);
    test2 -> add_card(king_spade);
    test2 -> add_card(queen_spade);
    test2 -> add_card(jack_club);
    test2 -> add_card(six_spades);
    test2 -> add_and_discard(jack_spade);
    Card lead2 = Card(Card::RANK_FIVE, Card::SUIT_HEARTS);
    Card play2 = test2 -> play_card(lead2, Card::SUIT_DIAMONDS);
    ASSERT_NOT_EQUAL(play2, six_spades);
    delete test2;
    //add a medium card one trump card
    test3 -> add_card(ace_spades);
    test3 -> add_card(king_spade);
    test3 -> add_card(queen_spade);
    test3 -> add_card(ace_heart);
    test3 -> add_card(six_spades);
    test3 -> add_and_discard(seven_spades);
    Card lead3 = test3 -> lead_card(Card::SUIT_HEARTS);
    ASSERT_EQUAL(lead3, ace_spades);
    delete test3;
    // need to test the discard card
}

//new added lead tests
TEST(test_lead_jack_trump){
     Player *test5 = Player_factory("test3", "Simple");
    test5 -> add_card(jack_club);
    test5 -> add_card(six_club);
    Card lead5 = test5 -> lead_card(Card::SUIT_SPADES);
    ASSERT_EQUAL(lead5, six_club);
    delete test5;
}
TEST(test_lead_only_trump_jackislargest){
    Player *test5 = Player_factory("test3", "Simple");
    test5 -> add_card(jack_club);
    test5 -> add_card(six_spades);
    Card lead5 = test5 -> lead_card(Card::SUIT_SPADES);
    ASSERT_EQUAL(lead5, jack_club);
    delete test5;
}
TEST(test_lead_all_trump){
    Player *test5 = Player_factory("test3", "Simple");
    test5 -> add_card(jack_spade);
    test5 -> add_card(six_spades);
    Card lead5 = test5 -> lead_card(Card::SUIT_SPADES);
    ASSERT_EQUAL(lead5, jack_spade);
    delete test5;
}
TEST(test_player_card1){
    //one card lead
    Player * test = Player_factory("test", "Simple");
    test->add_card(Card(Card::RANK_SEVEN, Card::SUIT_DIAMONDS));
    Card nine_diamonds2(Card::RANK_NINE, Card::SUIT_DIAMONDS);
    Card card_played2 = test->play_card(
      nine_diamonds2,  // Nine of Diamonds is led
      "Clubs"        // Trump suit
    );
    ASSERT_EQUAL(card_played2, Card(Card::RANK_SEVEN, Card::SUIT_DIAMONDS));
    delete test;
    
}

TEST(test_player_card2){
    //one card both same color as lead and is trump
    Player * test2 = Player_factory("test2", "Simple");
    test2->add_card(Card(Card::RANK_SEVEN, Card::SUIT_DIAMONDS));
    Card nine_diamonds3(Card::RANK_NINE, Card::SUIT_DIAMONDS);
    Card card_played3 = test2->play_card(
      nine_diamonds3,  // Nine of Diamonds is led
      "Diamonds"        // Trump suit
    );
    ASSERT_EQUAL(card_played3, Card(Card::RANK_SEVEN, Card::SUIT_DIAMONDS));
    delete test2;
}

TEST(test_player_card3){
    //two card:one trump one same suit
    Player * test3 = Player_factory("test3", "Simple");
    test3->add_card(Card(Card::RANK_SEVEN, Card::SUIT_DIAMONDS));
    test3->add_card(Card(Card::RANK_SIX, Card::SUIT_HEARTS));
    Card nine_heart(Card::RANK_NINE, Card::SUIT_HEARTS);
    Card card_played4 = test3->play_card(
      nine_heart,  // Nine of hearts is led
      "Diamonds"        // Trump suit
    );
   ASSERT_EQUAL(card_played4, Card(Card::RANK_SIX, Card::SUIT_HEARTS));
    delete test3;
    
}

TEST(test_player_card4){
    //lead is trump; i have second j same color as lead and a trump
    Player * test4 = Player_factory("test4", "Simple");
    test4->add_card(Card(Card::RANK_JACK, Card::SUIT_DIAMONDS));
    test4->add_card(Card(Card::RANK_ACE, Card::SUIT_HEARTS));
    Card nine_heart2(Card::RANK_NINE, Card::SUIT_HEARTS);
    Card card_played5 = test4->play_card(
      nine_heart2,  // Nine of Diamonds is led
      "Hearts"        // Trump suit
    );
    ASSERT_EQUAL(card_played5, Card(Card::RANK_JACK, Card::SUIT_DIAMONDS));
    delete test4;
}

TEST(test_player_card){
    //one card not lead
    Player * bob = Player_factory("Bob", "Simple");
    bob->add_card(Card(Card::RANK_NINE, Card::SUIT_SPADES));
    Card nine_diamonds(Card::RANK_NINE, Card::SUIT_DIAMONDS);
    Card card_played = bob->play_card(
      nine_diamonds,  // Nine of Diamonds is led
      "Hearts"        // Trump suit
    );
    ASSERT_EQUAL(card_played, Card(Card::RANK_NINE, Card::SUIT_SPADES));
    delete bob;
}
TEST(test_player_card_trumpled_samecolor){
    //one card not lead
    Player * bob = Player_factory("Bob", "Simple");
    bob->add_card(Card(Card::RANK_JACK, Card::SUIT_SPADES));
    bob->add_card(Card(Card::RANK_SIX, Card::SUIT_CLUBS));
    Card nine_clubs (Card::RANK_NINE, Card::SUIT_CLUBS);
    Card card_played = bob->play_card(
      nine_clubs,  // Nine of Diamonds is led
      "Hearts"        // Trump suit
    );
    ASSERT_EQUAL(card_played, Card(Card::RANK_SIX, Card::SUIT_CLUBS));
    delete bob;
}
TEST(test_player_card_trumpled_samecolor2){
    //one card not lead
    Player * bob = Player_factory("Bob", "Simple");
    bob->add_card(Card(Card::RANK_JACK, Card::SUIT_SPADES));
    bob->add_card(Card(Card::RANK_SIX, Card::SUIT_CLUBS));
    Card nine_jack (Card::RANK_NINE, Card::SUIT_SPADES);
    Card card_played = bob->play_card(
      nine_jack,  // Nine of Diamonds is led
      "Hearts"        // Trump suit
    );
    ASSERT_EQUAL(card_played, Card(Card::RANK_JACK, Card::SUIT_SPADES));
    delete bob;
}




TEST(test_player_operator_s) {
     Player * human = Player_factory("NotRobot", "Simple");

  // Print the player using the stream insertion operator
  ostringstream oss1;
  oss1 << * human;

  // Verify that the output is the player's name
  ASSERT_EQUAL(oss1.str(), "NotRobot");
  delete human;
}
TEST(test_player_add_card_h){
    Player * human = Player_factory("NotRobot", "Human");
    human->add_card(Card(Card::RANK_NINE, Card::SUIT_SPADES));
    human->add_card(Card(Card::RANK_TEN, Card::SUIT_SPADES));
    human->add_card(Card(Card::RANK_QUEEN, Card::SUIT_SPADES));
    human->add_card(Card(Card::RANK_KING, Card::SUIT_SPADES));
    human->add_card(Card(Card::RANK_ACE, Card::SUIT_SPADES));
    delete human;
}
TEST(test_player_getname_h){
    Player * human = Player_factory("NotRobot", "Human");
    ASSERT_EQUAL(human->get_name(),"NotRobot");
    delete human;
}

TEST(lead_1){
    //all non-trump
    Player *test = Player_factory("test", "Simple");
    test -> add_card(ace_spades);
    test -> add_card(king_spade);
    test -> add_card(queen_spade);
    test -> add_card(seven_spades);
    test -> add_card(six_spades);
    Card lead = test -> lead_card(Card::SUIT_HEARTS);
    ASSERT_EQUAL(lead, ace_spades);
    delete test;
}

TEST(lead_2){
    Player *test2 = Player_factory("test2", "Simple");
    test2 -> add_card(six_spades);
    Card lead2 = test2 -> lead_card(Card::SUIT_HEARTS);
    ASSERT_EQUAL(lead2, six_spades);
    delete test2;
}

TEST(lead_3){
    Player *test3 = Player_factory("test3", "Simple");
    test3 -> add_card(six_spades);
    test3 -> add_card(ace_heart);
    Card lead3 = test3 -> lead_card(Card::SUIT_HEARTS);
    ASSERT_EQUAL(lead3, six_spades);
    delete test3;
}

TEST(lead_4){
    Player *test4 = Player_factory("test3", "Simple");
    test4 -> add_card(six_spades);
    Card lead4 = test4 -> lead_card(Card::SUIT_SPADES);
    ASSERT_EQUAL(lead4, six_spades);
    delete test4;
}

TEST(lead_5){
     Player *test5 = Player_factory("test3", "Simple");
     test5 -> add_card(two_dia);
     test5 -> add_card(ace_heart);
     Card lead5 = test5 -> lead_card(Card::SUIT_CLUBS);
     ASSERT_EQUAL(lead5, ace_heart);
     delete test5;
}

TEST_MAIN()
