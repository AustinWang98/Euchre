//Project UID 1d9f47bfc76643019cfbf037641defe1
#include "Player.h"
#include <cassert>
#include <iostream>
#include <string>
#include <algorithm>

using namespace std; 


class Simple:public Player {
private:
    std::string player_name;
    std::vector<Card> card;

public:
    Simple(std::string namePlayer):player_name(namePlayer) {}
     const std::string& get_name() const override{
        return player_name;
    }
    
    Card get_card(int i){
        return card[i];
    }
    
    virtual void add_card(const Card &c) override{
        card.push_back(c);
    }
    //REQUIRES round is 1 or 2
    //MODIFIES order_up_suit
    //EFFECTS If Player wishes to order up a trump suit then return true and
    //  change order_up_suit to desired suit.  If Player wishes to pass, then do
    //  not modify order_up_suit and return false.
    virtual bool make_trump(const Card &upcard, bool is_dealer,
                               int round, std::string &order_up_suit) const override{
               string potent_t=upcard.get_suit();
               int count=0;
               if(round==1){
                   for(int i=0;i<MAX_HAND_SIZE;i++){
                       if(card[i].is_trump(potent_t)&&(card[i].is_face())){
                           count++;
                       }
                   }
                   if(count>=2){
                       order_up_suit=potent_t;
                       return true;
                   }
               }
               else if(round==2){
                  if(is_dealer){
                      order_up_suit=Suit_next(potent_t);
                      return true;
                  }
                  potent_t=Suit_next(upcard.get_suit());
                  for(int i=0;i<MAX_HAND_SIZE;i++){
                       if(card[i].is_trump(potent_t)&&(card[i].is_face())){
                           count++;
                       }
               }
               if(count>=1){
                       order_up_suit=potent_t;
                       return true;
                   }
               }
           return false;
       }
    virtual void add_and_discard(const Card &upcard) override{
        card.push_back(upcard);
        size_t lowest_index = 0;
        for(size_t i = 0; i < card.size(); i++){
            if(Card_less(card[i], card[lowest_index], upcard.get_suit())){
                lowest_index = i;
            }
        }
        card.erase(card.begin() + lowest_index);
    }
    
    virtual Card change_lead(Card led_card,string trump){
      
        Card led2 = Card(led_card.get_rank(),led_card.get_suit(trump));
        return led2;
       
    }
    
    
   
    virtual Card lead_card(const std::string &trump) override{
        bool all_trump = true;
        int highest_index = 0;
                for(size_t i = 0; i < card.size(); i++){
                    if(!card[i].is_trump(trump)){
                        all_trump = false;
                    }
                }
                if(all_trump){
                    for(size_t i = 0; i < card.size(); i++){
                        if(Card_less(card[highest_index], card[i], trump)){
                            highest_index = static_cast<int>(i);
                        }
                    }
                }else{
                    for(size_t j = 0; j < card.size(); j++){
                        if(!card[j].is_trump(trump)){
                            highest_index = static_cast<int>(j);
                            break;
                        }}
                    for(size_t p = 0; p < card.size(); p++){
                        bool c =Card_less(card[highest_index], card[p], trump);
                        if(!card[p].is_trump(trump) && c) {
                            highest_index = static_cast<int>(p);
                        }
                    }}
                Card final_card = card[highest_index];
                card.erase(card.begin() + highest_index);
                return final_card;
    }
    
   
   
