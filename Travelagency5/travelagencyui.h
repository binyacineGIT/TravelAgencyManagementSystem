#ifndef TRAVELAGENCYUI_H
#define TRAVELAGENCYUI_H

#include <QMainWindow>
#include <QDialog>
#include <QListWidget>
#include <QListWidgetItem>
#include "flightbooking.h"
#include "hotelbooking.h"
#include "konsistenzpruefungen.h"
#include "rentalcarbooking.h"
#include "trainbooking.h"
#include "flightbooking.h"
#include "travelagency.h"
#include "buchungsdetails.h"
#include "kundensuche.h"
#include "checke.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class TravelAgencyUi;
}
QT_END_NAMESPACE

class TravelAgencyUi : public QMainWindow
{
    Q_OBJECT

public:
    TravelAgencyUi(QWidget *parent = nullptr);
    ~TravelAgencyUi();

    void openOhneFehler();
    void openMitFehler(const QString& details);
    //void showBookingDetails(QListWidgetItem* item);
    void on_actiondatei_einlesen_triggered();
    void KundendatenAnzeigen(long id);
    void on_actionsuche_triggered();
    void showReiseDetails(const QModelIndex &index);
    void showBookingDetails(const QModelIndex &index);
    void BuchungAufEinerKarteAnzeigen(shared_ptr<Travel>travel);
    void setupFlightTab(shared_ptr<FlightBooking>fb);
    void setupHotelTab(shared_ptr<HotelBooking>hb);
    void setupTrainTab(shared_ptr<Trainticket>tb);
    void setupRentalcar(shared_ptr<RentalCarReservation> rb);
    void showError(const QString& message, QWidget* parent = nullptr);
    void showInfo(const QString& message, QWidget* parent = nullptr);
    shared_ptr<Booking> getAktuelleBuchung() const;
    shared_ptr<Customer> getAktuelCustomer() const;
    void setAktuelCustomer(const shared_ptr<Customer> &newAktuelCustomer);
    void setAktuelleBuchung(const shared_ptr<Booking> &newAktuelleBuchung);


signals:
    void buchungGeaendert();

private slots:
    //bool runCheck();
    void on_pushButton_Speichern_2_clicked();
    void on_pushButton_abbrechen_2_clicked();
    void on_doubleSpinBox_Preis_2_valueChanged(double arg1);
    void on_dateEdit_von_2_userDateChanged(const QDate &date);
    void on_dateEdit_bis_2_userDateChanged(const QDate &date);
    void on_lineEdit_vonF_2_textChanged(const QString &arg1);
    void on_lineEdit_nach_2_textChanged(const QString &arg1);
    void on_lineEdit_airline_2_textChanged(const QString &arg1);
    void on_lineEdit_bookingsclass_2_textChanged(const QString &arg1);
    void on_lineEdit_pickup_2_textChanged(const QString &arg1);
    void on_lineEdit_return_2_textChanged(const QString &arg1);
    void on_lineEdit_company_2_textChanged(const QString &arg1);
    void on_lineEdit_vehicle_2_textChanged(const QString &arg1);
    void on_lineEdit_hotel_2_textChanged(const QString &arg1);
    void on_lineEdit_town_2_textChanged(const QString &arg1);
    void on_lineEdit_room_2_textChanged(const QString &arg1);
    void on_lineEdit_von_2_textChanged(const QString &arg1);
    void on_timeEdit_abfahrt_2_timeChanged(const QTime &time);
    void on_lineEdit_nach_Z_2_textChanged(const QString &arg1);
    void on_timeEdit_ankunft_2_timeChanged(const QTime &time);
    void on_lineEdit_ticket_2_textChanged(const QString &arg1);
    void on_listWidget_haltestelle_2_itemChanged(QListWidgetItem *item);
    void on_pushButton_Save_clicked();
    void on_pushButton_Exit_clicked();
    void on_actioncheck_triggered();

    void on_actionsave_triggered();

    void updateCheckSetting(bool checkUeberschneidung,bool checkHotel , bool checkFehlHotel , bool checkMietwagen);

    void on_action_bersicht_triggered();

private:
    Ui::TravelAgencyUi *ui;
    shared_ptr<travelAgency>reiseburo;
    Ui::buchungsDetails *BookingUi;
    shared_ptr<buchungsDetails>EinDetail;
    bool geaendert = false;
    shared_ptr<Booking>aktuelleBuchung;
    shared_ptr<Customer>aktuelCustomer;
    Checke* check = nullptr;

    KonsistenzPruefungen * pruefung;
    bool checkUeberschneidung = false;
    bool checkUeberfluessigeHotel  = false;
    bool checkFehlendeHotel = false;
    bool checkMietwagen = false;
};




class TravelAgencyDialog : public QDialog {
    Q_OBJECT
public:
    explicit TravelAgencyDialog(shared_ptr<travelAgency> reise, QWidget *parent = nullptr);

private:
    QListWidget* customerListWidget;
    shared_ptr<travelAgency> reise;
};

#endif // TRAVELAGENCYUI_H
