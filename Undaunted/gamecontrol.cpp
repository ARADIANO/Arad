#include "gamecontrol.h"
#include <QDebug>
#include <random>
#include <chrono>
#include "agent.h"
#include "cell.h"

GameControl::GameControl(std::unique_ptr<Player> playerA,
                         std::unique_ptr<Player> playerB,
                         BoardLinkedList* board,
                         QObject *parent)
    : QObject(parent)
    , m_playerA(std::move(playerA))
    , m_playerB(std::move(playerB))
    , m_board(board)
    , m_currentTurn(A)
    , m_currentCard(SCOUT)
    , m_lastDiceResult(0)
    , m_rng(std::chrono::steady_clock::now().time_since_epoch().count())
{}

void GameControl::startGame()
{
    auto cardOpt = currentPlayer()->playTopCard();
    if (cardOpt.has_value()) {
        m_currentCard = cardOpt.value();
    }

    emit middleInfoUpdated(getMiddleInfo());
    emit playerInfoUpdated(A, getPlayerInfo(A));
    emit playerInfoUpdated(B, getPlayerInfo(B));
    emit turnChanged(m_currentTurn);
    emit actionButtonsEnabled(true, m_currentCard);
}

Player* GameControl::currentPlayer() const
{
    return (m_currentTurn == A) ? m_playerA.get() : m_playerB.get();
}

Player* GameControl::otherPlayer() const
{
    return (m_currentTurn == A) ? m_playerB.get() : m_playerA.get();
}

QString GameControl::getPlayerInfo(Players player) const
{
    const Player* p = (player == A) ? m_playerA.get() : m_playerB.get();
    if (!p) return "Error";

    QString info = QString("<b>%1</b><br>").arg(p->getName());
    info += QString("Controlled Cells: %1/7<br>").arg(p->getControlCount());
    info += QString("Deck Size: %1 cards<br>").arg(p->getDeckSize());
    info += "Pieces:<br>";

    if (p->hasPiece(SCOUT)) {
        info += "• Scout (HP: " + QString::number(p->getScout()->getHP()) + ")";
        if (p->getScout()->currentCell())
            info += " @ " + p->getScout()->currentCell()->getId();
        info += "<br>";
    }

    if (p->hasPiece(SNIPER)) {
        info += "• Sniper (HP: " + QString::number(p->getSniper()->getHP()) + ")";
        if (p->getSniper()->currentCell())
            info += " @ " + p->getSniper()->currentCell()->getId();
        info += "<br>";
    }

    if (p->hasPiece(SERGEANT)) {
        info += "• Sergeant (HP: " + QString::number(p->getSergeant()->getHP()) + ")";
        if (p->getSergeant()->currentCell())
            info += " @ " + p->getSergeant()->currentCell()->getId();
        info += "<br>";
    }

    return info;
}

QString GameControl::getMiddleInfo() const
{
    QString cardName;
    switch (m_currentCard) {
    case SCOUT: cardName = "Scout"; break;
    case SNIPER: cardName = "Sniper"; break;
    case SERGEANT: cardName = "Sergeant"; break;
    }

    QString turnColor = (m_currentTurn == A) ? "Blue" : "Red";
    QString info = QString("<b>Turn: %1</b><br>").arg(turnColor);
    info += QString("Current Card: %1<br>").arg(cardName);
    info += QString("Last Dice: %1").arg(m_lastDiceResult);

    return info;
}

int GameControl::rollDice()
{
    std::uniform_int_distribution<> dis(1, 10);
    m_lastDiceResult = dis(m_rng);
    emit diceRolled(m_lastDiceResult);
    return m_lastDiceResult;
}

int GameControl::calculateAttackModifier(Agent* attacker, Agent* defender)
{
    if (!attacker || !defender || !attacker->currentCell() || !defender->currentCell())
        return 0;

    std::vector<Cell*> path = m_board->BFSsearch(attacker->currentCell(), defender->currentCell());

    if (path.empty()) {
        qDebug() << "No path found between attacker and defender!";
        return 0;
    }else{
        for(auto i:path)
            qDebug()<< "path: "<<i->getId()<<", ";
    }

    int totalShield = 0;
    for (size_t i = 1; i < path.size() - 1; i++) {
        totalShield += path[i]->landShield();
    }

    int attackModifier = totalShield + defender->getHP();

    return std::min(attackModifier, 10);
}

void GameControl::checkWinCondition()
{
    if (m_playerA->hasWon()) {
        emit gameOver(A);
        emit actionButtonsEnabled(false, m_currentCard);
    } else if (m_playerB->hasWon()) {
        emit gameOver(B);
        emit actionButtonsEnabled(false, m_currentCard);
    } else if (m_playerA->hasLost()) {
        emit gameOver(B);
        emit actionButtonsEnabled(false, m_currentCard);
    } else if (m_playerB->hasLost()) {
        emit gameOver(A);
        emit actionButtonsEnabled(false, m_currentCard);
    }
}

bool GameControl::validateAction(Agent* agent, Agents expectedType)
{
    if (!agent) {
        qDebug() << "Agent is null!";
        return false;
    }

    char expectedOwner = (m_currentTurn == A) ? 'A' : 'B';
    if (agent->getOwner() != expectedOwner) {
        qDebug() << "This agent does not belong to you!";
        return false;
    }

    if (agent->getType() != m_currentCard) {
        qDebug() << "Wrong agent type for current card! Current card is" << m_currentCard;
        return false;
    }

    return true;
}

