#include "boardlinkedlist.h"
#include <QFile>
#include <algorithm>
#include <queue>
#include <QTextStream>
#include <QDebug>
#include <set>

BoardLinkedList::BoardLinkedList() {}

BoardLinkedList::~BoardLinkedList() {
    clear();
}

void BoardLinkedList::clear() {
    for (auto& pair : cellMap) {
        delete pair.first;
    }
    cellMap.clear();
    cellsInOrder.clear();
}

Agents stringToAgentType(const QString& type) {
    if (type == "Scout") return SCOUT;
    if (type == "Sniper") return SNIPER;
    if (type == "Sergeant" || type == "Seargeant") return SERGEANT;
    return SCOUT;
}

bool BoardLinkedList::loadMap(const QString &mapName) {
    clear();

    QString filePath = ":/maps/" + mapName + ".txt";
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Error opening map file:" << filePath;
        return false;
    }

    QTextStream in(&file);
    std::vector<std::vector<Cell*>> grid;

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList parts = line.split("|", Qt::SkipEmptyParts);
        std::vector<Cell*> currentRow;

        for (const QString &p : parts) {
            QStringList data = p.trimmed().split(":");
            if (data.size() != 2) continue;

            Cell* newCell = new Cell(data[0], data[1].toInt());

            cellsInOrder.push_back(newCell);
            currentRow.push_back(newCell);
        }
        grid.push_back(currentRow);
    }
    file.close();

    for (Cell* cell : cellsInOrder) {
        cellMap[cell] = std::set<Cell*>();
    }

    for (size_t r = 0; r < grid.size(); ++r) {
        bool isEvenRow = (r % 2 == 0);
        for (size_t c = 0; c < grid[r].size(); ++c) {
            Cell* cell = grid[r][c];

            if (isEvenRow) {
                if (c > 0)
                    cellMap[cell].insert(grid[r][c-1]);
                if (c + 1 < grid[r].size())
                    cellMap[cell].insert(grid[r][c+1]);

                if (r > 0) {
                    if (c > 0 && c-1 < grid[r-1].size())
                        cellMap[cell].insert(grid[r-1][c-1]);
                    if (c < grid[r-1].size())
                        cellMap[cell].insert(grid[r-1][c]);
                }

                if (r + 1 < grid.size()) {
                    if (c > 0 && c-1 < grid[r+1].size())
                        cellMap[cell].insert(grid[r+1][c-1]);
                    if (c < grid[r+1].size())
                        cellMap[cell].insert(grid[r+1][c]);
                }
            } else {
                if (c > 0)
                    cellMap[cell].insert(grid[r][c-1]);
                if (c + 1 < grid[r].size())
                    cellMap[cell].insert(grid[r][c+1]);

                if (r > 0) {
                    if (c < grid[r-1].size())
                        cellMap[cell].insert(grid[r-1][c]);
                    if (c + 1 < grid[r-1].size())
                        cellMap[cell].insert(grid[r-1][c+1]);
                }

                if (r + 1 < grid.size()) {
                    if (c < grid[r+1].size())
                        cellMap[cell].insert(grid[r+1][c]);
                    if (c + 1 < grid[r+1].size())
                        cellMap[cell].insert(grid[r+1][c+1]);
                }
            }
        }
    }

    qDebug() << "Neighbors for each cell:";
    for (auto c : cellMap) {
        QString neighborList;
        for (auto c2 : c.second)
            neighborList += c2->getId() + ", ";
        qDebug() << c.first->getId() << ": " << neighborList;
    }

    // ========== تست اختصاصی getNeighbors ==========
    qDebug() << "\n========== TESTING getNeighbors FUNCTION ==========";

    // تست ۱: بررسی تابع getNeighbors برای همه سلول‌ها
    for (Cell* cell : cellsInOrder) {
        std::set<Cell*> neighbors = getNeighbors(cell);
        QString neighborIds;
        for (Cell* neighbor : neighbors) {
            neighborIds += neighbor->getId() + " ";
        }
        qDebug() << "Cell" << cell->getId() << "neighbors:" << neighborIds;

        // تست ۲: بررسی تقارن (اگر A همسایه B است، B هم باید همسایه A باشد)
        for (Cell* neighbor : neighbors) {
            std::set<Cell*> neighborOfNeighbor = getNeighbors(neighbor);
            if (neighborOfNeighbor.find(cell) == neighborOfNeighbor.end()) {
                qDebug() << "  ❌ ERROR: Asymmetry detected!"
                         << cell->getId() << "has neighbor" << neighbor->getId()
                         << "but" << neighbor->getId() << "does not have" << cell->getId();
            }
        }
    }

    // تست ۳: بررسی یک سلول خاص (مثلاً مرزی)
    Cell* testCell = findCell("A04"); // سلول مورد نظر را انتخاب کنید
    if (testCell) {
        std::set<Cell*> neighbors = getNeighbors(testCell);
        qDebug() << "\nDetailed test for cell" << testCell->getId() << ":";
        qDebug() << "  Number of neighbors:" << neighbors.size();
        for (Cell* neighbor : neighbors) {
            qDebug() << "  -" << neighbor->getId()
            << "(Shield:" << neighbor->landShield() << ")";
        }
    } else {
        qDebug() << "Test cell A04 not found!";
    }

    // تست ۴: بررسی یک سلول غیرمجاز (nullptr)
    std::set<Cell*> nullNeighbors = getNeighbors(nullptr);
    qDebug() << "\nTesting with nullptr:" << nullNeighbors.empty();

    qDebug() << "========== END OF getNeighbors TEST ==========\n";
    // ===============================================

    return !cellMap.empty();
}


