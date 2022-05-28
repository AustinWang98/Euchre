// Project UID 1d9f47bfc76643019cfbf037641defe1

#include "Card.h"
#include "unit_test_framework.h"
#include <iostream>

using namespace std;



TEST(test_suit_next){
    ASSERT_EQUAL(Suit_next(Card::SUIT_HEARTS), Card::SUIT_DIAMONDS);
    ASSERT_EQUAL(Suit_next(Card::SUIT_CLUBS), Card::SUIT_SPADES);
    ASSERT_EQUAL(Suit_next(Card::SUIT_DIAMONDS), Card::SUIT_HEARTS);
    ASSERT_EQUAL(Suit_next(Card::SUIT_SPADES), Card::SUIT_CLUBS);
}

TEST(test_operator){
    Card two_hearts = Card(Card::RANK_TWO, Card::SUIT_HEARTS);
    ostringstream oss;
    oss << two_hearts;
    ASSERT_EQUAL(oss.str(), "Two of Hearts");
}

TEST(card_less_only_trump_edge){
    Card card1 = Card(Card::RANK_THREE, Card::SUIT_SPADES);
    Card card2 = Card(Card::RANK_ACE, Card::SUIT_DIAMONDS);
    Card card3 = Card(Card::RANK_ACE, Card::SUIT_HEARTS);
    Card card4 = Card(Card::RANK_ACE, Card::SUIT_SPADES);
    Card card5 = Card(Card::RANK_JACK, Card::SUIT_SPADES);
    Card card6 = Card(Card::RANK_JACK, Card::SUIT_CLUBS);
    Card card7 = Card(Card::RANK_ACE, Card::SUIT_CLUBS);
    Card card9 = Card(Card::RANK_THREE, Card::SUIT_DIAMONDS);
    Card card_1 = Card(Card::RANK_JACK, Card::SUIT_DIAMONDS);
    ASSERT_FALSE(Card_less(card1, card2, Card::SUIT_SPADES));
    ASSERT_TRUE(Card_less(card1, card2, Card::SUIT_CLUBS));
    ASSERT_FALSE(Card_less(card2, card7, Card::SUIT_SPADES));
    ASSERT_TRUE(Card_less(card2, card5, Card::SUIT_SPADES));
    ASSERT_TRUE(Card_less(card3, card4, Card::SUIT_SPADES));
    ASSERT_TRUE(Card_less(card1, card4, Card::SUIT_SPADES));
    ASSERT_TRUE(Card_less(card4, card5, Card::SUIT_SPADES));
    ASSERT_TRUE(Card_less(card4, card6, Card::SUIT_SPADES));
    ASSERT_FALSE(Card_less(card5, card6, Card::SUIT_SPADES));
    ASSERT_FALSE(Card_less(card6, card6, Card::SUIT_SPADES));
    ASSERT_FALSE(Card_less(card6, card6, Card::SUIT_HEARTS));
    ASSERT_TRUE(Card_less(card9, card4, Card::SUIT_HEARTS));
    ASSERT_FALSE(Card_less(card2, card4, Card::SUIT_HEARTS));
    ASSERT_TRUE(Card_less(card3, card7, Card::SUIT_SPADES));
    ASSERT_TRUE(Card_less(card_1, card5, Card::SUIT_SPADES));
    //没有挨个验证相同数字下D  C  H  S的大小
}

