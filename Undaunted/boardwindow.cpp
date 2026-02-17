#include "boardwindow.h"
#include "ui_boardwindow.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QTextEdit>
#include <QPushButton>
#include <QButtonGroup>
#include <QMessageBox>
#include <QScrollArea>
#include <QMouseEvent>
#include <QDebug>
#include <QMap>
#include <set>
#include <QTimer>

BoardWindow::BoardWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::BoardWindow)
    , m_gameControl(nullptr)
    , m_selectedAgent(nullptr)
    , m_selectedCell(nullptr)
{
    ui->setupUi(this);
    setupUI();
}

BoardWindow::~BoardWindow()
{
    delete ui;
}

void BoardWindow::setupUI()
{
    setFixedSize(1280, 720);
    setWindowTitle("Undaunted: Normandy");

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(10);

    QHBoxLayout* topLayout = new QHBoxLayout();
    topLayout->setSpacing(10);

    leftInfoBox = new QTextEdit(this);
    leftInfoBox->setReadOnly(true);
    leftInfoBox->setFixedHeight(120);
    leftInfoBox->setStyleSheet(
        "QTextEdit {"
        "  background-color: #1e2b3a;"
        "  color: #ecf0f1;"
        "  font-size: 11px;"
        "  font-family: 'Segoe UI', sans-serif;"
        "  border: 2px solid #3498db;"
        "  border-radius: 6px;"
        "  padding: 5px;"
        "}"
        );

    middleInfoBox = new QTextEdit(this);
    middleInfoBox->setReadOnly(true);
    middleInfoBox->setFixedHeight(120);
    middleInfoBox->setStyleSheet(
        "QTextEdit {"
        "  background-color: #2c3e50;"
        "  color: #ecf0f1;"
        "  font-size: 12px;"
        "  font-family: 'Segoe UI', sans-serif;"
        "  border: 2px solid #f1c40f;"
        "  border-radius: 6px;"
        "  padding: 5px;"
        "}"
        );

    rightInfoBox = new QTextEdit(this);
    rightInfoBox->setReadOnly(true);
    rightInfoBox->setFixedHeight(120);
    rightInfoBox->setStyleSheet(
        "QTextEdit {"
        "  background-color: #1e2b3a;"
        "  color: #ecf0f1;"
        "  font-size: 11px;"
        "  font-family: 'Segoe UI', sans-serif;"
        "  border: 2px solid #e74c3c;"
        "  border-radius: 6px;"
        "  padding: 5px;"
        "}"
        );

    topLayout->addWidget(leftInfoBox);
    topLayout->addWidget(middleInfoBox);
    topLayout->addWidget(rightInfoBox);
    mainLayout->addLayout(topLayout);

    QScrollArea* scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setStyleSheet("QScrollArea { border: none; background-color: #34495e; }");

    QWidget* boardContainer = new QWidget();
    boardContainer->setStyleSheet("background-color: #2c3e50;");

    QVBoxLayout* boardLayout = new QVBoxLayout(boardContainer);
    grid = new QGridLayout();
    grid->setSpacing(10);
    grid->setAlignment(Qt::AlignCenter);
    grid->setContentsMargins(0, 0, 0, 0);
    boardLayout->addLayout(grid);
    boardLayout->setContentsMargins(5, 20, 5, 20);

    scrollArea->setWidget(boardContainer);
    mainLayout->addWidget(scrollArea, 1);



    QHBoxLayout* bottomLayout = new QHBoxLayout();
    bottomLayout->setSpacing(10);

    endTurnBtn = new QPushButton("End Turn", this);
    endTurnBtn->setFixedSize(100, 40);
    endTurnBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #95a5a6;"
        "  color: white;"
        "  font-size: 12px;"
        "  font-weight: bold;"
        "  border: none;"
        "  border-radius: 20px;"
        "}"
        "QPushButton:hover { background-color: #7f8c8d; }"
        "QPushButton:disabled { background-color: #7f8c8d; opacity: 0.5; }"
        );

    moveBtn = new QPushButton("Move", this);
    attackBtn = new QPushButton("Attack", this);
    scoutBtn = new QPushButton("Scout", this);
    controlBtn = new QPushButton("Control", this);
    releaseBtn = new QPushButton("Release", this);

    QString actionButtonStyle =
        "QPushButton {"
        "  background-color: #3498db;"
        "  color: white;"
        "  font-size: 12px;"
        "  font-weight: bold;"
        "  border: none;"
        "  border-radius: 20px;"
        "  min-width: 80px;"
        "  min-height: 40px;"
        "}"
        "QPushButton:hover { background-color: #2980b9; }"
        "QPushButton:disabled { background-color: #7f8c8d; opacity: 0.5; }";

    moveBtn->setStyleSheet(actionButtonStyle);
    attackBtn->setStyleSheet(actionButtonStyle);
    scoutBtn->setStyleSheet(actionButtonStyle.replace("#3498db", "#2ecc71"));
    controlBtn->setStyleSheet(actionButtonStyle.replace("#3498db", "#f39c12"));
    releaseBtn->setStyleSheet(actionButtonStyle.replace("#3498db", "#e74c3c"));

    moveBtn->setFixedSize(90, 40);
    attackBtn->setFixedSize(90, 40);
    scoutBtn->setFixedSize(90, 40);
    controlBtn->setFixedSize(90, 40);
    releaseBtn->setFixedSize(90, 40);

    bottomLayout->addWidget(endTurnBtn);
    bottomLayout->addWidget(moveBtn);
    bottomLayout->addWidget(attackBtn);
    bottomLayout->addWidget(scoutBtn);
    bottomLayout->addWidget(controlBtn);
    bottomLayout->addWidget(releaseBtn);
    bottomLayout->addStretch();

    mainLayout->addLayout(bottomLayout);

    messageLabel = new QLabel(this);
    messageLabel->setStyleSheet(
        "QLabel {"
        "  background-color: #34495e;"
        "  color: #ecf0f1;"
        "  font-size: 12px;"
        "  font-weight: bold;"
        "  padding: 5px 10px;"
        "  border-radius: 4px;"
        "}"
        );
    messageLabel->setText("Ready");
    bottomLayout->addWidget(messageLabel);
    bottomLayout->addStretch();

    actionButtonGroup = new QButtonGroup(this);
    actionButtonGroup->addButton(moveBtn);
    actionButtonGroup->addButton(attackBtn);
    actionButtonGroup->addButton(scoutBtn);
    actionButtonGroup->addButton(controlBtn);
    actionButtonGroup->addButton(releaseBtn);

    connect(endTurnBtn, &QPushButton::clicked, this, &BoardWindow::onEndTurnClicked);
    connect(moveBtn, &QPushButton::clicked, this, &BoardWindow::onMoveClicked);
    connect(attackBtn, &QPushButton::clicked, this, &BoardWindow::onAttackClicked);
    connect(scoutBtn, &QPushButton::clicked, this, &BoardWindow::onScoutClicked);
    connect(controlBtn, &QPushButton::clicked, this, &BoardWindow::onControlClicked);
    connect(releaseBtn, &QPushButton::clicked, this, &BoardWindow::onReleaseClicked);

    moveBtn->setEnabled(false);
    attackBtn->setEnabled(false);
    scoutBtn->setEnabled(false);
    controlBtn->setEnabled(false);
    releaseBtn->setEnabled(false);
    endTurnBtn->setEnabled(true);
}

