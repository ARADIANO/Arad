#include "mapselectiondialog.h"
#include "ui_mapselectiondialog.h"

MapSelectionDialog::MapSelectionDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::MapSelectionDialog)
{
    ui->setupUi(this);

    setWindowTitle("Select Your Battlefield");

    connect(ui->map1Btn, &QToolButton::clicked, this, &MapSelectionDialog::onMapButtonClicked);
    connect(ui->map2Btn, &QToolButton::clicked, this, &MapSelectionDialog::onMapButtonClicked);
    connect(ui->map3Btn, &QToolButton::clicked, this, &MapSelectionDialog::onMapButtonClicked);
    connect(ui->map4Btn, &QToolButton::clicked, this, &MapSelectionDialog::onMapButtonClicked);
    connect(ui->map5Btn, &QToolButton::clicked, this, &MapSelectionDialog::onMapButtonClicked);
}

void MapSelectionDialog::onMapButtonClicked()
{
    QObject* senderBtn = sender();

    if (senderBtn == ui->map1Btn) {
        selectedMap = "map1";
    } else if (senderBtn == ui->map2Btn) {
        selectedMap = "map2";
    } else if (senderBtn == ui->map3Btn) {
        selectedMap = "map3";
    }else if (senderBtn == ui->map4Btn) {
        selectedMap = "map4";
    }else if (senderBtn == ui->map5Btn) {
        selectedMap = "map5";
    }


    if (!selectedMap.isEmpty()) {
        accept();
    }
}

QString MapSelectionDialog::getSelectedMap() const {
    return selectedMap;
}

MapSelectionDialog::~MapSelectionDialog()
{
    delete ui;
}
