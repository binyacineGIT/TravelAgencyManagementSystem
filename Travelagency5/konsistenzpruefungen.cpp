#include "konsistenzpruefungen.h"
#include "ui_konsistenzpruefungen.h"

KonsistenzPruefungen::KonsistenzPruefungen(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::KonsistenzPruefungen)
{
    ui->setupUi(this);
    resize(125 , 150);
}

KonsistenzPruefungen::~KonsistenzPruefungen()
{
    delete ui;
}

void KonsistenzPruefungen::on_pushButton_ok_clicked()
{
    bool checkUe = ui->checkBox_ueberschneidung->isChecked();
    bool checkHotel = ui->checkBox_ueberfluessige_HotelBuchung->isChecked();
    bool checkFehlHotel = ui->checkBox_Fehlende_HotelBuchung->isChecked();
    bool checkMiet = ui->checkBox_Ueberflussige_MietwagenBuchung->isChecked();


    emit istCheckAngekreuzt(checkUe, checkHotel, checkFehlHotel, checkMiet);
    this->close();

}




