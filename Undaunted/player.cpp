#include "player.h"
#include <algorithm>
#include <random>
#include <optional>

Player::Player(QString playerName, Players id)
    : m_name(playerName),
    m_type_id(id),
    m_controlledCellsCount(0)
{
    scout_piece = std::make_unique<Scout>(id);
    sniper_piece= std::make_unique<Sniper>(id);
    sergeant_piece= std::make_unique<Sergeant>(id);
}


void Player::addCardToDeck(enum Agents agentType) {
    m_deck.push_back(agentType);
}

void Player::shuffleDeck() {
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(m_deck.begin(), m_deck.end(), g);
}

std::optional<enum Agents> Player::playTopCard() {
    if (m_deck.empty()) {
        return std::nullopt;
    }

    enum Agents currentCard = m_deck.front();
    m_deck.pop_front();
    m_deck.push_back(currentCard);

    return currentCard;
}

void Player::removeCardPermanently(enum Agents agentType) {
    auto it = std::find(m_deck.begin(), m_deck.end(), agentType);
    if (it != m_deck.end()) {
        m_deck.erase(it);
    }
}


void Player::deployScout(std::unique_ptr<Scout> scout) {
    scout_piece = std::move(scout);
}

void Player::deploySniper(std::unique_ptr<Sniper> sniper) {
    sniper_piece = std::move(sniper);
}

void Player::deploySergeant(std::unique_ptr<Sergeant> sergeant) {
    sergeant_piece = std::move(sergeant);
}

Scout* Player::getScout() const {
    return scout_piece.get();
}

Sniper* Player::getSniper() const {
    return sniper_piece.get();
}

Sergeant* Player::getSergeant() const {
    return sergeant_piece.get();
}

void Player::destroyPiece(enum Agents agentType) {
    switch(agentType) {
    case SCOUT:
        scout_piece.reset();
        break;
    case SNIPER:
        sniper_piece.reset();
        break;
    case SERGEANT:
        sergeant_piece.reset();
        break;
    }
}

std::shared_ptr<Agent> Player::findPiece(enum Agents agentType) {
    switch(agentType) {
    case SCOUT:
        if (scout_piece) {
            return std::shared_ptr<Agent>(scout_piece.get(), [](Agent*){});
        }
        break;
    case SNIPER:
        if (sniper_piece) {
            return std::shared_ptr<Agent>(sniper_piece.get(), [](Agent*){});
        }
        break;
    case SERGEANT:
        if (sergeant_piece) {
            return std::shared_ptr<Agent>(sergeant_piece.get(), [](Agent*){});
        }
        break;
    }
    return nullptr;
}


bool Player::hasLost() const {
    return !scout_piece && !sniper_piece && !sergeant_piece;
}

bool Player::hasWon() const {
    return m_controlledCellsCount >= 7;
}

bool Player::hasCardsOfType(enum Agents agentType) const
{
    return std::find(m_deck.begin(), m_deck.end(), agentType) != m_deck.end();
}

void Player::incrementControl() {
    m_controlledCellsCount++;
}

void Player::decrementControl() {
    m_controlledCellsCount = std::max(0, m_controlledCellsCount - 1);
}

void Player::setControlCount(int count) {
    m_controlledCellsCount = count;
}


bool Player::hasPiece(enum Agents agentType) const {
    switch(agentType) {
    case SCOUT:   return scout_piece != nullptr;
    case SNIPER:  return sniper_piece != nullptr;
    case SERGEANT: return sergeant_piece != nullptr;
    default:      return false;
    }
}

QString Player::getTypeIdString() const {
    return (m_type_id == A) ? "A" : "B";
}

int Player::getTotalPiecesCount() const {
    int count = 0;
    if (scout_piece) count++;
    if (sniper_piece) count++;
    if (sergeant_piece) count++;
    return count;
}
