#ifndef KUNDENSUCHE_H
#define KUNDENSUCHE_H

#include <QDialog>

namespace Ui {
class kundenSuche;
}

class kundenSuche : public QDialog
{
    Q_OBJECT

public:
    explicit kundenSuche(QWidget *parent = nullptr);
    ~kundenSuche();
private slots:
    void on_pushButton_ok_clicked();
signals:
    void KundenIdEingeben(int wert); //Signal an Mainwindow
private:
    Ui::kundenSuche *ui;
};

#endif // KUNDENSUCHE_H