void BoardWindow::setGameControl(GameControl* ctrl)
{
    m_gameControl = ctrl;
    if (m_gameControl) {
        connect(m_gameControl, &GameControl::playerInfoUpdated,
                this, &BoardWindow::onPlayerInfoUpdated);
        connect(m_gameControl, &GameControl::middleInfoUpdated,
                this, &BoardWindow::onMiddleInfoUpdated);
        connect(m_gameControl, &GameControl::turnChanged,
                this, &BoardWindow::onTurnChanged);
        connect(m_gameControl, &GameControl::boardChanged,
                this, &BoardWindow::onBoardChanged);
        connect(m_gameControl, &GameControl::actionButtonsEnabled,
                this, &BoardWindow::onActionButtonsEnabled);
        connect(m_gameControl, &GameControl::gameOver,
                this, &BoardWindow::onGameOver);
    }
}

void BoardWindow::onPlayerInfoUpdated(Players player, const QString& info)
{
    if (player == A) {
        leftInfoBox->setText(info);
        leftInfoBox->setStyleSheet(leftInfoBox->styleSheet().replace(
            "border: 2px solid #3498db;", "border: 2px solid #00d2ff;"));
    } else {
        rightInfoBox->setText(info);
        rightInfoBox->setStyleSheet(rightInfoBox->styleSheet().replace(
            "border: 2px solid #e74c3c;", "border: 2px solid #ff4b2b;"));
    }
}

