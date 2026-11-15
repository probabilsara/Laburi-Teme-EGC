#include "Player.h"
#include <algorithm>
#include <chrono>
#include <random>

Player::Player()
    : hero(CardType::Hero){
        initDeck();
        initHand();
       // initMana();
}

void Player::initDeck(){

    deck.reserve(30);
    for(int i = 0; i < 10; i++){ deck.push_back(CardType::Knight);}
    for(int i = 0; i < 5; i++){ deck.push_back(CardType::SpecialKnight);}
    for(int i = 0; i < 7; i++){ deck.push_back(CardType::Witch);}
    for(int i = 0; i < 5; i++){ deck.push_back(CardType::Ghost);}
    for(int i = 0; i < 3; i++){ deck.push_back(CardType::Giant);}

    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count(); // wtf may need to change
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
const std::vector<Card>& Player::getBoard() const{
    return board;
}

void Player::drawCard(){
    if(deck.empty())
        return;
    
    Card topCard = deck.back();
    deck.pop_back();
    hand.addCard(topCard);
}

const Card& Player::getHero() const{
    return hero;
}

const Mana& Player::getMana() const{
    return mana;
}

void Player::startTurn(){
    mana.addMana();
    drawCard();
}

bool Player::playCard(size_t index){
    if(index >= hand.getCards().size()) return false;

    Card currentCard = hand.getCards()[index];
    if(mana.canSpend(currentCard.getManaCost())){
        mana.spend(currentCard.getManaCost());
        hand.removeCard(index, currentCard);
        board.push_back(currentCard);
        return true;
    }

    return false;
}