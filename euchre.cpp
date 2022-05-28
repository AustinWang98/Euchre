//Project UID 1d9f47bfc76643019cfbf037641defe1

#include <iostream>
#include "Player.h"
#include "Pack.h"
#include "Card.h"
#include <string>
#include <vector>
#include <algorithm>
#include <cassert>
#include <fstream>
#include <stdio.h>
#include <string.h>
using namespace std;


class Game {
private:
    Pack pack;
     Card upcard;
     int numHand=0;
     bool is_dealer;
     string trump;
     vector <Player*> players;
     int team1_overall_pts=0;
     int team2_overall_pts=0;
     int team1_trick=0;
     int team2_trick=0;
     int dealer_location=0;
     vector <Card> card_played;
     int round_number;
     int leader_index;
     int order_index;
public:
    Game(Pack& pack) : pack(pack),round_number(0),leader_index(0){};
   
    void init_hand(){
          round_number=0;
          leader_index=0;
           team1_trick=0;
          team2_trick=0;
      }
    int get_team1_points(){
        return team1_overall_pts;
    }
    int get_team2_points(){
        return team2_overall_pts;
    }
    void shuffle(){
        pack.shuffle();
    }
    int location(int index){
        return (dealer_location+1 + index)%4;
    }
    void add_player(Player *a, Player *b, Player *c, Player *d){
        players.push_back(a);
        players.push_back(b);
        players.push_back(c);
        players.push_back(d);
    }
   
    string get_trump(){
        return trump;
    }
    Card get_card(){
        return upcard;
    }
    bool is_dealer_(){
        return is_dealer;
    }
    void shuffle(string shuffle_stirng){
        if(shuffle_stirng == "shuffle"){
            shuffle();
           
        }
    }
    
    
    
    void deal(){
        for(int i = 0; i < 3; i++){
            players[(dealer_location + 1) % 4]->add_card(pack.deal_one());
        }
        players[(dealer_location + 2) % 4]->add_card(pack.deal_one());
        players[(dealer_location + 2) % 4]->add_card(pack.deal_one());
        for(int i = 0; i < 3; i++){
            players[(dealer_location + 3) % 4]->add_card(pack.deal_one());
        }
        players[dealer_location]->add_card(pack.deal_one());
        players[dealer_location]->add_card(pack.deal_one());
        players[(dealer_location + 1) % 4]->add_card(pack.deal_one());
        players[(dealer_location + 1) % 4]->add_card(pack.deal_one());
        for(int i = 0; i < 3; i++){
            players[(dealer_location + 2) % 4]->add_card(pack.deal_one());
        }
        players[(dealer_location + 3) % 4]->add_card(pack.deal_one());
        players[(dealer_location + 3) % 4]->add_card(pack.deal_one());
        for(int i = 0; i < 3; i++){
            players[dealer_location]->add_card(pack.deal_one());
        }
        
        upcard = pack.deal_one();
        cout << "Hand " << numHand << endl;
        cout << players[dealer_location]->get_name() << " deals" << endl;
        cout << upcard << " turned up" << endl;
    }
    void maketrump(const Card& upcard, bool is_dealer, std::string& trump){
        int pass = 0;
        for (int i = 0; i < 4; i++) {
            int r = 1;
            if (players[location(i)]->make_trump(upcard, is_dealer, r, trump)){
                trump = upcard.get_suit();
                cout << players[location(i)] -> get_name();
                order_index=location(i);
                cout << " orders up " << trump <<endl;
                players[dealer_location] -> add_and_discard(upcard);
                return;
                
            }
            else{
                cout << players[location(i)] -> get_name() <<" passes" << endl;
            }
        }
        for (int j = 0; j < 3; j++) {
            int round_2 = 2;
            if (players[location(j)] -> make_trump(upcard, false, round_2, trump)){
                cout << players[location(j)] -> get_name();
                order_index=location(j);
                cout <<" orders up " << trump << endl;
                return;
            }
            else{
                pass++;
                cout << players[location(j)] -> get_name() << " passes" << endl;
            }
        
    }
        if(pass == 3){
        players[dealer_location] -> make_trump(upcard, true, 2, trump);
            order_index= dealer_location;
            cout << players[dealer_location] -> get_name();
            cout << " orders up " << trump <<endl;
        }
}
   
