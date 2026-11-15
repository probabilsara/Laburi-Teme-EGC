#pragma once
#include "../Card.h"
#include "Mana.h"
#include "Hand.h"

#include <vector>
#include <random>


class Player{
public:
    Player();
    void initDeck(); // 30 cards: Knight - 10, SpecialKnight - 5, Witch - 7, Ghost - 5, Giant - 3 -------- 1 special card for each (randomly chosen)
    void initHand();
    void initMana();
    const std::vector<Card>& getDeck() const;
    const Hand& getHand() const;
    void drawCard();

    const Card& getHero() const;
    const Mana& getMana() const;
    const std::vector<Card>& getBoard() const;
    
    void startTurn(); // +1 mana capacity, refill, draw a card
    bool playCard(size_t index);

    void damageHero(int damage);
    void damageBoardCard(size_t index, int damage);
    void setAttacked(size_t index);
    void removeDestroyedCards();

    // special abilities
    void healHero(int pts); // lifesteal
    bool hasTank() const;
    bool canBeSilenced(size_t index) const; // has Lifesteal / Tank
    void silenceBoardCard(size_t index);

private:
    std::vector<Card> deck;
    std::vector<Card> board;

    Card hero;
    Hand hand;
    Mana mana;
};
