#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    splash = new SplashWindow(this);
    setCentralWidget(splash);

}

MainWindow::~MainWindow()
{
    delete ui;
}
