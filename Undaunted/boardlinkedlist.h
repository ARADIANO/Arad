#ifndef BOARDLINKEDLIST_H
#define BOARDLINKEDLIST_H

#include "cell.h"
#include "player.h"
#include <QString>
#include <map>
#include <set>
#include <vector>

class BoardLinkedList {
private:
    std::map<Cell*, std::set<Cell*>> cellMap;
    std::vector<Cell*> cellsInOrder;

public:
    BoardLinkedList();
    ~BoardLinkedList();

    bool loadMap(const QString &mapName);
    bool loadScenario(const QString &scenarioName, Player* playerA, Player* playerB);

    std::vector<Cell*> getAllCells() const;
    Cell* findCell(const QString &id) const;
    std::vector<Cell*> BFSsearch(const QString &startId, const QString &targetId);
    std::vector<Cell*> BFSsearch(Cell *startCell, Cell *targetCell);

    const std::vector<Cell*>& getCellsInOrder() const { return cellsInOrder; }

    std::set<Cell*> getNeighbors(Cell* cell) const;
    bool hasCell(const QString &id) const;
    int size() const;
    void clear();
};

#endif // BOARDLINKEDLIST_H