bool BoardLinkedList::loadScenario(const QString &scenarioName, Player* playerA, Player* playerB) {
    QString filePath;

    if (scenarioName.startsWith("scenario")) {
        filePath = ":/maps/" + scenarioName + ".txt";
    } else if (scenarioName.startsWith("map_agent")) {
        filePath = ":/maps/" + scenarioName + ".txt";
    } else {
        filePath = ":/maps/scenario" + scenarioName + ".txt";
    }

    qDebug() << "Attempting to load scenario from:" << filePath;

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Scenario file not found:" << filePath;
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

        QString ownerStr = secondSplit[0].trimmed().toUpper();
        char ownerChar = ownerStr[0].toLatin1();
        QString typeOrAction = secondSplit[1].trimmed();

        Cell* targetCell = findCell(cellId);
        if (!targetCell) {
            qDebug() << "Cell not found:" << cellId;
            continue;
        }

        Player* ownerPlayer = (ownerChar == 'A') ? playerA : playerB;

        if (typeOrAction == "Mark") {
            if (ownerChar == 'A')
                targetCell->setMarkedA(true);
            else if (ownerChar == 'B')
                targetCell->setMarkedB(true);

            qDebug() << "Cell" << cellId << "for player" << ownerChar << "Marked.";
        }
        else if (typeOrAction == "Control") {
            std::shared_ptr<Player> playerPtr;
            if (ownerChar == 'A') {
                playerPtr = std::shared_ptr<Player>(playerA, [](Player*){});
                playerA->incrementControl();
            } else {
                playerPtr = std::shared_ptr<Player>(playerB, [](Player*){});
                playerB->incrementControl();
            }

            targetCell->setControl(playerPtr);
            qDebug() << "Cell" << cellId << "controled by" << ownerChar;
        }
        else {
            std::shared_ptr<Agent> agent = nullptr;
            Players owner = (ownerChar == 'A') ? A : B;

            if (typeOrAction == "Scout") {
                auto scout = std::make_shared<Scout>(owner);
                agent = scout;
                if (owner == A)
                    playerA->setScoutPiece(scout);
                else
                    playerB->setScoutPiece(scout);
            }
            else if (typeOrAction == "Sniper") {
                auto sniper = std::make_shared<Sniper>(owner);
                agent = sniper;
                if (owner == A)
                    playerA->setSniperPiece(sniper);
                else
                    playerB->setSniperPiece(sniper);
            }
            else if (typeOrAction == "Sergeant" || typeOrAction == "Seargeant") {
                auto sergeant = std::make_shared<Sergeant>(owner);
                agent = sergeant;
                if (owner == A)
                    playerA->setSergeantPiece(sergeant);
                else
                    playerB->setSergeantPiece(sergeant);
            }

            if (agent) {
                targetCell->setAgent(agent);
                agent->setCell(targetCell);

                Agents agentType = stringToAgentType(typeOrAction);
                int cardsToAdd = (typeOrAction == "Scout") ? 4 : 3;
                for(int i = 0; i < cardsToAdd; ++i) {
                    ownerPlayer->addCardToDeck(agentType);
                }

                qDebug() << "agent" << typeOrAction << "for player" << ownerChar
                         << "on cell" << cellId;
            }
        }
    }

    playerA->shuffleDeck();
    playerB->shuffleDeck();

    file.close();
    qDebug() << "Scenario successfully loaded:" << scenarioName;
    return true;
}

Cell* BoardLinkedList::findCell(const QString &id) const {
    for (auto& pair : cellMap) {
        if (pair.first->getId() == id) {
            return pair.first;
        }
    }
    return nullptr;
}

std::vector<Cell*> BoardLinkedList::BFSsearch(Cell *startCell, Cell *targetCell) {
    if (!startCell || !targetCell) {
        qDebug() << "Error in BFS: Start or destination cell not found";
        return {};
    }

    std::queue<Cell*> q;
    std::map<Cell*, Cell*> parent;
    std::set<Cell*> visited;

    q.push(startCell);
    visited.insert(startCell);
    parent[startCell] = nullptr;

    bool found = false;

    while (!q.empty() && !found) {
        Cell* curr = q.front();
        q.pop();

        if (curr->getId() == targetCell->getId()) {
            found = true;
            break;
        }

        auto it = cellMap.find(curr);
        if (it != cellMap.end()) {
            for (Cell* neighbor : it->second) {
                if (visited.find(neighbor) == visited.end()) {
                    visited.insert(neighbor);
                    parent[neighbor] = curr;
                    q.push(neighbor);
                }
            }
        }
    }

    std::vector<Cell*> path;
    if (found) {
        for (Cell* v = targetCell; v != nullptr; v = parent[v]) {
            path.push_back(v);
        }
        std::reverse(path.begin(), path.end());

        qDebug() << "The path was found with" << path.size() << "cells";
    } else {
        qDebug() << "A path between" << startCell->getId() << "and" << targetCell->getId() << "not found";
    }

    return path;
}

std::vector<Cell*> BoardLinkedList::BFSsearch(const QString &startId, const QString &targetId) {
    Cell* start = findCell(startId);
    Cell* target = findCell(targetId);

    return BFSsearch(start,target);
}

std::vector<Cell*> BoardLinkedList::getAllCells() const {
    std::vector<Cell*> cells;
    for (auto& pair : cellMap) {
        cells.push_back(pair.first);
    }
    return cells;
}

std::set<Cell*> BoardLinkedList::getNeighbors(Cell* cell) const {
    auto it = cellMap.find(cell);
    if (it != cellMap.end()) {
        return it->second;
    }
    return {};
}

bool BoardLinkedList::hasCell(const QString &id) const {
    return findCell(id) != nullptr;
}

int BoardLinkedList::size() const {
    return cellMap.size();
}
