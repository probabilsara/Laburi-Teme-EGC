#pragma once
#include "../Card.h"
#include <vector>
#include <iostream>

class Hand{
public:
    Hand();
    const std::vector<Card>& getCards() const;
    void addCard(const Card& card);
    bool removeCard(size_t index, Card& card);

private:
    std::vector<Card> cards;
};
