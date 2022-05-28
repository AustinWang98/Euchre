// Project UID 1d9f47bfc76643019cfbf037641defe1

#include <cassert>
#include <iostream>
#include <string>
#include "Card.h"
// add any necessary #include or using directives here
using namespace std;
// rank and suit names -- do not remove these
constexpr const char* const Card::RANK_TWO;
constexpr const char* const Card::RANK_THREE;
constexpr const char* const Card::RANK_FOUR;
constexpr const char* const Card::RANK_FIVE;
constexpr const char* const Card::RANK_SIX;
constexpr const char* const Card::RANK_SEVEN;
constexpr const char* const Card::RANK_EIGHT;
constexpr const char* const Card::RANK_NINE;
constexpr const char* const Card::RANK_TEN;
constexpr const char* const Card::RANK_JACK;
constexpr const char* const Card::RANK_QUEEN;
constexpr const char* const Card::RANK_KING;
constexpr const char* const Card::RANK_ACE;

constexpr const char* const Card::SUIT_SPADES;
constexpr const char* const Card::SUIT_HEARTS;
constexpr const char* const Card::SUIT_CLUBS;
constexpr const char* const Card::SUIT_DIAMONDS;

// add your code below
//Card initialize with nothing
Card::Card():rank(RANK_TWO),suit(SUIT_SPADES){}
//Card initialize with input
Card::Card(const string &rank_in,const string &suit_in):rank(rank_in),suit(suit_in){}
//return rank
std::string Card::get_rank() const{
    return rank;
}
//return suit
std::string Card::get_suit() const{
    return suit;
}
std::string Card::get_suit(const std::string &trump) const{
    if(is_trump(trump)){
        return trump;
    }
  
    return suit;
}
//Returns true if card is a face card (Jack, Queen, King or Ace)
bool Card::is_face() const{
    if(rank==RANK_ACE||rank==RANK_JACK||rank==RANK_QUEEN||rank==RANK_KING){
        return true;
    }
    return false;
}
//return true if card is the Jack of the trump suit
bool Card::is_right_bower(const std::string &trump) const{
    if(rank==RANK_JACK&&suit==trump){
        return true;
    }
    return false;
}
//REQUIRES trump is a valid suit
  //EFFECTS Returns true if card is the Jack of the next suit
bool Card::is_left_bower(const std::string &trump) const{
    if(rank==RANK_JACK){
        if(suit==Suit_next(trump)){
        return true;
        }
    }
    return false;
}
  
bool Card::is_trump(const std::string &trump) const{
    if(suit==trump){
        return true;
        }
    if(is_left_bower(trump)){
        return true;
    }
    return false;
}

int compare_rank(const Card card){
    int index = 0;
    for(int i=0;i<NUM_RANKS;i++){
        if(card.get_rank()==RANK_NAMES_BY_WEIGHT[i]){
            index = i;
        }
    }
    return index;
}

bool operator<(const Card &lhs, const Card &rhs){
    int rank_l=0;
    int rank_r=0;
    rank_l = compare_rank(lhs);
    rank_r = compare_rank(rhs);
    if(rank_l==rank_r){
         for(int i=0;i<NUM_SUITS;i++){
        if(lhs.get_suit()==SUIT_NAMES_BY_WEIGHT[i]){
            rank_l=i;
        }
        if(rhs.get_suit()==SUIT_NAMES_BY_WEIGHT[i]){
            rank_r=i;
        }
    }
       
    }
    return rank_l<rank_r;
}

//EFFECTS Returns true if lhs is lower value than rhs or the same card as rhs.
//  Does not consider trump.
bool operator<=(const Card &lhs, const Card &rhs){
    if(lhs.get_rank()==rhs.get_rank()){
        if(lhs.get_suit()==rhs.get_suit()){
            return true;
        }
    }
    if(lhs<rhs){
        return true;
    }
    return false;
}