TEST(card_less_with_led){
    Card led = Card(Card::RANK_THREE, Card::SUIT_DIAMONDS);
    Card led2 = Card(Card::RANK_THREE, Card::SUIT_SPADES);
    Card card0 = Card(Card::RANK_TWO, Card::SUIT_DIAMONDS);
    Card card1 = Card(Card::RANK_THREE, Card::SUIT_SPADES);
    Card card2 = Card(Card::RANK_ACE, Card::SUIT_DIAMONDS);
    Card card3 = Card(Card::RANK_ACE, Card::SUIT_HEARTS);
    Card card4 = Card(Card::RANK_ACE, Card::SUIT_SPADES);
    Card card5 = Card(Card::RANK_JACK, Card::SUIT_SPADES);
    Card card6 = Card(Card::RANK_JACK, Card::SUIT_CLUBS);
    Card card_1 = Card(Card::RANK_JACK, Card::SUIT_DIAMONDS);
    Card card_2 = Card(Card::RANK_TWO, Card::SUIT_HEARTS);
   //led与trump比 不包括j
    ASSERT_FALSE(Card_less(card1, card2, led, Card::SUIT_SPADES));
    ASSERT_TRUE(Card_less(card2, card4, led, Card::SUIT_SPADES));
   
    //led与最大的两个trump比
    ASSERT_TRUE(Card_less(card2, card5, led, Card::SUIT_SPADES));
    ASSERT_TRUE(Card_less(card2, card6, led, Card::SUIT_SPADES));
    ASSERT_TRUE(Card_less(card_1, card6, led, Card::SUIT_SPADES));
    ASSERT_TRUE(Card_less(card_1, card5, led, Card::SUIT_SPADES));
    
    //led与普通牌比
    ASSERT_FALSE(Card_less(card4, card2, led2, Card::SUIT_HEARTS));
    ASSERT_FALSE(Card_less(card2, card_2, led, Card::SUIT_SPADES));
    
    //普通牌与普通牌比
    ASSERT_TRUE(Card_less(card4, card0, led, Card::SUIT_CLUBS));
    ASSERT_FALSE(Card_less(card3, card4, led, Card::SUIT_CLUBS));
    
    
    //trump max与all trump比
    ASSERT_TRUE(Card_less(card1, card5, led, Card::SUIT_SPADES));
    ASSERT_TRUE(Card_less(card4, card5, led, Card::SUIT_SPADES));
    ASSERT_TRUE(Card_less(card1, card4, led, Card::SUIT_SPADES));
    
    //trump second与all trump比
    ASSERT_TRUE(Card_less(card4, card6, led, Card::SUIT_SPADES));
    ASSERT_TRUE(Card_less(card6, card5, led, Card::SUIT_SPADES));
    
    //led与led比
    ASSERT_FALSE(Card_less(card2, card_1, led, Card::SUIT_SPADES));
    
    //same
    ASSERT_FALSE(Card_less(card2, card2, led, Card::SUIT_SPADES));
    
}

