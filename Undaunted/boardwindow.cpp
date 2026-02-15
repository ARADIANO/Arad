#include "boardwindow.h"
#include "ui_boardwindow.h"
#include <QDebug>
#include <QLabel>

BoardWindow::BoardWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::BoardWindow)
{
    ui->setupUi(this);

    QHBoxLayout* hLayout = new QHBoxLayout(ui->gridContainer_);
    hLayout->setAlignment(Qt::AlignHCenter | Qt::AlignCenter);

    grid = new QGridLayout();
    grid->setSpacing(2);
    grid->setContentsMargins(0, 0, 0, 0);

    hLayout->addLayout(grid);
}


BoardWindow::~BoardWindow()
{
    delete ui;
}


void BoardWindow::loadMap(const QString &mapName)
{
    if (!m_boardLinkedList.loadMap(mapName)) {
        qDebug() << "Failed to load map:" << mapName;
        return;
    }

    while (QLayoutItem *item = grid->takeAt(0)) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }

    CellNode* node = m_boardLinkedList.getHead();
    int row = 0;
    int col = 0;
    QString currentLetter;

    while (node) {
        QString letter = node->data.id().left(1);
        if (currentLetter.isEmpty()) currentLetter = letter;

        if (letter != currentLetter) {
            row++;
            col = 0;
            currentLetter = letter;
        }

        int visualCol = col * 2;
        if (letter == "B") visualCol += 1;

        QString text = QString("%1\n%2").arg(node->data.id()).arg(node->data.type());
        QLabel* lbl = new QLabel(text, this);
        lbl->setAlignment(Qt::AlignCenter);

        int circleSize = 80;
        lbl->setFixedSize(circleSize, circleSize);

        QString bgColor = (node->data.type() == 0) ? "#3498db" :
                              (node->data.type() == 1) ? "#2ecc71" :
                              "#e74c3c";

        lbl->setStyleSheet(QString(
                               "QLabel {"
                               "  background-color: %1;"
                               "  color: white;"
                               "  border-radius: %2px;"
                               "  border: 2px solid rgba(255, 255, 255, 0.3);"
                               "  font-weight: bold;"
                               "  font-family: 'Segoe UI', Arial;"
                               "}"
                               ).arg(bgColor).arg(circleSize / 2));

        grid->addWidget(lbl, row, visualCol, 1, 2);

        col++;
        node = node->next;
    }
}


