#ifndef SPLASHWINDOW_H
#define SPLASHWINDOW_H

#include <QWidget>

namespace Ui {
class SplashWindow;
}

class SplashWindow : public QWidget
{
    Q_OBJECT

    Ui::SplashWindow *ui;

public:
    explicit SplashWindow(QWidget *parent = nullptr);
    ~SplashWindow();

signals:
    void goToLogin();
};

#endif // SPLASHWINDOW_H