    virtual Card play_card(const Card &led_card, const std::string &trump) override{
        Card l = change_lead(led_card, trump);
        bool has_suit = false;
        int highest_index = 0, lowest_index = 0;
                Card final_card;
                for(size_t i = 0; i < card.size(); i++){
                    if(card[i].get_suit(trump) == l.get_suit(trump)){
                        has_suit = true;
                    }
                }
                if(!has_suit){
                    for(size_t i = 0; i < card.size(); i++){
                        if (Card_less(card[i], card[lowest_index], l, trump)){
                            lowest_index = static_cast<int>(i);
                        }
                    }
                    final_card = card[lowest_index];
                    card.erase(card.begin() + lowest_index);
                }else{
                    for(size_t j = 0; j < card.size(); j++){
                        if(card[j].get_suit(trump) == l.get_suit(trump)){
                          highest_index = static_cast<int>(j);
                          break;
                        } }
                   
                    for(size_t m = 0; m < card.size(); m++){
                        bool compare = Card_less(card[highest_index], card[m],l,trump);
                        if(card[m].get_suit(trump) == l.get_suit(trump) && compare) {
                                highest_index = static_cast<int>(m);
                            }
                        }
                    final_card = card[highest_index];
                    card.erase(card.begin() + highest_index);
                }
                return final_card;}
};

class Human:public Player{
private:
      string pname;
      std::vector<Card> handc;
  public:
  Human(std::string name):pname(name){}
  virtual const std::string & get_name() const override{
      return pname;
  }
  virtual void add_card(const Card &c) override{
        handc.push_back(c);
        std::sort(handc.begin(), handc.end());
  }
  virtual bool make_trump(const Card &upcard, bool is_dealer,
                        int round, std::string &order_up_suit) const override{
           for(int i=0;i<MAX_HAND_SIZE;i++){
               cout<<"Human player "<<pname<<"'s hand: ["
               <<i<<"] "<<handc[i]<<endl;
           }
           cout<<"Human player "<<pname<<", please enter a suit, or \"pass\":"<<endl;
           string decision;
           cin>>decision;
           if(decision=="pass"){
               return false;
           }else{
                   order_up_suit=decision;
                   return true;
           }
          return false;
   }
   virtual void add_and_discard(const Card &upcard) override{
        int card_num=static_cast<int>(handc.size());
          for(int i=0;i<card_num;i++){
               cout<<"Human player "<<pname<<"'s hand: ["
               <<i<<"] "<<handc[i]<<endl;
           }
           cout<<"Discard upcard: [-1]"<<endl;
           cout<<"Human player "<<pname<<", please select a card to discard:"<<endl;
           int discard;
           cin>>discard;
           if(discard!=-1){
              handc.erase(handc.begin()+discard);
              add_card(upcard);
           }//do nothing after
   }
    virtual Card lead_card(const std::string &trump) override{
                int card_num=static_cast<int>(handc.size());
                for(int i=0;i<card_num;i++){
                     cout<<"Human player "<<pname<<"'s hand: ["
                     <<i<<"] "<<handc[i]<<endl;
                 }
                 cout<<"Human player "<<pname<<", please select a card:"<<endl;
                 int led_card;
                 cin>>led_card;
                 Card lead(handc[led_card].get_rank(),handc[led_card].get_suit());
                 handc.erase(handc.begin()+led_card);
                 std::sort(handc.begin(), handc.end());
                 return lead;
         }
         virtual Card play_card(const Card &led_card, const std::string &trump) override{
              int card_num=static_cast<int>(handc.size());
                for(int i=0;i<card_num;i++){
                     cout<<"Human player "<<pname<<"'s hand: ["
                     <<i<<"] "<<handc[i]<<endl;
                 }
                 cout<<"Human player "<<pname<<", please select a card:"<<endl;
                 int play_card;
                 cin>>play_card;
                 Card play(handc[play_card].get_rank(),handc[play_card].get_suit());
                 handc.erase(handc.begin()+play_card);
                 std::sort(handc.begin(), handc.end());
                 return play;
         }
};

    

Player* Player_factory(const std::string& name, const std::string& strategy) {
     if (strategy == "Simple") {
        return new Simple(name);
        
    }
    if (strategy == "Human") {
        return new Human(name);
    } 
    return nullptr;
    
}

std::ostream & operator<<(std::ostream &os, const Player &p){
    os << p.get_name();
    return os;
}
