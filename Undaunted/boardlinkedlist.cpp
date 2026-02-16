#include "boardlinkedlist.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

BoardLinkedList::BoardLinkedList() : head(nullptr) {}

BoardLinkedList::~BoardLinkedList() { clear(); }

bool BoardLinkedList::loadMap(const QString &mapName) {
    clear();
    QString filePath = ":/maps/" + mapName + ".txt";
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;

    QTextStream in(&file);
    CellNode* last = nullptr;

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        QStringList parts = line.split("|", Qt::SkipEmptyParts);

        for (const QString &p : parts) {
            QStringList data = p.trimmed().split(":");
            if (data.size() != 2) continue;

            Cell* newCell = new Cell(data[0], data[1].toInt());
            CellNode* node = new CellNode(*newCell);

            cellMap[newCell->id()] = &(node->data);

            if (!head) { head = node; last = node; }
            else { last->next = node; last = node; }
        }
    }

    establishConnections();
    return true;
}

Cell* BoardLinkedList::findCell(const QString &id) const {
    auto it = cellMap.find(id);
    return (it != cellMap.end()) ? it->second : nullptr;
}

void BoardLinkedList::establishConnections() {
    for (auto const& [id, cell] : cellMap) {
        QString prefix = id.left(1);
        int num = id.mid(1).toInt();
        QString otherPrefix = (prefix == "A") ? "B" : "A";


        if (Cell* neighbor = findCell(prefix + QString::number(num + 1))) cell->addNeighbor(neighbor);
        if (Cell* neighbor = findCell(prefix + QString::number(num - 1))) cell->addNeighbor(neighbor);

        if (Cell* neighbor = findCell(otherPrefix + QString::number(num))) cell->addNeighbor(neighbor);
        if (prefix == "A") {
            if (Cell* neighbor = findCell("B" + QString::number(num - 1))) cell->addNeighbor(neighbor);
        } else {
            if (Cell* neighbor = findCell("A" + QString::number(num + 1))) cell->addNeighbor(neighbor);
        }
    }
}

void BoardLinkedList::clear() {
    CellNode* current = head;
    while (current) {
        CellNode* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    cellMap.clear();
}
