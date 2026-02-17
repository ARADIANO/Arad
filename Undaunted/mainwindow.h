#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <memory>
#include "splashwindow.h"
#include "loginwindow.h"
#include "boardwindow.h"
#include "player.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void handleLoginSuccess(const QString &p1Name, const QString &p2Name, const QString &mapName);

private:
    std::unique_ptr<GameControl> m_gameControl;
    Ui::MainWindow *ui;
    QStackedWidget *stackedWidget;

    SplashWindow *splashPage;
    LoginWindow *loginPage;
    BoardWindow *boardPage;

    std::unique_ptr<Player> playerA;
    std::unique_ptr<Player> playerB;
};

#endif // MAINWINDOW_H
