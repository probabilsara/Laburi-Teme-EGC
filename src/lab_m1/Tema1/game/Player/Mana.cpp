#include "Mana.h"

Mana::Mana()
    : current(0), capacity(0) {}

int Mana::getCurrent() const{
    return current;
}   

int Mana::getCapacity() const{
    return capacity;
}   

bool Mana::canSpend(int cost) const{
    if(cost <= current)
        return true;
    return false;
}

void Mana::spend(int cost){
    if(!canSpend(cost))
        return;
    current -= cost;
}

void Mana::addMana(){
    if(capacity < maxMana)
        capacity++;
    current = capacity;   
}