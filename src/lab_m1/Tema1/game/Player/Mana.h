#pragma once

class Mana{
public:
    Mana();
    int getCurrent() const;  
    int getCapacity() const;
    bool canSpend(int cost) const;
    void spend(int cost);
    void addMana(); // called at the end of each round
    static const int maxMana = 10; // may need static

private:
    int current;
    int capacity;
};