//EFFECTS Returns true if lhs is higher value than rhs.
//  Does not consider trump.
bool operator>(const Card &lhs, const Card &rhs){
    int rank_l=0;
    int rank_r=0;
    for(int i=0;i<NUM_RANKS;i++){
        if(lhs.get_rank()==RANK_NAMES_BY_WEIGHT[i]){
            rank_l=i;
        }
        if(rhs.get_rank()==RANK_NAMES_BY_WEIGHT[i]){
            rank_r=i;
        }
    }
    if(rank_l==rank_r){
         for(int i=0;i<NUM_SUITS;i++){ 
        if(lhs.get_suit()==SUIT_NAMES_BY_WEIGHT[i]){
            rank_l=i;
        }
        if(rhs.get_suit()==SUIT_NAMES_BY_WEIGHT[i]){
            rank_r=i;
        }
    }
        return rank_l>rank_r;
    }
    else{
        return rank_l>rank_r;
    }
}

//EFFECTS Returns true if lhs is higher value than rhs or the same card as rhs.
//  Does not consider trump.
bool operator>=(const Card &lhs, const Card &rhs){
    if(lhs.get_rank()==rhs.get_rank()){
        if(lhs.get_suit()==rhs.get_suit()){
            return true;
        }
    }
    if(lhs>rhs){
        return true;
    }
    return false;
}

//EFFECTS Returns true if lhs is same card as rhs.
//  Does not consider trump.
bool operator==(const Card &lhs, const Card &rhs){
    if(lhs.get_suit()==rhs.get_suit()&&lhs.get_rank()==rhs.get_rank()){
            return true;
    }
    return false;
}

//EFFECTS Returns true if lhs is not the same card as rhs.
//  Does not consider trump.
bool operator!=(const Card &lhs, const Card &rhs){
    if(lhs.get_suit()!=rhs.get_suit()){
        return true;
    }
    if(lhs.get_rank()!=rhs.get_rank()){
        return true;
    }
    return false;
}
std::string Suit_next(const std::string& suit) {
    if (suit == Card::SUIT_SPADES) {
        return Card::SUIT_CLUBS;}
    else if (suit == Card::SUIT_DIAMONDS) {
        return Card::SUIT_HEARTS;
        }
    else if (suit == Card::SUIT_HEARTS) {
        return Card::SUIT_DIAMONDS;
    }
    else if (suit == Card::SUIT_CLUBS) {
        return Card::SUIT_SPADES;
    }
    return 0;
}
std::ostream & operator<<(std::ostream &os, const Card &card){
    os << card.get_rank() << " of " << card.get_suit();
    return os;
}
bool Card_less(const Card &a, const Card &b, const std::string &trump){
        if(a.get_rank() == b.get_rank() && a.get_suit() == b.get_suit()) {
            return false;
        }
        if(a.is_right_bower(trump)){
                return false;
            }
        else if(b.is_right_bower(trump)){
            return true;
        }
        else if(a.is_left_bower(trump)) {
            return false;
         }
        else if(b.is_left_bower(trump)){
            return true;
        }
        else if (a.get_suit() == trump && b.get_suit() != trump){
               return false;
           }
        else if(a.get_suit() != trump && b.get_suit() == trump){
            return true;
        }
        else{
        return a < b;
        }
}
bool Card_less(const Card &a, const Card &b, const Card &led_card,
               const std::string &trump){
    bool a_or_b_trump = a.get_suit(trump) == trump || b.get_suit(trump) == trump;
    bool a_and_b_trump = a.get_suit(trump) == trump && b.get_suit(trump) == trump;
    bool s4 = a.get_suit() == led_card.get_suit() && b.get_suit() != led_card.get_suit();
    if(a.get_rank() == b.get_rank() && a.get_suit() == b.get_suit()) {
           return false;
       }
    else if ( a_or_b_trump || a_and_b_trump) {
        return Card_less(a, b, trump);
    }
    else if (a.get_suit() == led_card.get_suit() && b.get_suit() == led_card.get_suit()) {
        return Card_less(a, b, trump);
    }
    else if(s4) {
        return false;
    }
    else if(a.get_suit() != led_card.get_suit() && b.get_suit() != led_card.get_suit()){
        return Card_less(a, b, trump);
    }
    return true;
}

// NOTE: We HIGHLY recommend you check out the operator overloading
// tutorial in the project spec (see the appendices) before implementing
// the following operator overload functions:
//   operator<<
//   operator<
//   operator<=
//   operator>
//   operator>=
//   operator==
//   operator!=