void BoardWindow::onMiddleInfoUpdated(const QString& info)
{
    middleInfoBox->setText(info);
}

void BoardWindow::onTurnChanged(Players player)
{
    QString playerName = (player == A) ? "BLUE" : "RED";
    QString color = (player == A) ? "#00d2ff" : "#ff4b2b";

    setWindowTitle("Undaunted: Normandy - " + playerName + "'s Turn");

    if (player == A) {
        leftInfoBox->setStyleSheet(leftInfoBox->styleSheet().replace(
            "border: 2px solid #3498db;", "border: 3px solid #00d2ff;"));
        rightInfoBox->setStyleSheet(rightInfoBox->styleSheet().replace(
            "border: 3px solid #ff4b2b;", "border: 2px solid #e74c3c;"));
    } else {
        rightInfoBox->setStyleSheet(rightInfoBox->styleSheet().replace(
            "border: 2px solid #e74c3c;", "border: 3px solid #ff4b2b;"));
        leftInfoBox->setStyleSheet(leftInfoBox->styleSheet().replace(
            "border: 3px solid #00d2ff;", "border: 2px solid #3498db;"));
    }

    QString cardName;
    switch (m_gameControl->currentCard()) {
    case SCOUT: cardName = "Scout"; break;
    case SNIPER: cardName = "Sniper"; break;
    case SERGEANT: cardName = "Sergeant"; break;
    }
    setMessage(QString("%1's turn - Active card: %2. Choose an action.")
                   .arg(player == A ? "BLUE" : "RED")
                   .arg(cardName));

    clearSelection();
}

void BoardWindow::onBoardChanged()
{
    updateVisuals();
}

void BoardWindow::onActionButtonsEnabled(bool enabled, Agents agentType)
{
    updateActionButtons(agentType);

    if (!enabled) {
        moveBtn->setEnabled(false);
        attackBtn->setEnabled(false);
        scoutBtn->setEnabled(false);
        controlBtn->setEnabled(false);
        releaseBtn->setEnabled(false);
        clearSelection();
    }
}

void BoardWindow::onGameOver(Players winner)
{
    QString winnerName = (winner == A) ? "BLUE" : "RED";
    QString message = QString("Game Over!\n%1 wins!").arg(winnerName);

    QMessageBox::information(this, "Game Over", message);

    moveBtn->setEnabled(false);
    attackBtn->setEnabled(false);
    scoutBtn->setEnabled(false);
    controlBtn->setEnabled(false);
    releaseBtn->setEnabled(false);
    endTurnBtn->setEnabled(false);
}

void BoardWindow::updateActionButtons(Agents agentType)
{
    moveBtn->setEnabled(true);

    switch(agentType) {
    case SCOUT:
        attackBtn->setEnabled(true);
        scoutBtn->setEnabled(true);
        controlBtn->setEnabled(false);
        releaseBtn->setEnabled(false);
        break;
    case SNIPER:
        attackBtn->setEnabled(true);
        scoutBtn->setEnabled(false);
        controlBtn->setEnabled(false);
        releaseBtn->setEnabled(false);
        break;
    case SERGEANT:
        attackBtn->setEnabled(true);
        scoutBtn->setEnabled(false);
        controlBtn->setEnabled(true);
        releaseBtn->setEnabled(true);
        break;
    }
}

void BoardWindow::loadMap(const QString &mapName)
{
    m_boardLinkedList.loadMap(mapName);
    m_cells.clear();

    for (Cell* cell : m_boardLinkedList.getAllCells()) {
        m_cells[cell->getId()] = cell;
    }

    updateVisuals();
}

void BoardWindow::loadScenario(const QString &scenarioName, Player* playerA, Player* playerB)
{
    m_boardLinkedList.loadScenario(scenarioName, playerA, playerB);
    updateVisuals();
}

