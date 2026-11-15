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
    None,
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
    // on-screen position: visual state only (mutable), so the scene can animate cards it reads through const refs
    float getX() const;
    float getY() const;
    void setPosition(float newX, float newY) const;
    bool isPlaced() const; // false until the scene gives the card its first position (it then spawns at the deck)

    static constexpr float shakeDuration = 0.4f;
    void startShake() const;
    void updateShake(float dt) const;
    float getShakeAngle() const; // radians, 0 when not shaking

    void takeDamage(int damagePts);
    void heal(int pts); //lifesteal
    bool isDestroyed() const;

    bool canAttack() const;
    void setCanAttack(bool value);

    SpecialAbility getAbility() const;
    void setAbility(SpecialAbility value); // SpecialAbility::None removes it (Silence)

private:
    void initStats();

    CardType type;
    mutable float x = 0, y = 0; // center of the card on screen
    mutable bool placed = false;
    mutable float shakeTimeLeft = 0;
    int hp = 0, atk = 0, manaCost = 0;
    bool attackReady = false;
    SpecialAbility ability = SpecialAbility::None;
};