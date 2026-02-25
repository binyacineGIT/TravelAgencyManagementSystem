#ifndef KONSISTENZPRUEFUNGEN_H
#define KONSISTENZPRUEFUNGEN_H

#include <QDialog>

namespace Ui {
class KonsistenzPruefungen;
}

class KonsistenzPruefungen : public QDialog
{
    Q_OBJECT

public:
    explicit KonsistenzPruefungen(QWidget *parent = nullptr);
    ~KonsistenzPruefungen();

signals:
    void istCheckAngekreuzt (bool checkUeberschneidung,bool checkHotel , bool checkFehlHotel , bool checkMietwagen);
private slots:
    void on_pushButton_ok_clicked();

    //void on_pushButton_cancel_clicked();

private:
    Ui::KonsistenzPruefungen *ui;
};

#endif // KONSISTENZPRUEFUNGEN_H
