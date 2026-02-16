#include "boardwindow.h"
#include "ui_boardwindow.h"
#include <QLabel>
#include <QVBoxLayout>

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

    CellNode* node = m_boardLinkedList.getHead();
    int row = 0, col = 0;
    QString currentLetter;

    while (node) {
        Cell& cellData = node->data;
        QString letter = cellData.id().left(1);

        if (currentLetter.isEmpty()) currentLetter = letter;
        if (letter != currentLetter) {
            row++;
            col = 0;
            currentLetter = letter;
        }

        int visualCol = (letter == "B") ? (col * 2 + 1) : (col * 2);

        QString info = "";
        if (cellData.agent()) {
            info = "<b style='font-size: 12px;'>" + cellData.agent()->getType() + "</b>";
            info += "<br><small>HP: " + QString::number(cellData.agent()->getHP()) + "</small>";
        } else {
            info = "🛡️ " + QString::number(cellData.landShield());
        }

        QLabel* lbl = new QLabel(info, this);
        lbl->setAlignment(Qt::AlignCenter);
        lbl->setFixedSize(85, 85);

        QString bgColor = "#34495e";
        QString textColor = "white";
        QString borderStyle = "2px solid rgba(255,255,255,0.1)";

        if (cellData.isMarked('A')) bgColor = "#2980b9";
        if (cellData.isMarked('B')) bgColor = "#c0392b";
        if (cellData.isMarked('A') && cellData.isMarked('B')) bgColor = "#8e44ad";

        if (cellData.controlledBy() == 'A') {
            borderStyle = "5px solid #00d2ff";
        } else if (cellData.controlledBy() == 'B') {
            borderStyle = "5px solid #ff4b2b";
        }

        if (cellData.agent()) {
            if (cellData.agent()->getOwner() == 'A') textColor = "#00d2ff";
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

        lbl->setToolTip("Cell: " + cellData.id());

        grid->addWidget(lbl, row, visualCol, 1, 2);

        col++;
        node = node->next;
    }
}
