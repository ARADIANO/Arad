#ifndef CELL_H
#define CELL_H

#include <QString>

class Cell
{
    QString m_id;
    int m_type;

public:

    Cell() : m_type(0) {}
    Cell(const QString &id, int type):m_id(id), m_type(type){}

    QString id() const { return m_id; }
    int type() const { return m_type; }

};

struct CellNode {
    Cell data;
    CellNode* next;

    CellNode(const Cell& c) : data(c), next(nullptr) {}
};
#endif
