#ifndef BOARDWINDOW_H
#define BOARDWINDOW_H

#include <QWidget>
#include <QGridLayout>
#include "boardlinkedlist.h"

namespace Ui {
class BoardWindow;
}

class BoardWindow : public QWidget
{
    Q_OBJECT
    Ui::BoardWindow *ui;
    QGridLayout *grid;
    BoardLinkedList m_boardLinkedList;

    void createCellLabel(Cell* cell, int row, int col);

public:
    explicit BoardWindow(QWidget *parent = nullptr);
    ~BoardWindow();

    void loadMap(const QString &mapName);
    void updateVisuals();
    BoardLinkedList& getLinkedList();
};

#endif // BOARDWINDOW_H
