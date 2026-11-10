#include "Card.h"

Card::Card(CardType type)
    : type(type){
        initStats();
}

// Getters
CardType Card::getType() const{
    return type;
}

float Card::getX() const{
    return x;
}

float Card::getY() const{
    return y;
}

int Card::getHp() const{
    return hp;
}

int Card::getAtk() const{
    return atk;
}

int Card::getManaCost() const{
    return manaCost;
}

// Setters
void Card::setPosition(float newX, float newY){
    x = newX;
    y = newY;
}

// Methods
void Card::takeDamage(int damagePts){
    if(hp <= damagePts)
        hp = 0;
    else hp -= damagePts;
}

bool Card::isDestroyed() const{
    return hp <= 0;
}

void Card::initStats(){
    switch (type){
        case CardType::Hero:
            hp = 30;
            atk = 0;
            manaCost = 0;
            break;
        case CardType::Knight:
            hp = 5;
            atk = 4;
            manaCost = 4;
            break;
        
        case CardType::SpecialKnight:
            hp = 2;
            atk = 8;
            manaCost = 5;
            break;
        
        case CardType::Witch:
            hp = 7;
            atk = 2;
            manaCost = 3;
            break;
        
        case CardType::Ghost:
            hp = 1;
            atk = 2;
            manaCost = 1;
            break;
        
        case CardType::Giant:
            hp = 10;
            atk = 1;
            manaCost = 2;
            break;
    }
}
