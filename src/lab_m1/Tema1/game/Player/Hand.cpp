#include "Hand.h"

Hand::Hand() {}

const std::vector<Card>& Hand::getCards() const{
    return cards;
}

void Hand::addCard(const Card& card){
    cards.push_back(card);
}

// return wether or not the card has been removed +
//      reference to the card do it doesn't get erased and we can put in on the board
bool Hand::removeCard(size_t index, Card& card){ 
    if(index >= cards.size())
        return false;
    
    card = cards[index];
    cards.erase(cards.begin() + index);
    return true;
}