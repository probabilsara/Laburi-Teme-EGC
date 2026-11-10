#include "Player.h"
#include <algorithm>
#include <chrono>
#include <random>

Player::Player(){
    initDeck();
    initHand();
}

void Player::initDeck(){

    deck.reserve(30);
    for(int i = 0; i < 10; i++){ deck.push_back(CardType::Knight);}
    for(int i = 0; i < 5; i++){ deck.push_back(CardType::SpecialKnight);}
    for(int i = 0; i < 7; i++){ deck.push_back(CardType::Witch);}
    for(int i = 0; i < 5; i++){ deck.push_back(CardType::Ghost);}
    for(int i = 0; i < 3; i++){ deck.push_back(CardType::Giant);}

    
    // deck.push_back(SpecialCardType::Heal);
    // deck.push_back(SpecialCardType::LifeSteal);
    // deck.push_back(SpecialCardType::Charge);
    // deck.push_back(SpecialCardType::Tank);
    // deck.push_back(SpecialCardType::Silence);

    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::shuffle(deck.begin(), deck.end(), std::default_random_engine(seed));
    // std::shuffle(deck.begin(), deck.end());
}

void Player::initHand(){
    for(int i = 0; i < 5; i ++){
        drawCard();
    }
}

const std::vector<Card>& Player::getDeck() const{
    return deck;
}

const Hand& Player::getHand() const{
    return hand;
}

void Player::drawCard(){
    if(deck.empty())
        return;
    
    Card topCard = deck.back();
    deck.pop_back();
    hand.addCard(topCard);
}
