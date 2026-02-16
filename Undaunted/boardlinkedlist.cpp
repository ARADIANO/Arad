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

bool BoardLinkedList::loadScenario(const QString &scenarioName, Player* playerA, Player* playerB) {
    QString filePath = ":/maps/" + scenarioName + ".txt";
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Scenario file not found: " << filePath;
        return false;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList firstSplit = line.split(":");
        if (firstSplit.size() < 2) continue;

        QString cellId = firstSplit[0].trimmed();
        QStringList secondSplit = firstSplit[1].split(",");
        if (secondSplit.size() < 2) continue;

        char owner = secondSplit[0].trimmed().toStdString()[0];
        QString typeOrAction = secondSplit[1].trimmed();

        Cell* targetCell = findCell(cellId);
        if (!targetCell) continue;

        Player* ownerPlayer = (owner == 'A') ? playerA : playerB;

        if (typeOrAction == "Mark") {
            targetCell->setMark(owner);
        }
        else if (typeOrAction == "Control") {
            targetCell->setControl(owner);
            ownerPlayer->incrementControl();
        }
        else {
            std::shared_ptr<Agent> agent = nullptr;
            if (typeOrAction == "Sniper") agent = std::make_shared<Sniper>(owner);
            else if (typeOrAction == "Scout") agent = std::make_shared<Scout>(owner);
            else if (typeOrAction == "Seargeant") agent = std::make_shared<Sergeant>(owner);

            if (agent) {
                targetCell->setAgent(agent);
                agent->setCell(targetCell);
                ownerPlayer->deployPiece(agent);

                int cardsToAdd = (typeOrAction == "Scout") ? 4 : 3;
                for(int i=0; i<cardsToAdd; ++i) ownerPlayer->addCardToDeck(typeOrAction);
            }
        }
    }
    playerA->shuffleDeck();
    playerB->shuffleDeck();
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

        if (Cell* n = findCell(prefix + QString::number(num + 1))) cell->addNeighbor(n);
        if (Cell* n = findCell(prefix + QString::number(num - 1))) cell->addNeighbor(n);
        if (Cell* n = findCell(otherPrefix + QString::number(num))) cell->addNeighbor(n);

        if (prefix == "A") {
            if (Cell* n = findCell("B" + QString::number(num - 1))) cell->addNeighbor(n);
        } else {
            if (Cell* n = findCell("A" + QString::number(num + 1))) cell->addNeighbor(n);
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