void BoardWindow::updateVisuals()
{
    QLayoutItem *item;
    while ((item = grid->takeAt(0)) != nullptr) {
        if (item->widget()) {
            item->widget()->removeEventFilter(this);
            delete item->widget();
        }
        delete item;
    }
    m_cellLabels.clear();
    m_cells.clear();

    const std::vector<Cell*>& cells = m_boardLinkedList.getCellsInOrder();

    int row = 0;
    int col = 0;
    QString currentRowLetter;

    for (Cell* cell : cells) {
        QString cellId = cell->getId();
        QString rowLetter = cellId.left(1);

        if (currentRowLetter.isEmpty()) {
            currentRowLetter = rowLetter;
        }

        if (rowLetter != currentRowLetter) {
            row++;
            currentRowLetter = rowLetter;
            col = 0;
        }

        int visualCol = (rowLetter == "B") ? (col * 2 + 1) : (col * 2);

        QLabel* lbl = createCellLabel(cell);
        grid->addWidget(lbl, row, visualCol, 1, 2);

        grid->addWidget(lbl, row, visualCol, 1, 2);

        col++;
    }

    for (int i = 0; i < grid->columnCount(); ++i) {
        grid->setColumnStretch(i, 0);
        grid->setColumnMinimumWidth(i, 0);
    }
}

bool BoardWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        QLabel* label = qobject_cast<QLabel*>(obj);
        if (label) {
            QString cellId = label->property("cellId").toString();
            if (!cellId.isEmpty()) {
                onCellClicked(cellId);
                return true;
            }
        }
    }
    return QWidget::eventFilter(obj, event);
}

QLabel* BoardWindow::createCellLabel(Cell* cell)
{
    QString cellId = cell->getId();
    QString displayText;

    if (cell->agent()) {
        Agent* agent = cell->agent().get();
        QString agentSymbol;
        switch(agent->getType()) {
        case SCOUT: agentSymbol = "SCOUT🔭"; break;
        case SNIPER: agentSymbol = "SNIPER🎯"; break;
        case SERGEANT: agentSymbol = "SERGEANT⚔️"; break;
        }
        displayText = agentSymbol + "\nHP:" + QString::number(agent->getHP());
    }else{
        displayText += "🛡️" + QString::number(cell->landShield());
    }
    QLabel* lbl = new QLabel(displayText, this);
    lbl->setAlignment(Qt::AlignCenter);
    lbl->setFixedSize(70, 70);

    QString bgColor = "#34495e";
    QString borderColor = "#7f8c8d";
    int borderWidth = 2;

    if (cell->isMarkedA() && cell->isMarkedB()) {
        bgColor = "#8e44ad";
    } else if (cell->isMarkedA()) {
        bgColor = "#2980b9";
    } else if (cell->isMarkedB()) {
        bgColor = "#c0392b";
    }

    if (cell->controlledBy()) {
        if (cell->controlledBy()->getTypeId() == A) {
            borderColor = "#00d2ff";
            borderWidth = 4;
        } else {
            borderColor = "#ff4b2b";
            borderWidth = 4;
        }
    }

    QString textColor = "white";
    if (cell->agent()) {
        textColor = (cell->agent()->getOwner() == A) ? "#00d2ff" : "#ff4b2b";
    }

    lbl->setStyleSheet(QString(
                           "QLabel {"
                           "  background-color: %1;"
                           "  color: %2;"
                           "  border: %3px solid %4;"
                           "  border-radius: 4px;"
                           "  font-size: 10px;"
                           "  font-weight: bold;"
                           "  padding: 0px;"
                           "  margin: 0px;"
                           "}"
                           ).arg(bgColor).arg(textColor).arg(borderWidth).arg(borderColor));

    QString tooltip = QString("Cell: %1\nShield: %2\nMarked by: %3\nControlled by: %4")
                          .arg(cell->getId())
                          .arg(cell->landShield())
                          .arg(cell->isMarkedA() ? "A" : (cell->isMarkedB() ? "B" : "None"))
                          .arg(cell->controlledBy() ? (cell->controlledBy()->getTypeId() == A ? "A" : "B") : "None");

    if (cell->agent()) {
        tooltip += QString("\nAgent: %1 (HP:%2)")
        .arg(cell->agent()->getType() == SCOUT ? "Scout" :
                 cell->agent()->getType() == SNIPER ? "Sniper" : "Sergeant")
            .arg(cell->agent()->getHP());
    }

    lbl->setToolTip(tooltip);

    m_cellLabels[cell->getId()] = lbl;
    m_cells[cell->getId()] = cell;

    lbl->setProperty("cellId", cell->getId());
    lbl->setCursor(Qt::PointingHandCursor);
    lbl->installEventFilter(this);

    return lbl;
}

void BoardWindow::clearSelection()
{
    m_selectedAgent = nullptr;
    m_selectedCell = nullptr;
    m_currentAction.clear();
    clearHighlights();
}

