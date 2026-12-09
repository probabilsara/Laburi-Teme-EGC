#include "Card.h"
#include <algorithm>
#include <cmath>
#include "utils/glm_utils.h" // glm::pi, glm::radians (math only, no OpenGL)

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
void Card::setPosition(float newX, float newY) const{
    x = newX;
    y = newY;
    placed = true;
}

bool Card::isPlaced() const{
    return placed;
}

void Card::startShake() const{
    shakeTimeLeft = shakeDuration;
}

void Card::updateShake(float dt) const{
    shakeTimeLeft = std::max(0.0f, shakeTimeLeft - dt);
}

// oscillates between -5 and +5 degrees, 5 full swings over shakeDuration, ending at 0
float Card::getShakeAngle() const{
    if(shakeTimeLeft <= 0)
        return 0;
    const float maxAngle = glm::radians(5.0f);
    const float numSwings = 5;
    float elapsed = shakeDuration - shakeTimeLeft;
    return maxAngle * std::sin(elapsed / shakeDuration * numSwings * 2 * glm::pi<float>()); // sinus de +- 5 grade, 5 oscilatii in 0,4s
    // maxAngle - amplitudinea dorita 
    // sin(...) - sinus face o oscilatie completa (sus, jos, inapoi la 0) cand arg parcurge 2pi ---- 5*2pi == 5 oscilatii
}

void Card::setCanAttack(bool value){
    attackReady = value;
}

SpecialAbility Card::getAbility() const{
    return ability;
}

void Card::setAbility(SpecialAbility value){
    ability = value;
}


// Methods
void Card::takeDamage(int damagePts){
    if(hp <= damagePts)
        hp = 0;
    else hp -= damagePts;
}

void Card::heal(int pts){
    hp += pts;
}

bool Card::isDestroyed() const{
    return hp <= 0;
}

bool Card::canAttack() const{
    return attackReady;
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
