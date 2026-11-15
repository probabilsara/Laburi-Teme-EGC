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

bool Game::anyCanBeSilenced(const Player& p){
    for(size_t i = 0; i < p.getBoard().size(); i++){
        if(p.canBeSilenced(i))
            return true;
    }

    return false;
}

bool Game::playCard(size_t index){
    if(!isPlayerRound || isGameOver() || choosingSilenceTarget || !player.playCard(index))
        return false;

    if(player.getBoard().back().getAbility() == SpecialAbility::Silence && (anyCanBeSilenced(player) || anyCanBeSilenced(opponent)))
        choosingSilenceTarget = true;
    
    return true;
}

bool Game::isChoosingSilenceTarget() const{
    return choosingSilenceTarget;
}

bool Game::silence(bool onOpponentBoard, size_t index){
    Player* owner = &player;
    if(onOpponentBoard)
        owner = &opponent;

    if(!choosingSilenceTarget || !owner->canBeSilenced(index))
        return false;
    owner->silenceBoardCard(index);
    choosingSilenceTarget = false;

    return true;
}

void Game::cancelSilence(){
    choosingSilenceTarget = false;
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

        // Silence: remove Lifesteal / Tank from a random one of the player's cards
        if(opponent.getBoard().back().getAbility() == SpecialAbility::Silence){
            std::vector<size_t> targets;
            for(size_t i = 0; i < player.getBoard().size(); i++)
                if(player.canBeSilenced(i))
                    targets.push_back(i);
            if(!targets.empty())
                player.silenceBoardCard(targets[rand() % targets.size()]);
        }
    }

    // attack with every card that can, at a random target (an enemy card or the hero)
    while(!isGameOver()){
        const std::vector<Card>& board = opponent.getBoard();
        int attackerIndex = -1;
        for(size_t i = 0; i < board.size(); i++)
            if(board[i].canAttack()){
                attackerIndex = (int)i;
                break;
            }
        if(attackerIndex == -1) break;

        // tank check
        std::vector<int> targets;
        const std::vector<Card>& playerBoard = player.getBoard();
        for(size_t i = 0; i < playerBoard.size(); i++)
            if(!player.hasTank() || playerBoard[i].getAbility() == SpecialAbility::Tank)
                targets.push_back((int)i);
        if(!player.hasTank())
            targets.push_back((int)HERO_TARGET);

        resolveAttack(opponent, player, attackerIndex, targets[rand() % targets.size()]);
    }

    endRound();
}

void Game::endRound(){
    if(isGameOver())
        return;

    choosingSilenceTarget = false;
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

bool Game::attack(size_t attackerIndex, int targetIndex){
    if(!isPlayerRound || isGameOver() || choosingSilenceTarget)
        return false;
    return resolveAttack(player, opponent, attackerIndex, targetIndex);
}

// player = the side attacking, opponent = the side being attacked
// (on the opponent's turn it's called with the two swapped)
bool Game::resolveAttack(Player& player, Player& opponent, size_t attackerIndex, int targetIndex){
    const std::vector<Card>& playerBoard = player.getBoard();
    const std::vector<Card>& opponentBoard = opponent.getBoard();
    if(attackerIndex >= playerBoard.size() || !playerBoard[attackerIndex].canAttack())
        return false;
    if(targetIndex != HERO_TARGET && (targetIndex < 0 || (size_t)targetIndex >= opponentBoard.size()))
        return false;

    // tank check
    bool targetIsTank = targetIndex != HERO_TARGET &&
                        opponentBoard[targetIndex].getAbility() == SpecialAbility::Tank;
    if(opponent.hasTank() && !targetIsTank)
        return false;

    int myAtk = playerBoard[attackerIndex].getAtk();

    if(targetIndex == HERO_TARGET){
        opponent.damageHero(myAtk); // the hero has 0 ATK, so the attacker takes nothing back
        opponent.getHero().startShake();
    }
    else{
        int theirAtk = opponentBoard[targetIndex].getAtk();
        opponentBoard[targetIndex].startShake();
        // both cards take damage at the same time
        opponent.damageBoardCard(targetIndex, myAtk);
        player.damageBoardCard(attackerIndex, theirAtk);
    }

    // lifesteal
    if(playerBoard[attackerIndex].getAbility() == SpecialAbility::LifeSteal)
        player.healHero(myAtk);

    playerBoard[attackerIndex].startShake();
    player.setAttacked(attackerIndex); // before removing, while the index is still valid
    player.removeDestroyedCards();
    opponent.removeDestroyedCards();
    return true;
}
