// owns 2 players, whose turns it is, runs attack resolution

#pragma once
#include "Player/Player.h"
#include "Player/Mana.h"

class Game{
public:
    Game();
    //void playGame(Player player, Player opponent);
    const Player& getPlayer() const;
    const Player& getOpponent() const;
    bool playCard(size_t index);

private:
    Player player, opponent;
};

