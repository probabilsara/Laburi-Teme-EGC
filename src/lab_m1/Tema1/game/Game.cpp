#include "Game.h"

Game::Game() {}

const Player& Game::getPlayer() const{
    return player;
}

const Player& Game::getOpponent() const{
    return opponent;
}

bool Game::playCard(size_t index){
    return player.playCard(index);
}

// void Game::playGame(Player player, Player opponent){
//     bool isPlayerTurn = true;
//     while(1){
//         if(isPlayerTurn){

//             //addMana();
//             isPlayerTurn = false;
//         }
//         else{


//             isPlayerTurn = true;
//         }
//     }
// }
