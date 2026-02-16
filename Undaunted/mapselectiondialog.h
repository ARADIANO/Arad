#ifndef MAPSELECTIONDIALOG_H
#define MAPSELECTIONDIALOG_H

#include <QDialog>
#include <QString>

namespace Ui {
class MapSelectionDialog;
}

class MapSelectionDialog : public QDialog
{
    Q_OBJECT
    Ui::MapSelectionDialog *ui;
    QString selectedMap;
public:
    explicit MapSelectionDialog(QWidget *parent = nullptr);
    ~MapSelectionDialog();

    QString getSelectedMap() const;

private slots:
    void onMapButtonClicked();

};

#endif // MAPSELECTIONDIALOG_H
