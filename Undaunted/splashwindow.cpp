#include "splashwindow.h"
#include "ui_splashwindow.h"

SplashWindow::SplashWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SplashWindow)
{
    ui->setupUi(this);

    ui->logoLabel->setPixmap(QPixmap(":/images/logo.jpg"));

    connect(ui->enterGameBtn, &QPushButton::clicked, this, &SplashWindow::goToLogin);

}

SplashWindow::~SplashWindow()
{
    delete ui;
}
