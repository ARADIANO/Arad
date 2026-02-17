#include "agent.h"
#include "cell.h"

Agent::Agent(const enum Agents &type, const enum Players &owner,
             const int &hp, const int &diceCount)
    : m_type(type), m_owner(owner), m_hp(hp),
    m_diceCount(diceCount), m_currentCell(nullptr) {}

bool Scout::canMoveTo(Cell* target) {
    if (!target) return false;
    return true;
}

bool Sniper::canMoveTo(Cell* target) {
    if (!target) return false;

    if (this->getOwner() == A) {
        return target->isMarkedA();
    } else {
        return target->isMarkedB();
    }
}

bool Sergeant::canMoveTo(Cell* target) {
    if (!target) return false;

    if (this->getOwner() == A) {
        return target->isMarkedA();
    } else {
        return target->isMarkedB();
    }
}
