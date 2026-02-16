#include "loginwindow.h"
#include "ui_loginwindow.h"
#include "mapselectiondialog.h"
#include <QRegularExpression>
#include <QShowEvent>

LoginWindow::LoginWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginWindow)
{
    ui->setupUi(this);

    ui->continueBtn->setEnabled(false);
    if(ui->errorLabel) ui->errorLabel->clear();

    connect(ui->lineEditP1, &QLineEdit::textChanged, this, &LoginWindow::onTextChange);
    connect(ui->lineEditP2, &QLineEdit::textChanged, this, &LoginWindow::onTextChange);

    connect(ui->lineEditP1, &QLineEdit::returnPressed, this, &LoginWindow::onContinueClicked);
    connect(ui->lineEditP2, &QLineEdit::returnPressed, this, &LoginWindow::onContinueClicked);

    connect(ui->continueBtn, &QPushButton::clicked, this, &LoginWindow::onContinueClicked);
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

QString LoginWindow::getValidationError(const QString &name) const
{
    if (name.isEmpty()) return QString();
    if (name.length() < 8)
        return "Must be at least 8 characters.";
    if (!name[0].isLetter())
        return "Must start with a letter.";
    if (!name.contains(QRegularExpression("[a-z]")))
        return "Needs one lowercase letter.";
    if (!name.contains(QRegularExpression("[A-Z]")))
        return "Needs one uppercase letter.";
    if (!name.contains(QRegularExpression("\\d")))
        return "Needs one number.";
    if (!name.contains(QRegularExpression("[@!#$]")))
        return "Needs one special character (@!#$).";
    return QString();
}

void LoginWindow::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    ui->lineEditP1->clear();
    ui->lineEditP2->clear();
    ui->lineEditP1->setFocus();
    updateContinueBtnState();
}

bool LoginWindow::isValidName(const QString &name) const
{
    static const QRegularExpression re("^(?=[A-Za-z])(?=.*[a-z])(?=.*[A-Z])(?=.*\\d)(?=.*[@!#$])[A-Za-z\\d@!#$]{8,}$");
    return re.match(name).hasMatch();
}

void LoginWindow::updateContinueBtnState()
{
    const QString p1 = ui->lineEditP1->text().trimmed();
    const QString p2 = ui->lineEditP2->text().trimmed();

    bool p1Valid = isValidName(p1);
    bool p2Valid = isValidName(p2);
    bool notEqual = (p1 != p2);

    ui->continueBtn->setEnabled(p1Valid && p2Valid && notEqual);

    if (ui->errorLabel) {
        if (p1.isEmpty() && p2.isEmpty()) {
            ui->errorLabel->clear();
        } else if (!p1.isEmpty() && !p1Valid) {
            ui->errorLabel->setText("P1: " + getValidationError(p1));
        } else if (!p2.isEmpty() && !p2Valid) {
            ui->errorLabel->setText("P2: " + getValidationError(p2));
        } else if (p1Valid && p2Valid && !notEqual) {
            ui->errorLabel->setText("Names must be different.");
        } else {
            ui->errorLabel->clear();
        }
    }
}

void LoginWindow::onTextChange(const QString &)
{
    updateContinueBtnState();
}

void LoginWindow::onContinueClicked()
{
    const QString p1 = ui->lineEditP1->text().trimmed();
    const QString p2 = ui->lineEditP2->text().trimmed();

    if (!isValidName(p1) || !isValidName(p2) || p1 == p2) {
        return;
    }

    MapSelectionDialog dialog(this);
    if(dialog.exec() == QDialog::Accepted){
        QString selectedMap = dialog.getSelectedMap();
        emit continueClicked(p1, p2, selectedMap);
    }
}
