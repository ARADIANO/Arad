#ifndef GAMECONTROL_H
#define GAMECONTROL_H

#include <QObject>
#include <memory>
#include <random>
#include "player.h"
#include "boardlinkedlist.h"
#include "agent.h"

class GameControl : public QObject
{
    Q_OBJECT
    std::unique_ptr<Player> m_playerA;
    std::unique_ptr<Player> m_playerB;
    BoardLinkedList* m_board;
    Players m_currentTurn;
    Agents m_currentCard;
    int m_lastDiceResult;
    std::mt19937 m_rng;

public:
    explicit GameControl(std::unique_ptr<Player> playerA,
                         std::unique_ptr<Player> playerB,
                         BoardLinkedList* board,
                         QObject *parent = nullptr);

    void startGame();
    Player* currentPlayer() const;
    Player* otherPlayer() const;
    Players currentPlayerId() const { return m_currentTurn; }
    Agents currentCard() const { return m_currentCard; }

    QString getPlayerInfo(Players player) const;
    QString getMiddleInfo() const;



    int calculateAttackModifier(Agent* attacker, Agent* defender);

    int rollDice();

    void checkWinCondition();

signals:
    void playerInfoUpdated(Players player, const QString& info);
    void middleInfoUpdated(const QString& info);
    void turnChanged(Players player);
    void actionButtonsEnabled(bool enabled, Agents agentType);
    void boardChanged();
    void gameOver(Players winner);
    void diceRolled(int result);

public slots:
    void endTurn();
    void moveAgent(Agent* agent, Cell* target);
    void attack(Agent* attacker, Agent* defender);
    void scoutAction(Agent* scout, Cell* target);
    void controlAction(Agent* sergeant, Cell* target);
    void releaseAction(Agent* sergeant, Cell* target);

private:
    bool validateAction(Agent* agent, Agents expectedType);
    void endTurnInternal();
};

#endif // GAMECONTROL_H
