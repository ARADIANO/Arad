#ifndef CELL_H
#define CELL_H

#include <QString>
#include <memory>
#include "agent.h"
#include "player.h"
class Cell
{
    QString m_id;
    int m_landShield;
    bool m_isMarkedA;
    bool m_isMarkedB;
    std::shared_ptr<Player> m_controlledBy;
    std::shared_ptr<Agent> m_occupyingAgent;

public:
    Cell() : m_landShield(0), m_isMarkedA(false), m_isMarkedB(false),
        m_controlledBy(nullptr), m_occupyingAgent(nullptr) {}

    Cell(const QString &id, int type)
        : m_id(id), m_landShield(type), m_isMarkedA(false), m_isMarkedB(false),
        m_controlledBy(nullptr), m_occupyingAgent(nullptr) {}


    QString getId() const { return m_id; }
    int landShield() const { return m_landShield; }
    bool isMarkedA() const { return m_isMarkedA; }
    bool isMarkedB() const { return m_isMarkedB; }
    std::shared_ptr<Player> controlledBy() const { return m_controlledBy; }
    std::shared_ptr<Agent> agent() const { return m_occupyingAgent; }

    void setMarkedA(const bool &b) {m_isMarkedA = b; }
    void setMarkedB(const bool &b) {m_isMarkedB = b; }
    void setControl(std::shared_ptr<Player> a) { m_controlledBy = a; }
    void setAgent(std::shared_ptr<Agent> a) {
        m_occupyingAgent = a;
        if (a) a->setCell(this);
    }
    void removeControl() { m_controlledBy = nullptr; }
    void  removeAgent() {
        if (m_occupyingAgent) {
            m_occupyingAgent->setCell(nullptr);
            m_occupyingAgent.reset();
        }
    }

};

#endif // CELL_H
