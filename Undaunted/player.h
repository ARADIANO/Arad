#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include <QString>
#include <deque>
#include <memory>
#include <optional>
#include "agent.h"

enum Players {
    A,
    B
};

class Player {
private:
    QString m_name;
    enum Players m_type_id;
    std::deque<enum Agents> m_deck;

    std::unique_ptr<Scout> scout_piece;
    std::unique_ptr<Sniper> sniper_piece;
    std::unique_ptr<Sergeant> sergeant_piece;

    int m_controlledCellsCount;

public:
    Player(QString playerName, Players type);

    void addCardToDeck(enum Agents agentType);
    void shuffleDeck();
    std::optional<enum Agents> playTopCard();
    void removeCardPermanently(enum Agents agentType);

    void deployScout(std::unique_ptr<Scout> scout);
    void deploySniper(std::unique_ptr<Sniper> sniper);
    void deploySergeant(std::unique_ptr<Sergeant> sergeant);

    Scout* getScout() const;
    Sniper* getSniper() const;
    Sergeant* getSergeant() const;

    void destroyPiece(enum Agents agentType);
    std::shared_ptr<Agent> findPiece(enum Agents agentType);

    void incrementControl();
    void decrementControl();
    void setControlCount(int count);

    bool hasLost() const;
    bool hasWon() const;

    bool hasCardsOfType(enum Agents agentType) const;

    bool hasPiece(enum Agents agentType) const;
    QString getTypeIdString() const;
    int getTotalPiecesCount() const;

    QString getName() const { return m_name; }
    Players getTypeId() const { return m_type_id; }
    int getControlCount() const { return m_controlledCellsCount; }
    size_t getDeckSize() const { return m_deck.size(); }
    const std::deque<enum Agents>& getDeck() const { return m_deck; }
};

#endif // PLAYER_H