void GameControl::moveAgent(Agent* agent, Cell* target)
{
    if (!validateAction(agent, agent->getType())) return;

    if (!agent->canMoveTo(target)) {
        qDebug() << "Cannot move to this cell!";
        return;
    }

    Cell* oldCell = agent->currentCell();
    if (oldCell) oldCell->removeAgent();

    target->setAgent(std::shared_ptr<Agent>(agent, [](Agent*){}));
    agent->setCell(target);

    emit boardChanged();
    endTurn();
}

void GameControl::attack(Agent* attacker, Agent* defender)
{
    if (!validateAction(attacker, attacker->getType())) return;

    char expectedDefenderOwner = (m_currentTurn == A) ? 'B' : 'A';
    if (defender->getOwner() != expectedDefenderOwner) {
        qDebug() << "Cannot attack your own piece!";
        return;
    }

    int attackModifier = calculateAttackModifier(attacker, defender);
    qDebug() << "Attack modifier:" << attackModifier;

    int diceCount = attacker->getAttackDices();
    bool attackSuccessful = false;

    for (int i = 0; i < diceCount; i++) {
        int diceResult = rollDice();
        qDebug() << "Dice" << i+1 << "result:" << diceResult;

        if (diceResult >= attackModifier) {
            attackSuccessful = true;
            break;
        }
    }

    if (attackSuccessful) {
        qDebug() << "Attack successful!";

        Players defenderPlayer = (defender->getOwner() == 'A') ? A : B;
        Player* defPlayer = (defenderPlayer == A) ? m_playerA.get() : m_playerB.get();

        defPlayer->removeCardPermanently(defender->getType());

        if (!defPlayer->hasCardsOfType(defender->getType())) {
            Cell* defCell = defender->currentCell();
            if (defCell) defCell->removeAgent();
            defPlayer->destroyPiece(defender->getType());
            qDebug() << "Piece removed from board!";
        }
    } else {
        qDebug() << "Attack failed!";
    }

    emit middleInfoUpdated(getMiddleInfo());
    emit boardChanged();
    endTurn();
}

void GameControl::scoutAction(Agent* scout, Cell* target)
{
    if (!validateAction(scout, SCOUT)) return;

    if (scout->currentCell() != target) {
        qDebug() << "Scout must be on the target cell to scout it!";
        return;
    }

    if (m_currentTurn == A) {
        target->setMarkedA(true);
    } else {
        target->setMarkedB(true);
    }

    qDebug() << "Cell" << target->getId() << "scouted by player" << (m_currentTurn == A ? 'A' : 'B');
    emit boardChanged();
    endTurn();
}

void GameControl::controlAction(Agent* sergeant, Cell* target)
{
    if (!validateAction(sergeant, SERGEANT)) return;

    if (sergeant->currentCell() != target) {
        qDebug() << "Sergeant must be on the target cell to control it!";
        return;
    }

    if (target->agent() && target->agent()->getOwner() != sergeant->getOwner()) {
        qDebug() << "Cannot control a cell with enemy piece!";
        return;
    }

    std::shared_ptr<Player> playerPtr;
    if (m_currentTurn == A) {
        playerPtr = std::shared_ptr<Player>(m_playerA.get(), [](Player*){});
        m_playerA->incrementControl();
    } else {
        playerPtr = std::shared_ptr<Player>(m_playerB.get(), [](Player*){});
        m_playerB->incrementControl();
    }

    target->setControl(playerPtr);
    qDebug() << "Cell" << target->getId() << "controlled by player" << (m_currentTurn == A ? 'A' : 'B');

    emit boardChanged();
    checkWinCondition();
    endTurn();
}

void GameControl::releaseAction(Agent* sergeant, Cell* target)
{
    if (!validateAction(sergeant, SERGEANT)) return;

    if (sergeant->currentCell() != target) {
        qDebug() << "Sergeant must be on the target cell to release it!";
        return;
    }

    if (!target->controlledBy() || target->controlledBy()->getTypeId() == m_currentTurn) {
        qDebug() << "Cell is not controlled by enemy!";
        return;
    }

    if (target->agent() && target->agent()->getOwner() != sergeant->getOwner()) {
        qDebug() << "Cannot release a cell with enemy piece!";
        return;
    }

    Players oldOwner = target->controlledBy()->getTypeId();
    Player* oldOwnerPlayer = (oldOwner == A) ? m_playerA.get() : m_playerB.get();
    oldOwnerPlayer->decrementControl();

    target->removeControl();
    qDebug() << "Cell" << target->getId() << "released from enemy control!";

    emit boardChanged();
    checkWinCondition();
    endTurn();
}

void GameControl::endTurn()
{
    endTurnInternal();
}

void GameControl::endTurnInternal()
{
    m_currentTurn = (m_currentTurn == A) ? B : A;

    auto cardOpt = currentPlayer()->playTopCard();
    if (cardOpt.has_value()) {
        m_currentCard = cardOpt.value();
    }

    emit playerInfoUpdated(A, getPlayerInfo(A));
    emit playerInfoUpdated(B, getPlayerInfo(B));
    emit middleInfoUpdated(getMiddleInfo());
    emit turnChanged(m_currentTurn);
    emit actionButtonsEnabled(true, m_currentCard);

    checkWinCondition();
}
