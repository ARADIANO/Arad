#include "player.h"
#include <algorithm>
#include <random>
#include <ctime>

Player::Player(QString playerName)
    : m_name(playerName), m_controlledCellsCount(0) {}

void Player::addCardToDeck(QString agentType) {
    m_deck.push_back(agentType);
}

void Player::shuffleDeck() {
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(m_deck.begin(), m_deck.end(), g);
}

QString Player::playTopCard() {
    if (m_deck.empty()) return "";

    QString currentCard = m_deck.front();
    m_deck.pop_front();
    m_deck.push_back(currentCard);

    return currentCard;
}

void Player::removeCardPermanently(QString agentType) {
    auto it = std::find(m_deck.begin(), m_deck.end(), agentType);
    if (it != m_deck.end()) {
        m_deck.erase(it);
    }
}

void Player::deployPiece(std::shared_ptr<Agent> piece) {
    m_activePieces.push_back(piece);
}

void Player::destroyPiece(QString agentType) {
    m_activePieces.erase(
        std::remove_if(m_activePieces.begin(), m_activePieces.end(),
                       [&](std::shared_ptr<Agent> p) { return p->getType() == agentType; }),
        m_activePieces.end()
        );
}

std::shared_ptr<Agent> Player::findPiece(QString agentType) {
    for (auto& piece : m_activePieces) {
        if (piece->getType() == agentType) return piece;
    }
    return nullptr;
}

bool Player::hasLost() const {
    return m_activePieces.empty();
}

bool Player::hasWon() const {
    return m_controlledCellsCount >= 7;
}
