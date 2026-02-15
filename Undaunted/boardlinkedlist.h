#ifndef BOARDLINKEDLIST_H
#define BOARDLINKEDLIST_H

#include "cell.h"
#include <QString>

class BoardLinkedList
{
    CellNode* head;
public:
    BoardLinkedList();
    ~BoardLinkedList();

    bool loadMap(const QString &mapName);
    CellNode* getHead() const { return head; }
    void clear();

};

#endif
