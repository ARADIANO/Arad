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

public:
    explicit BoardWindow(QWidget *parent = nullptr);
    ~BoardWindow();

    void loadMap(const QString &mapName);
    void updateVisuals();
    BoardLinkedList& getLinkedList() { return m_boardLinkedList; }


};

#endif // BOARDWINDOW_H
