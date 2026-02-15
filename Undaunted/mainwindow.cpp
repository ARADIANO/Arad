#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    splash = new SplashWindow(this);
    login = new LoginWindow();
    boardw = new BoardWindow();
    setCentralWidget(splash);

    connect(splash, &SplashWindow::goToLogin, this, [this]()
    {
        setCentralWidget(login);
    });

    connect(login, &LoginWindow::continueClicked,
            this, [this](const QString &p1, const QString &p2, const QString &map)
    {
        qDebug() << "PlayerA:" << p1;
        qDebug() << "PlayerB:" << p2;
        qDebug() << "Selected Map:" << map;

        boardw->loadMap(map);
        setCentralWidget(boardw);
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}
