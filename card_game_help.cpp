#include <iostream>
#include <map>
#include <ctime>
#include <vector>
using namespace std;

class Card{
public:
    int suit;
    unsigned int number;
};

class Player{
public:
    string name;
    unsigned int password;
    vector <Card> p_cards;
};


int randomik_suit(){
    int d = rand() % 4;
    return d;
}

int randomik_number(){
    int b = rand() % 13;
    return b;
}

int kozir(){
    randomik_suit();
}

bool are_equal(Card card_1, Card card_2){
    if(card_1.suit == card_2.suit && card_1.number == card_2.number){
        return true;
    }
    return false;
}

bool is_repeating(vector <Card> help_cards, Card card){
    for (Card i: help_cards){
        if(are_equal(card, i)){
            return true;
        }

    }
    return false;
}

string printing_cards(Card card){
    string listik[13] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "jack", "queen", "king", "ace"};
    string listik_2[4] = {"hearts", "spades", "clubs", "diamonds"};
    string c = listik[card.number] + " of " + listik_2[card.suit];
    return c;
}

bool if_can_putcard(vector <pair<Card, Card>> buffer, Card new_card){
    if (buffer.size() == 0){
        return true;
    }
    else{
        for(pair<Card, Card> i : buffer){
            if (new_card.number == i.first.number || new_card.number == i.second.number){
                return true;
            }
        }
    }
    return false;
}

string printing_suits(int trump){
    string listik_2[4] = {"hearts", "spades", "clubs", "diamonds"};
    return listik_2[trump];
}

int card_index(vector <Card> p_cards, vector <pair<Card, Card>> buffer, bool is_this_the_fplayer){
    cout << "0 : Take all cards" << endl;
    int choice;
    for(int i = 0; i < p_cards.size(); i++){
        cout << i+1 << " : " << printing_cards(p_cards[i]) << endl;
    }
    cout << "Enter the number of the card you need" << endl;
    while (true){
        cin >> choice;
        if( choice <= p_cards.size()){
            break;
        }

        if (if_can_putcard(buffer, p_cards[choice])){
            break;
        }
        cout << "No more than " << p_cards.size() << " >:(" << endl;
    }
    return choice-1;
}

bool if_more(Card card_1, Card card_2, int trump){
    if(card_1.number < card_2.number && card_1.suit == card_2.suit){
        return true;
    }

    else if((card_1.suit == trump && card_2.suit == trump) && (card_1.number < card_2.number)){
        return true;
    }

    else if((card_1.suit != trump) && (card_2.suit == trump)){
        return true;
    }
    return false;
}

void turns(int current_playing_subject, int players_count,
           vector <Player> &players, vector <Card> p_cards,
           int test_card, int test_card_2,
           int trump, unsigned int password,
           vector <Player> players_game, vector <pair<Card, Card>> &buffer){
    int g = current_playing_subject;
    bool is_this_the_fplayer = true;

    cout << "It's player " << g+1 << " turn" << endl;
    cout << "The trump is " << printing_suits(trump) << endl;

    while(true){
        cout << "Type in your password" << endl;
        cin >> password;
        if(password == players_game[g].password){
            break;
        }
        cout << "Wrong password ):<" << endl;
    }

    for(int i = 0; i < players[g].p_cards.size(); i++){
        cout << printing_cards(players[g].p_cards[i]) << endl;
    }

    test_card = card_index(players[g].p_cards, buffer, is_this_the_fplayer);
    cout << printing_cards(players[g].p_cards[test_card]) << endl;

    if (g == players_count){
        g = 0;
    }

    g += 1;

    for (int i = 0; i < 50; i++){
        cout << endl;
    }

    cout << "It's player " << g+1 << " turn" << endl;
    cout << "The trump is " << printing_suits(trump) << endl;

    is_this_the_fplayer = false;

    while(true){
        cout << "Type in your password" << endl;
        cin >> password;
        if(password == players_game[g].password){
            break;
        }
        cout << "Wrong password ):<" << endl;
    }

    cout << "Attacking cards :" << endl;
    cout << printing_cards(players[g-1].p_cards[test_card]) << endl;
    cout << endl;

    for(int i = 0; i < players[g].p_cards.size(); i++){
        cout << printing_cards(players[g].p_cards[i]) << endl;
    }

    test_card_2 = card_index(players[g].p_cards, buffer, is_this_the_fplayer);
    cout << printing_cards(players[g].p_cards[test_card_2]) << endl;
    if (g == players_count){
        g = 0;
    }

    while(true){
        if(if_more(players[g-1].p_cards[test_card], players[g].p_cards[test_card_2], trump)){
            break;
        }
        cout << "Invalid card. Type in another one." << endl;
        test_card_2 = card_index(players[g].p_cards, buffer, is_this_the_fplayer);
    }

    pair<Card, Card> p1 = {players[g-1].p_cards[test_card], players[g].p_cards[test_card_2]};
    buffer.push_back(p1);
    cout << buffer.size() << endl;

    players[g-1].p_cards.erase(players[g-1].p_cards.begin() + test_card);
    players[g].p_cards.erase(players[g].p_cards.begin() + test_card_2);
}

int main () {
    int trump = kozir();
    setlocale(LC_ALL, "Russian");
    vector <Card> coloda;
    vector <Player> players_game;
    vector <pair<Card, Card>> buffer;
    Player player;
    int players_count;
    int all_cards = 52;
    srand (time (0));
    int cards_count = 6;
    int test_card;
    int test_card_2;
    int current_playing_subject = 0;
    Card card;

    do {
        cout << "How many players will attend the game? (No more than 6 players) >> ";
        cin >> players_count;
    } while (players_count > 6 || players_count == 1);

    while (coloda.size() < all_cards){
        card.suit = randomik_suit();
        card.number = randomik_number();
            if (!is_repeating(coloda, card)){
                coloda.push_back(card);
            }
    }

    for(int i = 0; i < players_count; i++){
        cout << "Player number " << i+1 << endl;

        cout << "Type in your name to continue >> ";
        cin >> player.name;

        cout << "Type in your password to continue >> ";
        cin >> player.password;
        for (int i = 0; i < 50; i++){
            cout << endl;
        }

        vector <Card> players_cards;

        for(int g = 1; g <= cards_count; g++){
            players_cards.push_back(coloda[coloda.size() - 1]);
            coloda.erase(coloda.begin() + coloda.size() - 1);
        }

        player.p_cards = players_cards;
        players_game.push_back(player);


    }

//    for(int i = 0; i < player.p_cards.size(); i++){
//        cout << printing_cards(player.p_cards[i]) << endl;
//    }
//    cout << players_count << endl;

    for (int i = 0; i < 100; i++){
        turns(current_playing_subject, players_count,
              players_game, player.p_cards,
              test_card, test_card_2,
              trump, player.password,
              players_game, buffer);
    }
    //map <string,int> mapik;

//    for(int i = 0; i < players[0].p_cards.size(); i++){
//        cout << printing_cards(players[0].p_cards[i]) << endl;
//    }
//
//    int test_card = card_index(players[0].p_cards);
//    cout << printing_cards(players[0].p_cards[test_card]) << endl;


}
