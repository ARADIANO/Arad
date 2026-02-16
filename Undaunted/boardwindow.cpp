#include "boardwindow.h"
#include "ui_boardwindow.h"
#include <QLabel>
#include <QHBoxLayout>

BoardWindow::BoardWindow(QWidget *parent)
    : QWidget(parent), ui(new Ui::BoardWindow) {
    ui->setupUi(this);

    if (ui->gridContainer_) {
        QVBoxLayout* mainVLayout = new QVBoxLayout(ui->gridContainer_);
        grid = new QGridLayout();
        grid->setSpacing(5);
        mainVLayout->addLayout(grid);
        mainVLayout->setAlignment(Qt::AlignCenter);
    }
}

BoardWindow::~BoardWindow() { delete ui; }

void BoardWindow::loadMap(const QString &mapName) {
    if (!m_boardLinkedList.loadMap(mapName)) return;

    QLayoutItem *child;
    while ((child = grid->takeAt(0)) != nullptr) {
        if (child->widget()) delete child->widget();
        delete child;
    }

    CellNode* node = m_boardLinkedList.getHead();
    int row = 0, col = 0;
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

        QString text = QString("<b>%1</b><br>🛡️ %2").arg(node->data.id()).arg(node->data.landShield());
        QLabel* lbl = new QLabel(text, this);
        lbl->setAlignment(Qt::AlignCenter);

        int size = 75;
        lbl->setFixedSize(size, size);

        QString color;
        switch(node->data.landShield()) {
        case 0: color = "#34495e"; break;
        case 1: color = "#27ae60"; break;
        case 2: color = "#c0392b"; break;
        default: color = "#7f8c8d";
        }

        lbl->setStyleSheet(QString(
                               "QLabel {"
                               "  background-color: %1;"
                               "  color: white;"
                               "  border-radius: %2px;"
                               "  border: 3px solid rgba(255,255,255,0.2);"
                               "  font-size: 12px;"
                               "}"
                               "QLabel:hover { border: 3px solid #f1c40f; }"
                               ).arg(color).arg(size/2));

        grid->addWidget(lbl, row, visualCol, 1, 2);

        col++;
        node = node->next;
    }
}
