#include "Game.h"

#include <cstdlib>
#include <ctime>
#include <vector>

Game::Game() {
    srand((unsigned)time(nullptr)); // different opponent moves every run
    player.startTurn();
}

const Player& Game::getPlayer() const{
    return player;
}

const Player& Game::getOpponent() const{
    return opponent;
}

bool Game::isPlayerTurn() const{
    return isPlayerRound;
}

bool Game::playCard(size_t index){
    if(!isPlayerRound || isGameOver())
        return false;
    return player.playCard(index);
}

void Game::playOpponentTurn(){
    if(isPlayerRound || isGameOver())
        return;

    // keep playing a random affordable card until none is left
    while(true){
        const std::vector<Card>& hand = opponent.getHand().getCards();
        std::vector<size_t> affordable;
        for(size_t i = 0; i < hand.size(); i++)
            if(opponent.getMana().canSpend(hand[i].getManaCost()))
                affordable.push_back(i);

        if(affordable.empty())
            break;
        opponent.playCard(affordable[rand() % affordable.size()]);
    }

    endRound();
}

void Game::endRound(){
    if(isGameOver())
        return;
    
    isPlayerRound = !isPlayerRound;

    if(isPlayerRound)
        player.startTurn();
    else
        opponent.startTurn();
}

bool Game::isGameOver(){
    if(player.getHero().getHp() <= 0 || opponent.getHero().getHp() <= 0)
        return true;
    return false;
}