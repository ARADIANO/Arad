#include "loginwindow.h"
#include "ui_loginwindow.h"
#include "MapSelectionDialog.h"
#include <QRegularExpression>
#include <QShowEvent>
#include <QDebug>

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
    if (name.length() < 8)
        return ("Must be at least 8 characters.");
    if (!name[0].isLetter())
        return ("Must start with a letter.");
    if (!name.contains(QRegularExpression("[a-z]")))
        return ("Must contain at least one lowercase letter.");
    if (!name.contains(QRegularExpression("[A-Z]")))
        return ("Must contain at least one uppercase letter.");
    if (!name.contains(QRegularExpression("\\d")))
        return ("Must contain at least one number.");
    if (!name.contains(QRegularExpression("[@!#$]")))
        return ("Must contain at least one special character (@!#$).");
    return QString();
}

void LoginWindow::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);

    ui->lineEditP1->clear();
    ui->lineEditP2->clear();
    ui->lineEditP1->setFocus();
    updateContinueBtnState();
    if(ui->errorLabel) ui->errorLabel->clear();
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

    const bool ok = isValidName(p1) && isValidName(p2) && (p1 != p2);
    ui->continueBtn->setEnabled(ok);

    if (ui->errorLabel) {
        if (p1.isEmpty() && p2.isEmpty()) {
            ui->errorLabel->clear();
        } else if (!isValidName(p1) || !isValidName(p2)) {
            QString err1 = getValidationError(p1);
            QString err2 = getValidationError(p2);
            ui->errorLabel->setText(err1.isEmpty() ? err2 : err1);
        } else if (p1 == p2) {
            ui->errorLabel->setText("Names must not be equal.");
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
        updateContinueBtnState();
        return;
    }

    MapSelectionDialog dialog(this);

    if(dialog.exec() == QDialog::Accepted){
        QString selectedMap = dialog.getSelectedMap();
        emit continueClicked(p1, p2, selectedMap);
    }
}

