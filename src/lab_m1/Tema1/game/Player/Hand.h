#pragma once
#include "../Card.h"
#include <vector>

class Hand{
public:
    Hand();
    const std::vector<Card>& getCards() const;
    void addCard(const Card& card);

private:
    std::vector<Card> cards;
};
