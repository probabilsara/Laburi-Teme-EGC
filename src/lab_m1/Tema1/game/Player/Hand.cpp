#include "Hand.h"

Hand::Hand() {}

const std::vector<Card>& Hand::getCards() const{
    return cards;
}

void Hand::addCard(const Card& card){
    cards.push_back(card);
}
