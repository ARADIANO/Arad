#ifndef AGENT_H
#define AGENT_H

#include <QString>

class Cell;

enum Players {
    A,
    B
};

enum Agents{
    SCOUT,
    SNIPER,
    SERGEANT
};

class Agent {
protected:
    const enum Agents m_type;
    const enum Players m_owner;
    const int m_hp;
    const int m_diceCount;
    Cell* m_currentCell;

public:
    Agent(const enum Agents &type,const enum Players &owner,
          const int &hp, const int &diceCount);
    virtual ~Agent() = default;

    enum Agents getType() const { return m_type; }
    enum Players getOwner() const { return m_owner; }
    int getHP() const { return m_hp; }
    Cell* currentCell() const { return m_currentCell; }

    void setCell(Cell* cell) { m_currentCell = cell; }

    virtual bool canMoveTo(Cell* target) = 0;
    virtual int getAttackDices() const { return m_diceCount; }
    virtual bool canPerformScout() const { return false; }
    virtual bool canPerformControl() const { return false; }
    virtual bool canPerformRelease() const { return false; }
};

class Scout : public Agent {
public:
    Scout(enum Players owner) : Agent(SCOUT, owner, 5, 1) {}
    bool canMoveTo(Cell* target) override;
    bool canPerformScout() const override{ return true; }

};

class Sniper : public Agent {
public:
    Sniper(enum Players owner) : Agent(SNIPER, owner, 4, 3) {}
    bool canMoveTo(Cell* target) override;
};


class Sergeant : public Agent {
public:
    Sergeant(enum Players owner) : Agent(SERGEANT, owner, 3, 1) {}
    bool canMoveTo(Cell* target) override;
    bool canPerformControl() const override{ return true; }
    bool canPerformRelease() const override{ return true; }
};

#endif // AGENT_H
