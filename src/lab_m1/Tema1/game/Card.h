#pragma once

enum class CardType{
    Hero, // 30 HP, 0 ATK, 0 manaCost
    Knight, // 5 HP, 4 ATK, 4 manaCost
    SpecialKnight, // 2 HP, 8 ATK, 5 manaCost
    Witch, // 7 HP, 2 ATK, 3 manaCost
    Ghost, // 1 HP, 2 ATK, 1 manaCost
    Giant // 10 HP, 1 ATK, 2 manaCost
};

enum class SpecialAbility{
    Heal,
    LifeSteal,
    Charge,
    Tank,
    Silence
};

class Card{
public:
    Card(CardType type);
    
    CardType getType() const;
    int getHp() const;
    int getAtk() const; 
    int getManaCost() const;
    float getX() const;
    float getY() const;
    void setPosition(float newX, float newY);

    void takeDamage(int damagePts);
    bool isDestroyed() const;

private:
    void initStats();

    CardType type;
    float x = 0, y = 0; // center of the card
    int hp = 0, atk = 0, manaCost = 0;
};