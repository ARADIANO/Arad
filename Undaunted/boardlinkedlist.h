#ifndef BOARDLINKEDLIST_H
#define BOARDLINKEDLIST_H

#include "cell.h"
#include "player.h"
#include <QString>
#include <map>

class BoardLinkedList {
    CellNode* head;
    std::map<QString, Cell*> cellMap;

    void establishConnections();

public:
    BoardLinkedList();
    ~BoardLinkedList();

    bool loadMap(const QString &mapName);
    bool loadScenario(const QString &scenarioName, Player* playerA, Player* playerB);
    CellNode* getHead() const { return head; }
    Cell* findCell(const QString &id) const;
    void clear();

};

#endif