void BoardWindow::clearHighlights()
{
    updateVisuals();
}

void BoardWindow::highlightReachableCells(Agent* agent)
{
    if (!agent || !agent->currentCell()) return;

    Cell* currentCell = agent->currentCell();
    std::set<Cell*> neighbors = m_boardLinkedList.getNeighbors(currentCell);

    for (Cell* neighbor : neighbors) {
        if (agent->canMoveTo(neighbor)) {
            QLabel* label = m_cellLabels[neighbor->getId()];
            if (label) {
                label->setStyleSheet(label->styleSheet() +
                                     "border: 4px solid #2ecc71;");
            }
        }
    }
}

void BoardWindow::highlightAttackableTargets(Agent* agent)
{
    if (!agent) return;

    Players myOwner = agent->getOwner();
    Players enemyOwner = (myOwner == A) ? B : A;

    for (Cell* cell : m_boardLinkedList.getAllCells()) {
        if (cell->agent() && cell->agent()->getOwner() == enemyOwner) {
            QLabel* label = m_cellLabels[cell->getId()];
            if (label) {
                label->setStyleSheet(label->styleSheet() +
                                     "border: 4px solid #e74c3c;");
            }
        }
    }
}

void BoardWindow::highlightScoutableCells(Agent* agent)
{
    if (!agent || !agent->currentCell()) return;

    Cell* currentCell = agent->currentCell();
    enum Players owner = agent->getOwner();

    if ((owner == A && !currentCell->isMarkedA()) ||
        (owner == B && !currentCell->isMarkedB())) {
        QLabel* label = m_cellLabels[currentCell->getId()];
        if (label) {
            label->setStyleSheet(label->styleSheet() +
                                 "border: 4px solid #2ecc71;");
        }
    }
}

void BoardWindow::highlightControllableCells(Agent* agent)
{
    if (!agent || !agent->currentCell()) return;

    Cell* currentCell = agent->currentCell();

    if (!currentCell->agent() && !currentCell->controlledBy()) {
        QLabel* label = m_cellLabels[currentCell->getId()];
        if (label) {
            label->setStyleSheet(label->styleSheet() +
                                 "border: 4px solid #f39c12;");
        }
    }
}

void BoardWindow::highlightReleasableCells(Agent* agent) {
    if (!agent || !agent->currentCell()) return;

    Cell* currentCell = agent->currentCell();
    Players myOwner = agent->getOwner();

    if (currentCell->controlledBy() &&
        currentCell->controlledBy()->getTypeId() != myOwner &&
        !currentCell->agent()) {
        QLabel* label = m_cellLabels[currentCell->getId()];
        if (label) {
            label->setStyleSheet(label->styleSheet() +
                                 "border: 4px solid #e74c3c;");
        }
    }
}

void BoardWindow::setMessage(const QString& msg) {
    messageLabel->setText(msg);
}

void BoardWindow::onEndTurnClicked()
{
    if (m_gameControl) {
        m_gameControl->endTurn();
        clearSelection();
    }
}

void BoardWindow::onMoveClicked() {
    clearSelection();
    m_currentAction = "move";

    Agent* agent = findCurrentPlayerAgent();
    if (!agent) {
        setMessage("No agent of this type available");
        return;
    }

    m_selectedAgent = agent;
    clearHighlights();
    highlightReachableCells(m_selectedAgent);
    setMessage("Select destination cell");
}

void BoardWindow::onAttackClicked() {
    clearSelection();
    m_currentAction = "attack";

    Agent* agent = findCurrentPlayerAgent();
    if (!agent) {
        setMessage("No agent of this type available");
        return;
    }

    m_selectedAgent = agent;
    clearHighlights();
    highlightAttackableTargets(m_selectedAgent);
    setMessage("Select target to attack");
}

void BoardWindow::onScoutClicked() {
    clearSelection();
    m_currentAction = "scout";

    // بررسی اینکه کارت فعلی SCOUT است
    if (m_gameControl->currentCard() != SCOUT) {
        setMessage("Current card is not Scout");
        return;
    }

    Agent* agent = findCurrentPlayerAgent();
    if (!agent) {
        setMessage("No Scout available");
        return;
    }

    m_selectedAgent = agent;
    clearHighlights();
    highlightScoutableCells(m_selectedAgent);
    setMessage("Click on the same cell to scout");
}