TEST(test_card_ctor) {
    Card c(Card::RANK_ACE, Card::SUIT_HEARTS);
    ASSERT_EQUAL(Card::RANK_ACE, c.get_rank());
    ASSERT_EQUAL(Card::SUIT_HEARTS, c.get_suit());
}
TEST(test_card_noinput) {
    Card c;
    ASSERT_EQUAL(Card::RANK_TWO, c.get_rank());
    ASSERT_EQUAL(Card::SUIT_SPADES, c.get_suit());
}
TEST(test_card_gets_with_t){
   Card c(Card::RANK_THREE, Card::SUIT_HEARTS);
    ASSERT_EQUAL(Card::RANK_THREE, c.get_rank());
    ASSERT_EQUAL(Card::SUIT_HEARTS, c.get_suit(Card::SUIT_DIAMONDS));
}
//test different get_suit() with jack card
//red
TEST(test_card_gets_with_input_red){
    Card c(Card::RANK_JACK, Card::SUIT_HEARTS);
    ASSERT_EQUAL(c.get_suit(Card::SUIT_DIAMONDS),Card::SUIT_DIAMONDS);
    ASSERT_EQUAL(c.get_suit(),Card::SUIT_HEARTS);
    ASSERT_EQUAL(c.get_suit(Card::SUIT_HEARTS),Card::SUIT_HEARTS);
}
//black
TEST(test_card_gets_with_input_black){
    Card c(Card::RANK_JACK, Card::SUIT_SPADES);
    ASSERT_EQUAL(c.get_suit(Card::SUIT_CLUBS),Card::SUIT_CLUBS);
    ASSERT_EQUAL(c.get_suit(),Card::SUIT_SPADES);
    ASSERT_EQUAL(c.get_suit(Card::SUIT_SPADES),Card::SUIT_SPADES);
}
//test face card with face
TEST(test_is_face_with_face){
    Card c1(Card::RANK_JACK, Card::SUIT_SPADES);
    Card c2(Card::RANK_QUEEN, Card::SUIT_HEARTS);
    Card c3(Card::RANK_KING, Card::SUIT_CLUBS);
    Card c4(Card::RANK_ACE, Card::SUIT_DIAMONDS);
    ASSERT_TRUE(c1.is_face());
    ASSERT_TRUE(c2.is_face());
    ASSERT_TRUE(c3.is_face());
    ASSERT_TRUE(c4.is_face());
    
}
//test face card with non face
TEST(test_is_face_with_nonface){
    Card c1(Card::RANK_TWO, Card::SUIT_SPADES);
    Card c2(Card::RANK_NINE, Card::SUIT_HEARTS);
    Card c3(Card::RANK_TEN, Card::SUIT_CLUBS);
    Card c4(Card::RANK_SIX, Card::SUIT_DIAMONDS);
    ASSERT_FALSE(c1.is_face());
    ASSERT_FALSE(c2.is_face());
    ASSERT_FALSE(c3.is_face());
    ASSERT_FALSE(c4.is_face());
}
//test is_right_bower_with trump color
TEST(test_is_right_bower_trump_color_jack){
    //jack
    Card c1(Card::RANK_JACK, Card::SUIT_SPADES);
    Card c2(Card::RANK_JACK, Card::SUIT_HEARTS);
    Card c3(Card::RANK_JACK, Card::SUIT_CLUBS);
    Card c4(Card::RANK_JACK, Card::SUIT_DIAMONDS);
    ASSERT_TRUE(c1.is_right_bower(Card::SUIT_SPADES));
    ASSERT_TRUE(c2.is_right_bower(Card::SUIT_HEARTS));
    ASSERT_TRUE(c3.is_right_bower(Card::SUIT_CLUBS));
    ASSERT_TRUE(c4.is_right_bower(Card::SUIT_DIAMONDS));
}
TEST(test_is_right_bower_trump_color_nonjack){
    //nonjack
    Card c1(Card::RANK_TWO, Card::SUIT_SPADES);
    Card c2(Card::RANK_THREE, Card::SUIT_HEARTS);
    Card c3(Card::RANK_FOUR, Card::SUIT_CLUBS);
    Card c4(Card::RANK_FIVE, Card::SUIT_DIAMONDS);
    ASSERT_FALSE(c1.is_right_bower(Card::SUIT_SPADES));
    ASSERT_FALSE(c2.is_right_bower(Card::SUIT_HEARTS));
    ASSERT_FALSE(c3.is_right_bower(Card::SUIT_CLUBS));
    ASSERT_FALSE(c4.is_right_bower(Card::SUIT_DIAMONDS));
}
TEST(test_is_right_bower_nontrump_color_nonjack){
    //nonjack
    Card c1(Card::RANK_TWO, Card::SUIT_SPADES);
    Card c2(Card::RANK_THREE, Card::SUIT_HEARTS);
    Card c3(Card::RANK_FOUR, Card::SUIT_CLUBS);
    Card c4(Card::RANK_FIVE, Card::SUIT_DIAMONDS);
    ASSERT_FALSE(c1.is_right_bower(Card::SUIT_HEARTS));
    ASSERT_FALSE(c2.is_right_bower(Card::SUIT_CLUBS));
    ASSERT_FALSE(c3.is_right_bower(Card::SUIT_DIAMONDS));
    ASSERT_FALSE(c4.is_right_bower(Card::SUIT_SPADES));
}
TEST(test_is_right_bower_nontrump_color_jack){
    //jack
    Card c1(Card::RANK_JACK, Card::SUIT_SPADES);
    Card c2(Card::RANK_JACK, Card::SUIT_HEARTS);
    Card c3(Card::RANK_JACK, Card::SUIT_CLUBS);
    Card c4(Card::RANK_JACK, Card::SUIT_DIAMONDS);
    ASSERT_FALSE(c1.is_right_bower(Card::SUIT_HEARTS));
    ASSERT_FALSE(c2.is_right_bower(Card::SUIT_CLUBS));
    ASSERT_FALSE(c3.is_right_bower(Card::SUIT_DIAMONDS));
    ASSERT_FALSE(c4.is_right_bower(Card::SUIT_SPADES));
}
TEST(test_is_left_bower_nonnexts_color_jack){
    Card c1(Card::RANK_JACK, Card::SUIT_SPADES);
    Card c2(Card::RANK_JACK, Card::SUIT_HEARTS);
    Card c3(Card::RANK_JACK, Card::SUIT_CLUBS);
    Card c4(Card::RANK_JACK, Card::SUIT_DIAMONDS);
    ASSERT_FALSE(c1.is_left_bower(Card::SUIT_HEARTS));
    ASSERT_FALSE(c2.is_left_bower(Card::SUIT_CLUBS));
    ASSERT_FALSE(c3.is_left_bower(Card::SUIT_DIAMONDS));
    ASSERT_FALSE(c4.is_left_bower(Card::SUIT_SPADES));
}
TEST(test_is_left_bower_nexts_color_jack){
    Card c1(Card::RANK_JACK, Card::SUIT_SPADES);
    Card c2(Card::RANK_JACK, Card::SUIT_HEARTS);
    Card c3(Card::RANK_JACK, Card::SUIT_CLUBS);
    Card c4(Card::RANK_JACK, Card::SUIT_DIAMONDS);
    ASSERT_TRUE(c1.is_left_bower(Card::SUIT_CLUBS));
    ASSERT_TRUE(c2.is_left_bower(Card::SUIT_DIAMONDS));
    ASSERT_TRUE(c3.is_left_bower(Card::SUIT_SPADES));
    ASSERT_TRUE(c4.is_left_bower(Card::SUIT_HEARTS));
}
TEST(test_is_left_bower_nexts_color_nonjack){
    Card c1(Card::RANK_SIX, Card::SUIT_SPADES);
    ASSERT_FALSE(c1.is_left_bower(Card::SUIT_CLUBS));
}
TEST(test_is_left_bower_nonnexts_color_nonjack){
    Card c1(Card::RANK_SIX, Card::SUIT_SPADES);
    ASSERT_FALSE(c1.is_left_bower(Card::SUIT_DIAMONDS));
}
TEST(test_is_left_bower_special_trump){
    Card c1(Card::RANK_JACK, Card::SUIT_SPADES);
    ASSERT_FALSE(c1.is_left_bower(Card::SUIT_SPADES));
}
TEST(test_card_print_out__noinput){
    ostringstream s;
    ostringstream correct;
    correct<<"Two of Spades";
    Card C;
    s<<C;
    ASSERT_EQUAL(s.str(),correct.str());
}
TEST(test_card_print_out__withinput){
    ostringstream s;
    ostringstream correct;
    correct<<"Three of Hearts";
    Card C(Card::RANK_THREE,Card::SUIT_HEARTS);
    s<<C;
    ASSERT_EQUAL(s.str(),correct.str());
}

