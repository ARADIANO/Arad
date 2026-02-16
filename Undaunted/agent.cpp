#include "agent.h"
#include "cell.h"

Agent::Agent(QString type, char owner, int hp, int diceCount)
    : m_type(type), m_owner(owner), m_hp(hp), m_maxHp(hp),
    m_diceCount(diceCount), m_currentCell(nullptr) {}

bool Scout::canMoveTo(Cell* target) {
    if (!target) return false;
    return true;
}

bool Sniper::canMoveTo(Cell* target) {
    if (!target) return false;
    return target->isMarked(this->getOwner());
}

bool Sergeant::canMoveTo(Cell* target) {
    if (!target) return false;
    return target->isMarked(this->getOwner());
}
