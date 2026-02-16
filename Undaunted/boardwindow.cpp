#include "boardwindow.h"
#include "ui_boardwindow.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QDebug>

BoardWindow::BoardWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::BoardWindow)
{
    ui->setupUi(this);

    if (ui->gridContainer_) {
        QVBoxLayout* layout = new QVBoxLayout(ui->gridContainer_);
        grid = new QGridLayout();
        grid->setSpacing(8);
        layout->addLayout(grid);
        layout->setAlignment(Qt::AlignCenter);
    }
}

BoardWindow::~BoardWindow() {
    delete ui;
}

void BoardWindow::loadMap(const QString &mapName) {
    m_boardLinkedList.loadMap(mapName);
}

void BoardWindow::updateVisuals() {
    QLayoutItem *item;
    while ((item = grid->takeAt(0)) != nullptr) {
        if (item->widget()) delete item->widget();
        delete item;
    }

    const std::vector<Cell*>& cells = m_boardLinkedList.getCellsInOrder();

    int row = 0, col = 0;
    QString currentLetter;

    for (Cell* cell : cells) {
        QString letter = cell->getId().left(1);

        if (currentLetter.isEmpty()) {
            currentLetter = letter;
        } else if (letter != currentLetter) {
            row++;
            col = 0;
            currentLetter = letter;
        }

        int visualCol = (letter == "B") ? (col * 2 + 1) : (col * 2);

        QString info = "";
        if (cell->agent()) {
            info = "<b style='font-size: 12px;'>";
            switch(cell->agent()->getType()) {
            case SCOUT: info += "Scout"; break;
            case SNIPER: info += "Sniper"; break;
            case SERGEANT: info += "Sergeant"; break;
            }
            info += "</b>";
            info += "<br><small>HP: " + QString::number(cell->agent()->getHP()) + "</small>";
        } else {
            info = "🛡️ " + QString::number(cell->landShield());
        }

        QLabel* lbl = new QLabel(info, this);
        lbl->setAlignment(Qt::AlignCenter);
        lbl->setFixedSize(85, 85);

        QString bgColor = "#34495e";
        QString textColor = "white";
        QString borderStyle = "2px solid rgba(255,255,255,0.1)";

        if (cell->isMarkedA()) bgColor = "#2980b9";
        if (cell->isMarkedB()) bgColor = "#c0392b";
        if (cell->isMarkedA() && cell->isMarkedB()) bgColor = "#8e44ad";

        if (cell->controlledBy()) {
            if (cell->controlledBy()->getTypeId() == A) {
                borderStyle = "5px solid #00d2ff";
            } else if (cell->controlledBy()->getTypeId() == B) {
                borderStyle = "5px solid #ff4b2b";
            }
        }

        if (cell->agent()) {
            if (cell->agent()->getOwner() == 'A') textColor = "#00d2ff";
            else textColor = "#ff4b2b";
        }

        lbl->setStyleSheet(QString(
                               "QLabel {"
                               "  background-color: %1;"
                               "  color: %2;"
                               "  border-radius: 42px;"
                               "  border: %3;"
                               "  font-family: 'Segoe UI', sans-serif;"
                               "}"
                               ).arg(bgColor).arg(textColor).arg(borderStyle));

        lbl->setToolTip("Cell: " + cell->getId());

        grid->addWidget(lbl, row, visualCol, 1, 2);

        col++;
    }
}

BoardLinkedList& BoardWindow::getLinkedList() {
    return m_boardLinkedList;
}