TEST(test_suit_next_){
    ASSERT_EQUAL(Suit_next(Card::SUIT_HEARTS), Card::SUIT_DIAMONDS);
    ASSERT_EQUAL(Suit_next(Card::SUIT_CLUBS), Card::SUIT_SPADES);
    ASSERT_EQUAL(Suit_next(Card::SUIT_DIAMONDS), Card::SUIT_HEARTS);
    ASSERT_EQUAL(Suit_next(Card::SUIT_SPADES), Card::SUIT_CLUBS);
}

TEST(test_operator_){
    Card two_hearts = Card(Card::RANK_TWO, Card::SUIT_HEARTS);
    ostringstream oss;
    oss << two_hearts;
    ASSERT_EQUAL(oss.str(), "Two of Hearts");
}


//Test operators
TEST(test_operator_with_self){
    Card card;
    ASSERT_TRUE(card==card);
    ASSERT_FALSE(card!=card);
    ASSERT_FALSE(card<card);
    ASSERT_FALSE(card>card);
    ASSERT_TRUE(card>=card);
    ASSERT_TRUE(card<=card);
}
TEST(test_operator_with_two_same_suit_cards){
    Card c1(Card::RANK_ACE, Card::SUIT_HEARTS);
    Card c2(Card::RANK_JACK, Card::SUIT_HEARTS);
    ASSERT_FALSE(c1==c2);
    ASSERT_FALSE(c1<c2);
    ASSERT_FALSE(c1<=c2);
    ASSERT_TRUE(c1!=c2);
    ASSERT_TRUE(c1>c2);
    ASSERT_TRUE(c1>=c2);
}
TEST(test_operator_with_two_same_rank_cards){
    Card c1(Card::RANK_ACE, Card::SUIT_HEARTS);
    Card c2(Card::RANK_ACE, Card::SUIT_CLUBS);
    ASSERT_FALSE(c1==c2);
    ASSERT_FALSE(c1>c2);
    ASSERT_FALSE(c1>=c2);
    ASSERT_TRUE(c1!=c2);
    ASSERT_TRUE(c1<c2);
    ASSERT_TRUE(c1<=c2);
}
TEST(test_operator_with_two_different_cards){
    Card c1(Card::RANK_ACE, Card::SUIT_HEARTS);
    Card c2(Card::RANK_JACK, Card::SUIT_CLUBS);
    ASSERT_FALSE(c1==c2);
    ASSERT_FALSE(c1<c2);
    ASSERT_FALSE(c1<=c2);
    ASSERT_TRUE(c1!=c2);
    ASSERT_TRUE(c1>c2);
    ASSERT_TRUE(c1>=c2);
}



// Add more test cases here







TEST_MAIN()
