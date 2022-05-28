// Project UID 1d9f47bfc76643019cfbf037641defe1
#include "Pack.h"
#include <string>
using namespace std;
Pack::Pack() {
    int size = 0;
    next = 0;
    for (int suit = 0; suit < NUM_SUITS; suit++) {
        for (int rank = 7; rank < NUM_RANKS; rank++) {
            Card c(RANK_NAMES_BY_WEIGHT[rank], SUIT_NAMES_BY_WEIGHT[suit]);
            cards[size] = c;
            size++;
        }
    }
}

// REQUIRES: pack_input contains a representation of a Pack in the
  //           format required by the project specification
  // MODIFIES: pack_input
  // EFFECTS: Initializes Pack by reading from pack_input.
Pack::Pack(std::istream& pack_input){
    next = 0;
    for(int i = 0; i < 24; i++){
        std::string rank;
        std::string of;
        std::string suit;
        pack_input >> rank >> of >> suit;
        cards[i] = Card(rank,suit);
    }
}

Card Pack::deal_one(){
    int location = next;
    next++;
    return cards[location];
}

void Pack::reset(){
    next = 0;
}
void Pack::shuffle(){
    reset(); 
    int shuffle=7;
    int count=0;
    Card c[PACK_SIZE];
    while(count<shuffle){
       for(int i=0;i<PACK_SIZE;i++){
        Card c1(cards[i].get_rank(),cards[i].get_suit());
        c[i]=c1;
       }
        int x=0;
        for(int i=12;i<PACK_SIZE;i++){
        cards[x]=c[i];
        x=x+2;
       }
       int z=1;
       for(int i=0;i<PACK_SIZE-12;i++){
        cards[z]=c[i];
        z=z+2;
       }
       count++;
    }
}
bool Pack::empty() const {
    if(next==24){
        return true;
    }
    return false;
}


