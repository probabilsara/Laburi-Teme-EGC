#include "Player.h"
#include <algorithm>
#include <random>

Player::Player()
    : hero(CardType::Hero){
        initDeck();
        initHand();
}

void Player::initDeck(){

    deck.reserve(30);
    for(int i = 0; i < 10; i++){ deck.push_back(CardType::Knight);}
    for(int i = 0; i < 5; i++){ deck.push_back(CardType::SpecialKnight);}
    for(int i = 0; i < 7; i++){ deck.push_back(CardType::Witch);}
    for(int i = 0; i < 5; i++){ deck.push_back(CardType::Ghost);}
    for(int i = 0; i < 3; i++){ deck.push_back(CardType::Giant);}

    std::random_device rd; // random seed
    std::mt19937 rng(rd()); // random number generator, seeded with it (so we have a different deck every run)

    const SpecialAbility abilities[] = { SpecialAbility::LifeSteal, 
                                        SpecialAbility::Charge,
                                        SpecialAbility::Tank, 
                                        SpecialAbility::Silence };
    bool hasSpecial[6] = {false};

    for(Card& card : deck){
        int t = (int)card.getType();

        if(!hasSpecial[t]){
            card.setAbility(abilities[rng() % 4]);
            hasSpecial[t] = true;
        }
    }

    std::shuffle(deck.begin(), deck.end(), rng);
}

void Player::initHand(){
    for(int i = 0; i < 5; i ++){
        drawCard();
    }
}

const std::vector<Card>& Player::getDeck() const{
    return deck;
}

const Hand& Player::getHand() const{
    return hand;
}
const std::vector<Card>& Player::getBoard() const{
    return board;
}

void Player::drawCard(){
    if(deck.empty())
        return;
    
    Card topCard = deck.back();
    deck.pop_back();
    hand.addCard(topCard);
}

const Card& Player::getHero() const{
    return hero;
}

const Mana& Player::getMana() const{
    return mana;
}

void Player::startTurn(){
    mana.addMana();
    drawCard();
    for(Card& card : board)
        card.setCanAttack(true);
}

bool Player::playCard(size_t index){
    if(index >= hand.getCards().size()) return false;

    Card currentCard = hand.getCards()[index];
    if(mana.canSpend(currentCard.getManaCost())){
        mana.spend(currentCard.getManaCost());
        hand.removeCard(index, currentCard);

        if(currentCard.getAbility() == SpecialAbility::Charge)
            currentCard.setCanAttack(true);
        
        board.push_back(currentCard);
        return true;
    }

    return false;
}

void Player::damageHero(int damage){
    hero.takeDamage(damage);
}

void Player::damageBoardCard(size_t index, int damage){
    if(index < board.size())
        board[index].takeDamage(damage);
}

void Player::setAttacked(size_t index){
    if(index < board.size())
        board[index].setCanAttack(false);
}

void Player::healHero(int value){
    hero.heal(value);
}

bool Player::hasTank() const{
    for(const Card& card : board)
        if(card.getAbility() == SpecialAbility::Tank)
            return true;
    return false;
}

// silence removes only lifesteal and tank
bool Player::canBeSilenced(size_t index) const{
    if(index >= board.size())
        return false;
    
    SpecialAbility a = board[index].getAbility();
    if(a == SpecialAbility::LifeSteal || a == SpecialAbility::Tank)
        return true;
    
    return false;
}

void Player::silenceBoardCard(size_t index){
    if(canBeSilenced(index))
        board[index].setAbility(SpecialAbility::None);
}

void Player::removeDestroyedCards(){
    // from the end to the start, so erasing a card doesn't shift the ones not checked yet
    for(int i = (int)board.size() - 1; i >= 0; i--)
        if(board[i].isDestroyed())
            board.erase(board.begin() + i);
}
