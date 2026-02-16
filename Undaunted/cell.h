#ifndef CELL_H
#define CELL_H

#include <QString>
#include <memory>
#include "agent.h"

struct NeighborNode {
    class Cell* neighbor;
    NeighborNode* next;
    NeighborNode(class Cell* c) : neighbor(c), next(nullptr) {}
};

class Cell
{
private:
    QString m_id;
    int m_landShield;
    bool m_isMarkedA;
    bool m_isMarkedB;
    char m_controlledBy;
    std::shared_ptr<Agent> m_occupyingAgent;

    NeighborNode* m_neighborsHead;

public:
    Cell() : m_landShield(0), m_isMarkedA(false), m_isMarkedB(false),
        m_controlledBy('N'), m_occupyingAgent(nullptr), m_neighborsHead(nullptr) {}

    Cell(const QString &id, int type)
        : m_id(id), m_landShield(type), m_isMarkedA(false), m_isMarkedB(false),
        m_controlledBy('N'), m_occupyingAgent(nullptr), m_neighborsHead(nullptr) {}

    ~Cell() {
        NeighborNode* current = m_neighborsHead;
        while (current != nullptr) {
            NeighborNode* next = current->next;
            delete current;
            current = next;
        }
    }

    QString id() const { return m_id; }
    int landShield() const { return m_landShield; }
    char controlledBy() const { return m_controlledBy; }
    bool isMarked(char player) const { return (player == 'A') ? m_isMarkedA : m_isMarkedB; }
    std::shared_ptr<Agent> agent() const { return m_occupyingAgent; }
    NeighborNode* neighbors() const { return m_neighborsHead; }

    void setMark(char player) { (player == 'A') ? m_isMarkedA = true : m_isMarkedB = true; }
    void setControl(char player) { m_controlledBy = player; }
    void setAgent(std::shared_ptr<Agent> a) { m_occupyingAgent = a; }
    void removeAgent() { m_occupyingAgent = nullptr; }

    void addNeighbor(Cell* neighborCell) {
        if (!neighborCell) return;
        NeighborNode* newNode = new NeighborNode(neighborCell);
        newNode->next = m_neighborsHead;
        m_neighborsHead = newNode;
    }
};

struct CellNode {
    Cell data;
    CellNode* next;

    CellNode(const Cell& c) : data(c), next(nullptr) {}
};

#endif // CELL_H
