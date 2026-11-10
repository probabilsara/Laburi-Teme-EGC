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
    const std::vector<Card>& getDeck() const;
    const Hand& getHand() const;
    void drawCard();
    // void initBoard() const;

private:
    std::vector<Card> deck;
    std::vector<Card> board;

    Hand hand;
    Mana mana;
};
