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

    static constexpr int HERO_TARGET = -1; // target index meaning "the enemy hero"
    bool attack(size_t attackerIndex, int targetIndex);

    // silence
    bool isChoosingSilenceTarget() const;
    bool silence(bool onOpponentBoard, size_t index);
    void cancelSilence();

private:
    Player player, opponent;
    bool isPlayerRound = true; // false -> opponent's turn
    bool choosingSilenceTarget = false;
    bool resolveAttack(Player& player, Player& opponent, size_t attackerIndex, int targetIndex);
    static bool anyCanBeSilenced(const Player& p);
};
