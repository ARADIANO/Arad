#ifndef AGENT_H
#define AGENT_H

#include <QString>

class Cell;

enum Agents{
    SCOUT,
    SNIPER,
    SERGEANT
};

class Agent {
protected:
    const enum Agents m_type;
    const char m_owner;
    const int m_hp;
    const int m_diceCount;
    Cell* m_currentCell;

public:
    Agent(const enum Agents &type,const char &owner,
          const int &hp, const int &diceCount);
    virtual ~Agent() = default;

    enum Agents getType() const { return m_type; }
    char getOwner() const { return m_owner; }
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
    Scout(char owner) : Agent(SCOUT, owner, 5, 1) {}
    bool canMoveTo(Cell* target) override;
    bool canPerformScout() const { return true; }

};

class Sniper : public Agent {
public:
    Sniper(char owner) : Agent(SNIPER, owner, 4, 3) {}
    bool canMoveTo(Cell* target) override;
};


class Sergeant : public Agent {
public:
    Sergeant(char owner) : Agent(SERGEANT, owner, 3, 1) {}
    bool canMoveTo(Cell* target) override;
    bool canPerformControl() const { return true; }
    bool canPerformRelease() const { return true; }
};

#endif // AGENT_H