void BoardWindow::onControlClicked() {
    clearSelection();
    m_currentAction = "control";

    // بررسی اینکه کارت فعلی SERGEANT است
    if (m_gameControl->currentCard() != SERGEANT) {
        setMessage("Current card is not Sergeant");
        return;
    }

    Agent* agent = findCurrentPlayerAgent();
    if (!agent) {
        setMessage("No Sergeant available");
        return;
    }

    m_selectedAgent = agent;
    clearHighlights();
    highlightControllableCells(m_selectedAgent);
    setMessage("Click on the cell to control");
}

void BoardWindow::onReleaseClicked() {
    clearSelection();
    m_currentAction = "release";

    // بررسی اینکه کارت فعلی SERGEANT است
    if (m_gameControl->currentCard() != SERGEANT) {
        setMessage("Current card is not Sergeant");
        return;
    }

    Agent* agent = findCurrentPlayerAgent();
    if (!agent) {
        setMessage("No Sergeant available");
        return;
    }

    m_selectedAgent = agent;
    clearHighlights();
    highlightReleasableCells(m_selectedAgent);
    setMessage("Click on the enemy-controlled cell to release");
}

void BoardWindow::onCellClicked(const QString& cellId) {
    Cell* cell = m_cells[cellId];
    if (!cell) return;

    if (m_currentAction.isEmpty()) {
        setMessage("Select an action first");
        return;
    }

    if (!m_selectedAgent) {
        setMessage("No agent selected. Please choose an action again.");
        return;
    }

    if (m_currentAction == "move") {
        if (!m_selectedAgent->canMoveTo(cell)) {
            setMessage("Cannot move to this cell");
            return;
        }
        m_gameControl->moveAgent(m_selectedAgent, cell);
        clearSelection();
    }
    else if (m_currentAction == "attack") {
        if (!cell->agent()) {
            setMessage("No agent to attack");
            return;
        }
        Agent* defender = cell->agent().get();
        if (defender->getOwner() == m_selectedAgent->getOwner()) {
            setMessage("Cannot attack your own piece");
            return;
        }
        m_gameControl->attack(m_selectedAgent, defender);
        clearSelection();
    }
    else if (m_currentAction == "scout") {
        if (m_selectedAgent->currentCell() != cell) {
            setMessage("Scout can only scout the cell it currently stands on");
            return;
        }

        // ===== اضافه کردن بررسی مارک شدن قبلی برای نمایش پیغام =====
        Players currentPlayer = m_gameControl->currentPlayerId();
        if ((currentPlayer == A && cell->isMarkedA()) ||
            (currentPlayer == B && cell->isMarkedB())) {
            setMessage("This cell is already marked!");
            return;
        }
        // ==========================================================

        m_gameControl->scoutAction(m_selectedAgent, cell);
        clearSelection();
    }
    else if (m_currentAction == "control") {
        if (m_selectedAgent->currentCell() != cell) {
            setMessage("Sergeant must be on the target cell");
            return;
        }
        if (cell->agent() && cell->agent()->getOwner() != m_selectedAgent->getOwner()) {
            setMessage("Cannot control cell with enemy piece");
            return;
        }
        m_gameControl->controlAction(m_selectedAgent, cell);
        clearSelection();
    }
    else if (m_currentAction == "release") {
        if (m_selectedAgent->currentCell() != cell) {
            setMessage("Sergeant must be on the target cell");
            return;
        }
        if (!cell->controlledBy() || cell->controlledBy()->getTypeId() == m_selectedAgent->getOwner()) {
            setMessage("Cell is not controlled by enemy");
            return;
        }
        if (cell->agent() && cell->agent()->getOwner() != m_selectedAgent->getOwner()) {
            setMessage("Cannot release cell with enemy piece");
            return;
        }
        m_gameControl->releaseAction(m_selectedAgent, cell);
        clearSelection();
    }
}

BoardLinkedList& BoardWindow::getLinkedList()
{
    return m_boardLinkedList;
}

Agent* BoardWindow::findCurrentPlayerAgent() const {
    Players currentPlayer = m_gameControl->currentPlayerId();
    Agents currentCard = m_gameControl->currentCard();
    for (Cell* cell : m_boardLinkedList.getAllCells()) {
        if (cell->agent() &&
            cell->agent()->getOwner() == currentPlayer &&
            cell->agent()->getType() == currentCard) {
            return cell->agent().get();
        }
    }
    return nullptr;
}
