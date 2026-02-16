#ifndef AGENT_H
#define AGENT_H

#include <QString>
#include <vector>

class Cell;

class Agent {
protected:
    QString m_type;
    char m_owner;
    int m_hp;
    int m_maxHp;
    int m_diceCount;
    Cell* m_currentCell;

public:
    Agent(QString type, char owner, int hp, int diceCount);
    virtual ~Agent() = default;

    QString getType() const { return m_type; }
    char getOwner() const { return m_owner; }
    int getHP() const { return m_hp; }
    Cell* currentCell() const { return m_currentCell; }

    void setCell(Cell* cell) { m_currentCell = cell; }
    void reduceHP(int amount) { m_hp -= amount; }
    bool isDead() const { return m_hp <= 0; }

    virtual bool canMoveTo(Cell* target) = 0;
    virtual int getAttackDices() const { return m_diceCount; }
};

class Scout : public Agent {
public:
    Scout(char owner) : Agent("Scout", owner, 5, 1) {}
    bool canMoveTo(Cell* target) override;
};

class Sniper : public Agent {
public:
    Sniper(char owner) : Agent("Sniper", owner, 4, 3) {}
    bool canMoveTo(Cell* target) override;
};


class Sergeant : public Agent {
public:
    Sergeant(char owner) : Agent("Sergeant", owner, 3, 1) {}
    bool canMoveTo(Cell* target) override;
};

#endif // AGENT_H
