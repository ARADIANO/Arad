#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QWidget>

namespace Ui {
class LoginWindow;
}


class LoginWindow : public QWidget
{
    Q_OBJECT

    Ui::LoginWindow *ui;

    bool isValidName(const QString &name) const;
    void updateContinueBtnState();
    QString getValidationError(const QString &name) const;

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

signals:
    void continueClicked(const QString &, const QString & , const QString &);

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void onTextChange(const QString &text);
    void onContinueClicked();

};
#endif // LOGINWINDOW_H
