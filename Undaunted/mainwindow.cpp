#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Undaunted: North Africa - Phase 2");

    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    splashPage = new SplashWindow(this);
    loginPage = new LoginWindow(this);
    boardPage = new BoardWindow(this);

    stackedWidget->addWidget(splashPage);
    stackedWidget->addWidget(loginPage);
    stackedWidget->addWidget(boardPage);

    connect(splashPage, &SplashWindow::goToLogin, this, [this]() {
        stackedWidget->setCurrentIndex(1);
    });

    connect(loginPage, &LoginWindow::continueClicked, this, &MainWindow::handleLoginSuccess);
}

void MainWindow::handleLoginSuccess(const QString &p1Name, const QString &p2Name, const QString &mapName)
{
    qDebug() << "Initializing Game Session...";
    qDebug() << "Player A:" << p1Name << "| Player B:" << p2Name << "| Map:" << mapName;

    playerA = std::make_unique<Player>(p1Name);
    playerB = std::make_unique<Player>(p2Name);

    boardPage->loadMap(mapName);

    QString scenarioFile = "map_agent" + mapName.right(1);

    bool scenarioLoaded = boardPage->getLinkedList().loadScenario(
        scenarioFile,
        playerA.get(),
        playerB.get()
        );

    if (scenarioLoaded) {
        boardPage->updateVisuals();

        stackedWidget->setCurrentIndex(2);
        qDebug() << "Game Started Successfully.";
    } else {
        qDebug() << "Error: Could not load scenario file:" << scenarioFile;
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}
