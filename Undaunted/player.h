#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include <QString>
#include <deque>
#include <memory>
#include "agent.h"

class Player {
    QString m_name;
    std::deque<QString> m_deck;
    std::vector<std::shared_ptr<Agent>> m_activePieces;
    int m_controlledCellsCount;

public:
    Player(QString playerName);

    void addCardToDeck(QString agentType);
    void shuffleDeck();
    QString playTopCard();
    void removeCardPermanently(QString agentType);

    void deployPiece(std::shared_ptr<Agent> piece);
    void destroyPiece(QString agentType);
    std::shared_ptr<Agent> findPiece(QString agentType);

    void incrementControl() { m_controlledCellsCount++; }
    void decrementControl() { m_controlledCellsCount = std::max(0, m_controlledCellsCount - 1); }
    void setControlCount(int count) { m_controlledCellsCount = count; }

    bool hasLost() const;
    bool hasWon() const;

    // Getters
    QString getName() const { return m_name; }
    int getControlCount() const { return m_controlledCellsCount; }
    size_t getDeckSize() const { return m_deck.size(); }
};

#endif
