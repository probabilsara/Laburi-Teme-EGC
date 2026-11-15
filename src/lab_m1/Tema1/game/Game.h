// owns 2 players, whose turns it is, runs attack resolution

#pragma once
#include "Player/Player.h"

class Game{
public:
    Game();
    const Player& getPlayer() const;
    const Player& getOpponent() const;
    bool isPlayerTurn() const;
    bool playCard(size_t index);
    void playOpponentTurn();
    void endRound();
    bool isGameOver();

private:
    Player player, opponent;
    bool isPlayerRound = true; // false -> opponent's turn
};