    void trickTracking(string &trump1){
           Card lead_card;
           if(round_number==0){
               leader_index=(dealer_location+1)%4;
           }
           for(size_t i=0;i<4;i++){
               if(static_cast<int> (i) == 0){
                   lead_card=players[(leader_index + i) % 4]->lead_card(trump1);
                   cout<<lead_card<<" led by ";
                   cout <<players[(leader_index + i) % 4]->get_name()<<endl;
                   card_played.push_back(lead_card);
               }else{
                   Card play_card;
                   play_card=players[(leader_index + i) % 4]->play_card(lead_card,trump1);
                   cout<<play_card<<" played by "
                   <<players[(leader_index + i) % 4]->get_name()<<endl;
                   card_played.push_back(play_card);
                   }
               }
               leader_index=(leader_index + biggest_card_each_round(trump1)) % 4;
               init_round();
               round_number++;
           
        }
   
   
    int biggest_card_each_round(string& trump1){
           size_t m=0;
           for(size_t i=0;i<4;i++){
               
               if(Card_less(card_played[m],card_played[i] ,card_played[0], trump1)){
                   m = i;
           }
       }
        return static_cast<int>(m);
       }
    
    void hand_play(string &trump){
           while(round_number<5){
                trickTracking(trump);
                cout<<players[leader_index]->get_name()<<" takes the trick"<<endl;
                cout<<endl;
                if(leader_index==0||leader_index==2){
                    team1_trick++;
                }else{
                    team2_trick++;
                }
           }
                if(team1_trick>team2_trick){
                     cout<<players[0]->get_name()<<" and "<<players[2]->get_name();
                     cout<<" win the hand"<<endl;
                }else{
                    cout<<players[1]->get_name()<<" and "<<players[3]->get_name();
                     cout<<" win the hand"<<endl;
                }
                counting_points_for_hand();
                print_more();
                cout<<players[0]->get_name()<<" and "<<players[2]->get_name();
                cout<<" have "<<team1_overall_pts<<" points"<<endl;
                cout<<players[1]->get_name()<<" and "<<players[3]->get_name();
                cout<<" have "<<team2_overall_pts<<" points"<<endl;
                init_hand();
                numHand++;
                dealer_location = (dealer_location + 1) % 4;
                cout<<endl;   
       }
   void counting_points_for_hand(){
          //not order for team 1 but win
         if(team1_win()&&team_orders()==1){
             if(team1_trick==5){
                 team1_overall_pts=team1_overall_pts+2;
             }else{
                 team1_overall_pts=team1_overall_pts+1;
             }
         }
         if(team1_win()&&team_orders()==2){
             team1_overall_pts=team1_overall_pts+2;
         }
         if((!team1_win())&&(team_orders()==2)){
             if(team2_trick==5){
                 team2_overall_pts=team2_overall_pts+2;
             }else{
                 team2_overall_pts=team2_overall_pts+1;
             }
         }
         if(!team1_win()&&team_orders()==1){
             team2_overall_pts=team2_overall_pts+2;
         }
      }
    void init_round(){
           card_played.clear();
      }
     
    int get_winners_points(){
        if(team1_overall_pts > team2_overall_pts){
            return team1_overall_pts;
        }
        return team2_overall_pts;
    }
    
