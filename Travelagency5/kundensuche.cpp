#include "kundensuche.h"
#include "ui_kundensuche.h"
#include <QMessageBox>

kundenSuche::kundenSuche(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::kundenSuche)
{
    ui->setupUi(this);
     connect(ui->pushButton_ok_2 ,&QPushButton::clicked , this, &kundenSuche::on_pushButton_ok_clicked);
}

kundenSuche::~kundenSuche()
{
    delete ui;
}

void kundenSuche::on_pushButton_ok_clicked()
{
    int kundenId = static_cast<int>(ui->doubleSpinBoxKundeId_2->value());

    if (kundenId > 0) {  // einfache Prüfung, kann angepasst werden
        emit KundenIdEingeben(kundenId);
        this->accept(); // Dialog schließen
    } else {
        QMessageBox::warning(this, "Ungültige ID", "Bitte eine gültige Kunden-ID eingeben.");
    }
}
