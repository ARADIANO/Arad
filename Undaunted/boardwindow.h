#ifndef BOARDWINDOW_H
#define BOARDWINDOW_H

#include <QWidget>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QButtonGroup>
#include "boardlinkedlist.h"
#include "gamecontrol.h"
#include "agent.h"
#include "cell.h"

namespace Ui {
class BoardWindow;
}

class BoardWindow : public QWidget
{
    Q_OBJECT
    Ui::BoardWindow *ui;
    QGridLayout *grid;

    QTextEdit* leftInfoBox;
    QTextEdit* middleInfoBox;
    QTextEdit* rightInfoBox;

    QPushButton* endTurnBtn;

    QPushButton* moveBtn;
    QPushButton* attackBtn;
    QPushButton* scoutBtn;
    QPushButton* controlBtn;
    QPushButton* releaseBtn;

    QButtonGroup* actionButtonGroup;

    QString m_currentAction;

    QLabel* messageLabel;

    QMap<QString, QLabel*> m_cellLabels;
    QMap<QString, Cell*> m_cells;

    BoardLinkedList m_boardLinkedList;
    GameControl* m_gameControl;
    Agent* m_selectedAgent;
    Cell* m_selectedCell;


public:
    explicit BoardWindow(QWidget *parent = nullptr);
    ~BoardWindow();

    void loadMap(const QString &mapName);
    void loadScenario(const QString &scenarioName, Player* playerA, Player* playerB);
    void updateVisuals();
    BoardLinkedList& getLinkedList();
    Agent* findCurrentPlayerAgent() const;

    void setGameControl(GameControl* ctrl);

public slots:
    void onPlayerInfoUpdated(Players player, const QString& info);
    void onMiddleInfoUpdated(const QString& info);
    void onTurnChanged(Players player);
    void onBoardChanged();
    void onActionButtonsEnabled(bool enabled, Agents agentType);
    void onGameOver(Players winner);

private slots:
    void onEndTurnClicked();
    void onMoveClicked();
    void onAttackClicked();
    void onScoutClicked();
    void onControlClicked();
    void onReleaseClicked();
    void onCellClicked(const QString& cellId);

private:
    void setupUI();
    QLabel* createCellLabel(Cell* cell);
    void clearSelection();
    void updateActionButtons(Agents agentType);
    void highlightReachableCells(Agent* agent);
    void highlightAttackableTargets(Agent* agent);
    void highlightScoutableCells(Agent* agent);
    void highlightControllableCells(Agent* agent);
    void highlightReleasableCells(Agent* agent);
    void clearHighlights();
    void setMessage(const QString& msg);
protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
};

#endif