    void annouce_winner(){
        if(team1_overall_pts > team2_overall_pts){
            cout << players[0] -> get_name();
            cout << " and " << players[2] -> get_name() << " win!" << endl;
        }
        else{
            cout << players[1] -> get_name();
            cout << " and " << players[3] -> get_name() << " win!" << endl;
        }
    }
    void print_hand(string& trump){
        for(size_t i=0;i<4;i++){
            cout<<"------PLAYER"<<i<<endl;
            cout<<players[i]->lead_card(trump)<<endl;
            cout<<players[i]->lead_card(trump)<<endl;
            cout<<players[i]->lead_card(trump)<<endl;
            cout<<players[i]->lead_card(trump)<<endl;
            cout<<players[i]->lead_card(trump)<<endl;
        }
    }
    int team_orders(){
        if(order_index==0||order_index==2){
            return 1;
        }
        if(order_index==1||order_index==3){
            return 2;
        }
        return 0;
    }
    bool team1_win(){
        if(team1_trick>team2_trick){
            return true;
        }
        return false;
    }
   void print_more(){
        if(team_orders()==1&&team1_trick==5){
            cout<<"march!"<<endl;
        }
        if(team_orders()==2&&team2_trick==5){
            cout<<"march!"<<endl;
        }
        if(team_orders()==1&&!(team1_win())){
            cout<<"euchred!"<<endl;
        }
         if(team_orders()==2&&team1_win()){
            cout<<"euchred!"<<endl;
        }
   }
    void play(int need, int &b_score, string shuffle_in, bool d){
        
        while(b_score < need){
            string trump = get_trump();
            shuffle(shuffle_in);
            deal();
            Card upcard = get_card();
            maketrump(upcard, d, trump);
            cout<<endl;
            hand_play(trump);
            pack.reset();
            b_score = get_winners_points();
        }
        annouce_winner();
    }
    
    void print_info(int argc, char** argv){
        for(char** i=argv;i<argv+argc;i++){
            cout<<*i<<" ";}
        cout<<endl;
    }
    
   
   
};

int main(int argc, char** argv) {
    if(argc != 12){
        cout << "Usage: euchre.exe PACK_FILENAME [shuffle|noshuffle] ";
        cout << "POINTS_TO_WIN NAME1 TYPE1 NAME2 TYPE2 NAME3 TYPE3 ";
        cout << "NAME4 TYPE4" << endl;
        return -1;
    }
    string shuffle(argv[2]);
    bool a =  strcmp(argv[5], "Human") == 0 || strcmp(argv[5], "Simple") == 0;
    bool b = strcmp(argv[7], "Human") == 0 || strcmp(argv[7], "Simple") == 0;
    bool c = strcmp(argv[9], "Human") == 0 || strcmp(argv[9], "Simple") == 0;
    bool d = strcmp(argv[11], "Human") == 0 || strcmp(argv[11], "Simple") == 0;
    bool s = strcmp(argv[2], "shuffle") == 0 || strcmp(argv[2], "noshuffle") == 0;
    if(!(a && b && c && d && s &&(atoi(argv[3]) >= 1) && (atoi(argv[3]) <= 100))){
        cout << "Usage: euchre.exe PACK_FILENAME [shuffle|noshuffle] ";
         cout <<"POINTS_TO_WIN NAME1 TYPE1 NAME2 TYPE2 NAME3 TYPE3 "<<"NAME4 TYPE4"<<endl;
        return -1;
    }
    ifstream input;
    input.open(argv[1]);
    string pack_filename(argv[1]);
    if(!input.is_open()){cout << "Error opening " << pack_filename << endl;
        return -1;
    }
    Pack pack(input);
    Game game(pack);
    bool dealer = game.is_dealer_();
    int higher_score = 0;
    Player *e= Player_factory(argv[4], argv[5]);
    Player *f = Player_factory(argv[6], argv[7]);
    Player *g = Player_factory(argv[8], argv[9]);
    Player *h = Player_factory(argv[10], argv[11]);
    game.add_player(e,f,g,h);
    game.print_info(argc, argv);
    game.play(atoi(argv[3]), higher_score, shuffle, dealer);
    delete e;
    delete f;
    delete g;
    delete h;
    return 0;
}

