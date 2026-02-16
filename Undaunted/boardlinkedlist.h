#ifndef BOARDLINKEDLIST_H
#define BOARDLINKEDLIST_H

#include "cell.h"
#include <QString>
#include <map>

class BoardLinkedList {
    CellNode* head;
    std::map<QString, Cell*> cellMap;

public:
    BoardLinkedList();
    ~BoardLinkedList();

    bool loadMap(const QString &mapName);
    CellNode* getHead() const { return head; }
    Cell* findCell(const QString &id) const;
    void clear();

private:
    void establishConnections();
};

#endif
