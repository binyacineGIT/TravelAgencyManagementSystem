#include "travelagencyui.h"
#include "json.hpp"
#include "ui_buchungsdetails.h"
#include "ui_kundensuche.h"
#include "ui_travelagencyui.h"
#include <QFileDialog>
#include <QString>
#include <QDebug>
#include <QMessageBox>
#include <QLineEdit>
#include <QListWidget>
#include <QFormLayout>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QStandardItemModel>
#include <QIcon>
#include <QFileDialog>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <fstream>
#include <QDesktopServices>
using json = nlohmann::json;

const string monate[] = {"Januar", "Februar" , "Marz" ,"April", "Juni" , "Juli",
                         " August", "September", "Oktober", "November" , "Dezember"};
const string Tag[] = {"Montag", "Dienstag", "Mittwoch", "Donnerstag","Freitag", "Samstag", "Sonntag"};

TravelAgencyUi::TravelAgencyUi(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::TravelAgencyUi)
    , reiseburo(new travelAgency)
    ,EinDetail(new buchungsDetails(this))
    ,pruefung(new KonsistenzPruefungen(this))
{
    ui->setupUi(this);
    BookingUi = EinDetail->getUi();
    BookingUi->listWidget_haltestelle_2->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked);
    ui->centralwidget->hide();
    resize(700, 700);

    check = new Checke(reiseburo, this);
    ui->pushButton_Save->setEnabled(false);
    connect(ui->tableView_Reisen, &QTableView::doubleClicked, this, &TravelAgencyUi::showReiseDetails);
    connect(ui->tableView_ReiseDetails, &QTableView::doubleClicked, this , &TravelAgencyUi::showBookingDetails);
    connect(ui->actiondatei_einlesen , &QAction::triggered , this , &TravelAgencyUi::on_actiondatei_einlesen_triggered);
    connect(ui->actionsuche, &QAction::triggered , this , &TravelAgencyUi::on_actionsuche_triggered);
    connect(ui->actioncheck , &QAction::triggered , this, &TravelAgencyUi::on_actioncheck_triggered );
    connect(pruefung, &KonsistenzPruefungen::istCheckAngekreuzt, this,[this](bool checkUe, bool checkHotel, bool checkFehlHotel, bool checkMiet){
        this->updateCheckSetting(checkUe, checkHotel, checkFehlHotel, checkMiet);
        emit buchungGeaendert();
    });
    connect(this, &TravelAgencyUi::buchungGeaendert, this, [this](){
        if (!aktuelCustomer) return;

        QString message;
        check->clearTable();

        for(const auto &travel : this->aktuelCustomer->getTravelList()){
            (*check)(message, this->aktuelCustomer, travel,
                     checkUeberschneidung, checkUeberfluessigeHotel,
                     checkFehlendeHotel, checkMietwagen);
        }
        check->show();
    });
}

TravelAgencyUi::~TravelAgencyUi(){
    delete ui;
    delete check;
}
void TravelAgencyUi::openOhneFehler()
{
    QString message;
    float gesamstWert = reiseburo->getTotalpreisFlugbuchung() + reiseburo->getTotalpreisHotelbuchung()+
                        reiseburo->getTotalpreisMietwagenbuchung()+reiseburo->getTotalpreisZugbuchung();

    message = "Es wurden " + QString::number(reiseburo->getAnzahlFlugbuchung()) +" Flugbuchungen, "
              +QString::number(reiseburo->getAnzahlMietwagenbuchung())+" Mietwagenbuchungen, "
              +QString::number(reiseburo->getAnzahlHotelbuchung())+" Hotelbuchungen und "
              +QString::number(reiseburo->getAnzahlZugbuchung()) +" Zugbuchungen  in Gesamwert von "
              + QString::number(gesamstWert)+"€ .\n Der Kunde mit der Id 1 hat "
              +QString::number(reiseburo->anzahlReisenEinerKunde(1)) +" Reisen gebucht. Zur Reise mit der Id 17 gehören "
              +QString::number(reiseburo->anzahlBuchungenEinerReise(17)) + " Buchungen" ;

    QMessageBox msg;
    msg.setWindowTitle("Datei erfolgreich eingelesen");
    msg.setText(message);
    msg.setStandardButtons(QMessageBox::Ok);

    auto ret = msg.exec();
    showInfo("jetzt werden Flughafen Data  eingelesen");

    QString file =  QFileDialog::getOpenFileName(
        this,               // Eltern-Widget
        "Datei öffnen",     // Titel des Dialogs
        ""                  // Startverzeichnis ("" = aktuelles Verzeichnis)
        );

    if(reiseburo->AirportDatenEinlesen(file)){
        showInfo("Flughafen Daten erfolgreich eingelesen");
    }



    check->clearTable();
    for (const auto& customer : reiseburo->getAllCustomers()) {
        for (const auto& travel : customer->getTravelList()) {
            QString message;
            (*check)(message, customer, travel, true, true, true, true);
        }
    }
    check->show();
}

void TravelAgencyUi::openMitFehler(const QString& details)
{
    QString message2= "Wenn Sie die Datei bereits korrigiert haben , waehlen Sie 'Retry' . Waehlen sie 'Discard'"
                       ", um alle Buchungen zu loeschen und 'Cancel ' , um die vorhandenen Buchungen stehenzulassen"
                       "und diesen Dialog verlassen";
    QMessageBox msg;
    msg.setWindowTitle("Fehler beim Einlesen der Buchungen");
    msg.setText(details);
    msg.setDetailedText(message2);
    msg.setStandardButtons(QMessageBox::Retry | QMessageBox::Discard | QMessageBox::Cancel);

    auto ret = msg.exec();
    if(ret == QMessageBox::Retry ){
        on_actiondatei_einlesen_triggered();
    }
    else if(ret == QMessageBox::Discard){
        reiseburo->bookingleeren();
        QMessageBox message3;
        message3.setText("Die vorhanden Buchungen wurden erfolgreich geloescht");
        message3.setStandardButtons(QMessageBox::Cancel);
        message3.exec();
    }
}

void TravelAgencyUi::on_actiondatei_einlesen_triggered()
{
    QString file =  QFileDialog::getOpenFileName(
        this,               // Eltern-Widget
        "Datei öffnen",     // Titel des Dialogs
        ""                  // Startverzeichnis ("" = aktuelles Verzeichnis)
        );

    if(!file.isEmpty()){
        qDebug()<<"Ausgewaehlte Datei "<<file;
    }

    try {
        reiseburo->bookingleeren();
        reiseburo->einLesen(file);
        this->openOhneFehler();
    }
    catch (const std::invalid_argument& e) {
        openMitFehler(QString::fromStdString(e.what()));
    }
    catch (const std::exception& e) {
        openMitFehler("Allgemeiner Fehler: " + QString::fromStdString(e.what()));
    }
    catch (...) {
        openMitFehler("Unbekannter Fehler beim Einlesen.");
    }

}
void TravelAgencyUi::KundendatenAnzeigen(long id)
{
    ui->groupBox_buchungsdetails->hide();
    ui->groupBox->clearFocus();
    shared_ptr<Customer>kunde1 = reiseburo->findCustomer(id);
    if(!kunde1){
        QMessageBox::warning(this,"Fehler", "Es gibt keinen Kunden Mit diesem ID");
        return;
    }
    this->setAktuelCustomer(reiseburo->findCustomer(id));
    ui->centralwidget->show();

    string Startdatum{}, Enddatum{} , Starttag{}, Startmonat{},Startjahr{}, Endtag{} , Endmonat{}, EndJahr{};
    QStandardItemModel *model = new QStandardItemModel(/*3,kunde1->getTravelList().size(),this*/);
    model->setHorizontalHeaderLabels(QStringList()<< "Reise-ID" << "Beginn der Reise" << "Ende der Reise");
    for(unsigned int i = 0; i<kunde1->getTravelList().size();i++){
        vector<shared_ptr<Booking>>TravelAbsteigend =kunde1->getTravelList()[i]->getTravelBookings();
        reiseburo->sortBuchungenAbsteigend(TravelAbsteigend);
        vector<shared_ptr<Booking>>TravelAufsteigend = kunde1->getTravelList()[i]->getTravelBookings();
        reiseburo->sortBuchungenAufsteigend(TravelAufsteigend);
        Startdatum = TravelAufsteigend[0]->getFromDate();
        Enddatum = TravelAbsteigend[0]->getToDate();
        Starttag = Startdatum.substr(6,2);
        Startmonat = Startdatum.substr(4,2);
        Startjahr = Startdatum.substr(0,4);
        string StartWochenTag = Tag[reiseburo->GetWochentag(Starttag, Startmonat, Startjahr)];
        Endtag = Enddatum.substr(6,2);
        Endmonat = Enddatum.substr(4,2);
        EndJahr  = Enddatum.substr(0,4);
        string EndWochenTag = Tag[reiseburo->GetWochentag(Endtag, Endmonat, EndJahr)];
        string dateBegin = StartWochenTag+","+Starttag+"."+monate[stoi(Startmonat)-1] +" "+ Startjahr;
        string dateEnde = EndWochenTag+","+Endtag+"."+monate[stoi(Endmonat)-1] +" "+ EndJahr;
        for(unsigned int j = 0; j<3;j++){
            ui->tableView_Reisen->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
            ui->tableView_Reisen->verticalHeader()->hide();

            if(j == 0){
                model->setItem(i,j, new QStandardItem(QString::fromStdString(to_string(kunde1->getTravelList()[i]->getId()))));
            }
            else if(j == 1){
                model->setItem(i,j, new QStandardItem(QString::fromStdString(dateBegin)));
            }else{
                model->setItem(i,j, new QStandardItem(QString::fromStdString(dateEnde)));
            }
        }
    }
    ui->lineEdit_Id->setText(QString::fromStdString(to_string(kunde1->getId())));
    ui->lineEdit_Name->setText(QString::fromStdString((kunde1->getFirstName()+" "+kunde1->getLastName())));
    ui->tableView_Reisen->setModel(model);
    ui->tableView_Reisen->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}
void TravelAgencyUi::on_actionsuche_triggered()
{
    ui->centralwidget->hide();
    kundenSuche *kunde = new kundenSuche();
    connect(kunde, &kundenSuche::KundenIdEingeben, this, &::TravelAgencyUi::KundendatenAnzeigen);
    kunde->show();
}

void TravelAgencyUi::showReiseDetails(const QModelIndex &index)
{
    ui->groupBox_buchungsdetails->show();
    string Startdatum{}, Enddatum{} , Starttag{}, Startmonat{},Startjahr{}, Endtag{} , Endmonat{}, EndJahr{};
    QStandardItemModel *model = new QStandardItemModel(this);

    if(!index.isValid()){
        QMessageBox::warning(this,"Fehler", " keine ID gefunden");
        return;
    }
    QString value = index.data().toString();
    int id = value.toInt();

    shared_ptr<Travel>travel = reiseburo->findTravel(id);
    if(travel == nullptr){
        QMessageBox::warning(this, "Fehler", "Reise nicht gefunden");
        return;
    }

    QIcon iconFlugzeug("/Users/yassincheikh/Downloads/Flug.jpeg");
    QIcon iconTrain("/Users/yassincheikh/Downloads/Train.jpeg");
    QIcon iconAuto("/Users/yassincheikh/Downloads/Auto.jpeg");
    QIcon iconhotel("/Users/yassincheikh/Downloads/hotel.jpeg");

    ui->lineEdit_ReiseID->setText(QString::fromStdString(to_string(id)));
    model->setHorizontalHeaderLabels(QStringList()<< "Buchungstyp" << "Start" << "Ende" <<"Preis");
    for(unsigned int i = 0; i<travel->getTravelBookings().size();i++){
        Startdatum = travel->getTravelBookings()[i]->getFromDate();
        Enddatum = travel->getTravelBookings()[i]->getToDate();

        Starttag = Startdatum.substr(6,2);
        Startmonat = Startdatum.substr(4,2);

        Startjahr = Startdatum.substr(0,4);
        string StartWochenTag = Tag[reiseburo->GetWochentag(Starttag, Startmonat, Startjahr)];

        Endtag = Enddatum.substr(6,2);
        Endmonat = Enddatum.substr(4,2);
        EndJahr  = Enddatum.substr(0,4);
        string EndWochenTag = Tag[reiseburo->GetWochentag(Endtag, Endmonat, EndJahr)];

        string dateBegin = StartWochenTag+","+Starttag+"."+monate[stoi(Startmonat)-1] +" "+ Startjahr;
        string dateEnde = EndWochenTag+","+Endtag+"."+monate[stoi(Endmonat)-1] +" "+ EndJahr;

        for(int j = 0; j<4;j++){
            ui->tableView_ReiseDetails->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
            ui->tableView_ReiseDetails->verticalHeader()->hide();

            if(j == 0){
                QStandardItem *itemType = new QStandardItem();
                if(travel->getTravelBookings()[i]->getType() == "Flight"){
                    itemType->setData(iconFlugzeug, Qt::DecorationRole);
                }else if(travel->getTravelBookings()[i]->getType() == "RentalCar"){
                    itemType->setData(iconAuto, Qt::DecorationRole);
                }else if(travel->getTravelBookings()[i]->getType() == "Hotel"){
                    itemType->setData(iconhotel, Qt::DecorationRole);
                }else{
                    itemType->setData(iconTrain, Qt::DecorationRole);
                }
                shared_ptr<Booking>booking = travel->getTravelBookings()[i];
                itemType->setData(QVariant::fromValue(booking), Qt::UserRole);
                model->setItem(i,j, itemType);
            }
            else if(j == 1){
                QStandardItem *itemStart = new QStandardItem(QString::fromStdString(dateBegin));
                model->setItem(i,j, itemStart);
            }else if(j == 2){
                QStandardItem *itemEnde = new QStandardItem(QString::fromStdString(dateEnde));
                model->setItem(i,j, itemEnde);
            }else{
                float preis  = (travel->getTravelBookings()[i]->getPrice());
                QString preisStr = QString::number(preis , 'f' , 2);
                QStandardItem *itemPreis = new QStandardItem(preisStr);
                model->setItem(i,j, itemPreis);
            }
        }
    }
    ui->tableView_ReiseDetails->setModel(model);
    ui->tableView_ReiseDetails->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    //QString baseUrl = "https://geojson.io/#data=data:application/json,";
    this->BuchungAufEinerKarteAnzeigen(travel);
}

void TravelAgencyUi::setupFlightTab(shared_ptr<FlightBooking>fb)
{
    BookingUi->lineEdit_vonF_2->setText(QString::fromStdString(fb->getFromDestination()));
    BookingUi->lineEdit_nach_2->setText(QString::fromStdString(fb->getToDestination()));
    BookingUi->lineEdit_airline_2->setText(QString::fromStdString(fb->getAirline()));
    string nameVon;
    for(const auto &[key , value]:reiseburo->getAirportDaten()){
        if(value->getIata_code() == fb->getFromDestination()){
            nameVon = value->getName();
            break;
        }
    }
    BookingUi->lineEdit_vonName->setText(QString::fromStdString(nameVon));
    string nameNach;
    for(const auto &[key , value]:reiseburo->getAirportDaten()){
        if(value->getIata_code() == fb->getToDestination()){
            nameNach = value->getName();
            break;
        }
    }
    BookingUi->lineEdit_nach_name->setText(QString::fromStdString(nameNach));
    if(fb->getBookingClass() == "Y"){
        BookingUi->lineEdit_bookingsclass_2->setText("Economy");
    }else if(fb->getBookingClass() == "W"){
        BookingUi->lineEdit_bookingsclass_2->setText("Premium Economy");
    }else if(fb->getBookingClass() == "J"){
        BookingUi->lineEdit_bookingsclass_2->setText("Business");
    }else{
        BookingUi->lineEdit_bookingsclass_2->setText("First");
    }
    BookingUi->tabWidget_2->setCurrentIndex(0);  // nur Tab 0 anzeigen

}

void TravelAgencyUi::setupHotelTab(shared_ptr<HotelBooking>hb)
{
    BookingUi->lineEdit_hotel_2->setText(QString::fromStdString(hb->getHotel()));
    BookingUi->lineEdit_town_2->setText(QString::fromStdString(hb->getTown()));
    if(hb->getRoomType() == "EZ"){
        BookingUi->lineEdit_room_2->setText("Einzelzimmer");
    }else if(hb->getRoomType() == "DZ"){
        BookingUi->lineEdit_room_2->setText("Doppelzimmer");
    }else if(hb->getRoomType() == "SU"){
        BookingUi->lineEdit_room_2->setText("Suite");
    }else{
        BookingUi->lineEdit_room_2->setText("Appartment");
    }

    BookingUi->tabWidget_2->setCurrentIndex(2);
}

void TravelAgencyUi::setupTrainTab(shared_ptr<Trainticket>tb)
{
    BookingUi->lineEdit_von_2->setText(QString::fromStdString(tb->getFromDestination()));

    BookingUi->timeEdit_abfahrt_2->setDisplayFormat("HH:mm");
    BookingUi->timeEdit_abfahrt_2->setTime(QTime::fromString(QString::fromStdString(tb->getUhrBeginn()), "HH:mm"));
    BookingUi->lineEdit_nach_Z_2->setText(QString::fromStdString(tb->getToDestination()));
    BookingUi->timeEdit_ankunft_2->setDisplayFormat("HH:mm");
    BookingUi->timeEdit_ankunft_2->setTime(QTime::fromString(QString::fromStdString(tb->getUhrEnde()), "HH:mm"));

    if(tb->getTicketType() == "SSP1"){
        BookingUi->lineEdit_ticket_2->setText("Supersparpreis 1. Klasse");
    }else if(tb->getTicketType() == "SSP2"){
        BookingUi->lineEdit_ticket_2->setText("Supersparpreis 2. Klasse");
    }else if(tb->getTicketType() == "SP1"){
        BookingUi->lineEdit_ticket_2->setText("Sparpreis 1. Klasse");
    }else if(tb->getTicketType() == "SP2"){
        BookingUi->lineEdit_ticket_2->setText("Sparpreis 2. Klasse");
    }else if(tb->getTicketType() == "FP1"){
        BookingUi->lineEdit_ticket_2->setText("Flexpreis 1. Klasse");
    }else{
        BookingUi->lineEdit_ticket_2->setText("Flexpreis 2. Klasse");
    }

    for (auto& halte : tb->getConnectingStation()) {
        BookingUi->listWidget_haltestelle_2->addItem(QString::fromStdString(halte.getStationName()));
    }
    BookingUi->tabWidget_2->setCurrentIndex(3);
}

void TravelAgencyUi::setupRentalcar(shared_ptr<RentalCarReservation> rb)
{
    BookingUi->lineEdit_pickup_2->setText(QString::fromStdString(rb->getPickupLocation()));
    BookingUi->lineEdit_return_2->setText(QString::fromStdString(rb->getReturnLocation()));
    BookingUi->lineEdit_company_2->setText(QString::fromStdString(rb->getCompany()));
    BookingUi->lineEdit_vehicle_2->setText(QString::fromStdString(rb->getVehicleClass()));
    BookingUi->tabWidget_2->setCurrentIndex(1);
}

void TravelAgencyUi::showError(const QString &message, QWidget *parent) {
    QMessageBox::critical(parent, "Fehler", "<span style='color:red; font-weight:bold;'>" + message + "</span>");
}

void TravelAgencyUi::showInfo(const QString &message, QWidget *parent) {
    QMessageBox::information(parent, "Info", message);
}

void TravelAgencyUi::showBookingDetails(const QModelIndex &index)
{
    QModelIndex firstColumnIndex = index.siblingAtColumn(0); // sicherstellen, dass du bei Spalte 0 bist
    QVariant var = firstColumnIndex.data(Qt::UserRole);
    std::shared_ptr<Booking> booking = var.value<std::shared_ptr<Booking>>();
    this->setAktuelleBuchung(booking);
    if(booking == nullptr){
        QMessageBox::warning(this,"Fehler", " keine gueltige Buchung gefunden");
        return;
    }
    QIcon iconFlugzeug("/Users/yassincheikh/Downloads/Flug.jpeg");
    QIcon iconTrain("/Users/yassincheikh/Downloads/Train.jpeg");
    QIcon iconAuto("/Users/yassincheikh/Downloads/Auto.jpeg");
    QIcon iconhotel("/Users/yassincheikh/Downloads/hotel.jpeg");

    BookingUi->tabWidget_2->setTabIcon(0, iconFlugzeug);
    BookingUi->tabWidget_2->setTabIcon(2, iconhotel);
    BookingUi->tabWidget_2->setTabIcon(1, iconAuto);
    BookingUi->tabWidget_2->setTabIcon(3, iconTrain);
    BookingUi->lineEdit_Id_2->setText(QString::fromStdString(booking->getId()));
    BookingUi->doubleSpinBox_Preis_2->setDecimals(2);
    BookingUi->doubleSpinBox_Preis_2->setValue(booking->getPrice());
    BookingUi->dateEdit_von_2->setDisplayFormat("dd.MM.yyyy");
    BookingUi->dateEdit_von_2->setDate(QDate::fromString(QString::fromStdString(booking->getFromDate()), "yyyyMMdd"));
    BookingUi->dateEdit_bis_2->setDisplayFormat("dd.MM.yyyy");
    BookingUi->dateEdit_bis_2->setDate(QDate::fromString(QString::fromStdString(booking->getToDate()), "yyyyMMdd"));

    if(auto fb = dynamic_pointer_cast<FlightBooking>(booking)){
        setupFlightTab(fb);
    }
    else if(auto hb = dynamic_pointer_cast<HotelBooking>(booking)){
        setupHotelTab(hb);
    }
    else if(auto rb = dynamic_pointer_cast<RentalCarReservation>(booking)){
        setupRentalcar(rb);
    }
    else if(auto tb = dynamic_pointer_cast<Trainticket>(booking)){
        setupTrainTab(tb);
    }
    EinDetail->exec();
}

void TravelAgencyUi::BuchungAufEinerKarteAnzeigen(std::shared_ptr<Travel> travel)
{
    QJsonArray features;

    for (const auto& booking : travel->getTravelBookings()) {
        QJsonObject feature;
        QJsonObject properties;
        QJsonObject geometry;

        if (auto flight = std::dynamic_pointer_cast<FlightBooking>(booking)) {
            properties["type"] = "Flight";
            properties["airline"] = QString::fromStdString(flight->getAirline());
            properties["from"] = QString::fromStdString(flight->getFromDestination());
            properties["to"] = QString::fromStdString(flight->getToDestination());

            properties["stroke"] = "#ff00ff";
            properties["stroke-width"] = 4;

            geometry["type"] = "LineString";
            QJsonArray coords;

            QJsonArray from;
            from.append(flight->getFromDestLongitude());
            from.append(flight->getFromDestLatitude());

            QJsonArray to;
            to.append(flight->getToDestLongitude());
            to.append(flight->getToDestLatitude());

            coords.append(from);
            coords.append(to);
            geometry["coordinates"] = coords;
        }

        else if (auto hotel = std::dynamic_pointer_cast<HotelBooking>(booking)) {
            properties["type"] = "Hotel";
            properties["hotel"] = "Hotel: " + QString::fromStdString(hotel->getHotel());
            properties["name"] = "Hotel: " + QString::fromStdString(hotel->getHotel());
            properties["marker-color"] = "#00ff00";

            geometry["type"] = "Point";
            QJsonArray coords;
            coords.append(hotel->getHotelLongitude());
            coords.append(hotel->getHotelLatitude());
            geometry["coordinates"] = coords;
        }

        else if (auto car = std::dynamic_pointer_cast<RentalCarReservation>(booking)) {
            properties["type"] = "Rentalcar";
            properties["company"] = QString::fromStdString(car->getCompany());
            properties["stroke"] = "#0000ff";
            properties["stroke-width"] = 4;

            if (car->getPickupLatitude() != car->getReturnLatitude() ||
                car->getPickupLongitude() != car->getReturnLongitude()) {
                properties["from"] = QString::fromStdString(car->getPickupLocation());
                properties["to"] = QString::fromStdString(car->getReturnLocation());

                geometry["type"] = "LineString";
                QJsonArray from;
                from.append(car->getPickupLongitude());
                from.append(car->getPickupLatitude());

                QJsonArray to;
                to.append(car->getReturnLongitude());
                to.append(car->getReturnLatitude());

                QJsonArray coords;
                coords.append(from);
                coords.append(to);
                geometry["coordinates"] = coords;
            } else {
                geometry["type"] = "Point";
                properties["marker-color"] = "#0000ff";
                QJsonArray coords;
                coords.append(car->getPickupLongitude());
                coords.append(car->getPickupLatitude());
                geometry["coordinates"] = coords;
            }
        }
        else if (auto train = std::dynamic_pointer_cast<Trainticket>(booking)) {
            properties["type"] = "Train";
            properties["from"] = QString::fromStdString(train->getFromDestination());
            properties["to"] = QString::fromStdString(train->getToDestination());
            properties["stroke"] = "#00f4ff";
            properties["stroke-width"] = 4;

            geometry["type"] = "LineString";
            QJsonArray coords;

            // Startbahnhof
            QJsonArray from;
            from.append(train->getFromStationLongitude());
            from.append(train->getFromStationLatitude());
            coords.append(from);

            // Zwischenstationen
            for (const auto& station : train->getConnectingStation()) {
                QJsonArray ueber;
                properties["ueber"] = QString::fromStdString(station.getStationName());
                ueber.append(station.getLongitude());
                ueber.append(station.getLatitude());
                coords.append(ueber);
            }
            // Zielbahnhof
            QJsonArray to;
            to.append(train->getToStationLongitude()); // stroke :: farbe ; stroke-width : size; 0000ff , ff0000 , 00ff00 , 00fa43
            to.append(train->getToStationLatitude());
            coords.append(to);

            geometry["coordinates"] = coords;
        }

        feature["type"] = "Feature";
        feature["geometry"] = geometry;
        feature["properties"] = properties;
        features.append(feature);
    }

    QJsonObject geoJson;
    geoJson["type"] = "FeatureCollection";
    geoJson["features"] = features;

    QJsonDocument doc(geoJson);
    QString geoJsonString = doc.toJson(QJsonDocument::Compact);

    QUrl url("https://geojson.io/#data=data:application/json," + QUrl::toPercentEncoding(geoJsonString));
    QDesktopServices::openUrl(url);
}


void TravelAgencyUi::on_pushButton_Speichern_2_clicked()
{
    auto it = reiseburo->getAirportDaten().find(BookingUi->lineEdit_vonF_2->text().toStdString());
    if(it == reiseburo->getAirportDaten().end()){
        this->showError("Ungultiger Iata_Code");
        return;
    }
    auto it2 = reiseburo->getAirportDaten().find(BookingUi->lineEdit_nach_2->text().toStdString());
    if(it2 == reiseburo->getAirportDaten().end()){
        this->showError("Ungultiger Iata_Code");
        return;
    }
    if(!aktuelleBuchung) return;
    if(auto flight = dynamic_pointer_cast<FlightBooking>(aktuelleBuchung)){
        flight->setAirline(BookingUi->lineEdit_airline_2->text().toStdString());
        flight->setFromDestination(BookingUi->lineEdit_vonF_2->text().toStdString());
        flight->setToDestination(BookingUi->lineEdit_nach_2->text().toStdString());
        flight->setBookingClass(BookingUi->lineEdit_bookingsclass_2->text().toStdString());
        flight->setPrice(BookingUi->doubleSpinBox_Preis_2->value());
        flight->setFromDate(BookingUi->dateEdit_von_2->date().toString("yyyyMMdd").toStdString());
        flight->setToDate(BookingUi->dateEdit_bis_2->date().toString("yyyyMMdd").toStdString());
        flight->setId(BookingUi->lineEdit_Id_2->text().toStdString());
    }
    if(auto hotel = dynamic_pointer_cast<HotelBooking>(aktuelleBuchung)){
        hotel->setHotel(BookingUi->lineEdit_hotel_2->text().toStdString());
        hotel->setTown(BookingUi->lineEdit_town_2->text().toStdString());
        hotel->setRoomType(BookingUi->lineEdit_room_2->text().toStdString());
        hotel->setPrice(BookingUi->doubleSpinBox_Preis_2->value());
        hotel->setFromDate(BookingUi->dateEdit_von_2->date().toString("yyyyMMdd").toStdString());
        hotel->setToDate(BookingUi->dateEdit_bis_2->date().toString("yyyyMMdd").toStdString());
        hotel->setId(BookingUi->lineEdit_Id_2->text().toStdString());
    }
    if(auto car = dynamic_pointer_cast<RentalCarReservation>(aktuelleBuchung)){
        car->setPickupLocation(BookingUi->lineEdit_pickup_2->text().toStdString());
        car->setReturnLocation(BookingUi->lineEdit_return_2->text().toStdString());
        car->setCompany(BookingUi->lineEdit_company_2->text().toStdString());
        car->setVehicleClass(BookingUi->lineEdit_vehicle_2->text().toStdString());
        car->setPrice(BookingUi->doubleSpinBox_Preis_2->value());
        car->setFromDate(BookingUi->dateEdit_von_2->date().toString("yyyyMMdd").toStdString());
        car->setToDate(BookingUi->dateEdit_bis_2->date().toString("yyyyMMdd").toStdString());
        car->setId(BookingUi->lineEdit_Id_2->text().toStdString());
    }
    if(auto train = dynamic_pointer_cast<Trainticket>(aktuelleBuchung)){
        train->setFromDestination(BookingUi->lineEdit_von_2->text().toStdString());
        train->setToDestination(BookingUi->lineEdit_nach_Z_2->text().toStdString());
        train->setUhrBeginn(BookingUi->timeEdit_abfahrt_2->time().toString("HH:mm").toStdString());
        train->setUhrEnde(BookingUi->timeEdit_ankunft_2->time().toString("HH:mm").toStdString());
        train->setTicketType(BookingUi->lineEdit_ticket_2->text().toStdString());
        train->setPrice(BookingUi->doubleSpinBox_Preis_2->value());
        train->setFromDate(BookingUi->dateEdit_von_2->date().toString("yyyyMMdd").toStdString());
        train->setToDate(BookingUi->dateEdit_bis_2->date().toString("yyyyMMdd").toStdString());
        train->setId(BookingUi->lineEdit_Id_2->text().toStdString());
    }

    geaendert = false;
    BookingUi->pushButton_Speichern_2->setEnabled(false);

    this->on_actioncheck_triggered();
    EinDetail->accept();
}
void TravelAgencyUi::on_pushButton_abbrechen_2_clicked()
{
    if(geaendert){
        auto reply = QMessageBox::question(this, "Abbrechen" , "Aenderungen verwerfen ?" , QMessageBox::Yes|QMessageBox::No);
        if(reply == QMessageBox::No) return;
    }
    EinDetail->reject();
}
void TravelAgencyUi::on_doubleSpinBox_Preis_2_valueChanged(double arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}
void TravelAgencyUi::on_dateEdit_von_2_userDateChanged(const QDate &date)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}

void TravelAgencyUi::on_dateEdit_bis_2_userDateChanged(const QDate &date)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}

void TravelAgencyUi::on_lineEdit_vonF_2_textChanged(const QString &arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}

void TravelAgencyUi::on_lineEdit_nach_2_textChanged(const QString &arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}

void TravelAgencyUi::on_lineEdit_airline_2_textChanged(const QString &arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}

void TravelAgencyUi::on_lineEdit_bookingsclass_2_textChanged(const QString &arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}


void TravelAgencyUi::on_lineEdit_pickup_2_textChanged(const QString &arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}

void TravelAgencyUi::on_lineEdit_return_2_textChanged(const QString &arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}

void TravelAgencyUi::on_lineEdit_company_2_textChanged(const QString &arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}

void TravelAgencyUi::on_lineEdit_vehicle_2_textChanged(const QString &arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}

void TravelAgencyUi::on_lineEdit_hotel_2_textChanged(const QString &arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}


void TravelAgencyUi::on_lineEdit_town_2_textChanged(const QString &arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}


void TravelAgencyUi::on_lineEdit_room_2_textChanged(const QString &arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}

void TravelAgencyUi::on_lineEdit_von_2_textChanged(const QString &arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}

void TravelAgencyUi::on_timeEdit_abfahrt_2_timeChanged(const QTime &time)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}

void TravelAgencyUi::on_lineEdit_nach_Z_2_textChanged(const QString &arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}


void TravelAgencyUi::on_timeEdit_ankunft_2_timeChanged(const QTime &time)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}

void TravelAgencyUi::on_lineEdit_ticket_2_textChanged(const QString &arg1)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}


void TravelAgencyUi::on_listWidget_haltestelle_2_itemChanged(QListWidgetItem *item)
{
    geaendert = true;
    BookingUi->pushButton_Speichern_2->setEnabled(true);
    ui->pushButton_Save->setEnabled(true);
}

void TravelAgencyUi::on_pushButton_Save_clicked()
{
     emit buchungGeaendert();

    // QString message;
    // Checke checke(reiseburo);
    // if (checke(message, aktuelCustomer)) {
     //   return; // Abbrechen, falls Fehler bei Überschneidung
    // }

    QString fileName = QFileDialog::getSaveFileName(this , tr("Speichern unter") , "" , tr("JSon-Dateien (*.json)"));

    json bookingArray = json::array();
    if(!fileName.isEmpty()){
        for (auto booking : reiseburo->getBookings()) {
            json obj;
            shared_ptr<Customer>actuelCustomer = reiseburo->getCustomer(booking->getTravelId());
            obj["type"] = booking->getType();
            obj["id"] = booking->getId();
            obj["fromDate"] = booking->getFromDate();
            obj["toDate"] = booking->getToDate();
            obj["price"] = booking->getPrice();
            obj["travelId"] = static_cast<int>(booking->getTravelId());
            obj["customerId"] = static_cast<int>(actuelCustomer->getId());
            obj["customerFirstname"] = actuelCustomer->getFirstName();
            obj["customerLastname"] = actuelCustomer->getLastName();
            if(shared_ptr<FlightBooking>flight = dynamic_pointer_cast<FlightBooking>(booking)){
                obj["fromDest"] = flight->getFromDestination();
                obj["toDest"] = flight->getToDestination();
                obj["airline"] = flight->getAirline();
                obj["bookingClass"] = flight->getBookingClass();
                obj["fromDestLatitude"] = flight->getFromDestLatitude();
                obj["fromDestLongitude"] = flight->getFromDestLongitude();
                obj["toDestLatitude"] = flight->getToDestLatitude();
                obj["toDestLongitude"] = flight->getToDestLongitude();
            }
            else if(shared_ptr<HotelBooking>hotel = dynamic_pointer_cast<HotelBooking>(booking)){
                obj["hotel"] =hotel->getHotel();
                obj["town"] =hotel->getTown();
                obj["roomType"] = hotel->getRoomType();
                obj["hotelLatitude"] = hotel->getHotelLatitude();
                obj["hotelLongitude"] = hotel->getHotelLongitude();
            }
            else if(shared_ptr<Trainticket>train = dynamic_pointer_cast<Trainticket>(booking)){
                obj["fromStation"] = train->getFromDestination();
                obj["toStation"] = train->getToDestination();
                obj["departureTime"] = train->getUhrBeginn();
                obj["arrivalTime"] = train->getUhrEnde();
                obj["ticketType"] = train->getTicketType();
                obj["fromStationLatitude"] = train->getFromStationLatitude();
                obj["fromStationLongitude"] = train->getFromStationLongitude();
                obj["toStationLatitude"] = train->getToStationLatitude();
                obj["toStationLongitude"] = train->getToStationLongitude();

                json haltestellen = json::array();
                for (const auto& station : train->getConnectingStation()) {
                    json obj2;
                    obj2["latitude"] = station.getLatitude();
                    obj2["longitude"] = station.getLongitude();
                    obj2["stationName"] = station.getStationName();
                    haltestellen.push_back(obj2);
                }
                obj["connectingStation"] = haltestellen; // immer hinzufügen
            }
            else if(shared_ptr<RentalCarReservation>car = dynamic_pointer_cast<RentalCarReservation>(booking)){
                obj["pickupLocation"] = car->getPickupLocation();
                obj["returnLocation"] = car->getReturnLocation();
                obj["company"] = car->getCompany();
                obj["vehicleClass"] = car->getVehicleClass();
                obj["pickupLatitude"] = car->getPickupLatitude();
                obj["pickupLongitude"] = car->getPickupLongitude();
                obj["returnLatitude"] = car->getReturnLatitude();
                obj["returnLongitude"] = car->getReturnLongitude();
            }
            bookingArray.push_back(obj);
        }
        // Speichern in Datei
        std::ofstream outFile(fileName.toStdString());
        if (!outFile.is_open()) {
            QMessageBox::warning(this, tr("Fehler"), tr("Datei konnte nicht geöffnet werden!"));
            return;
        }
        outFile << bookingArray.dump(4);  // Schöner formatieren
        outFile.close();
        geaendert = false;
        ui->pushButton_Save->setEnabled(false);
    }
}
void TravelAgencyUi::on_pushButton_Exit_clicked()
{
    QApplication::quit();
}

void TravelAgencyUi::setAktuelleBuchung(const shared_ptr<Booking> &newAktuelleBuchung)
{
    aktuelleBuchung = newAktuelleBuchung;
}



shared_ptr<Customer> TravelAgencyUi::getAktuelCustomer() const
{
    return aktuelCustomer;
}

void TravelAgencyUi::setAktuelCustomer(const shared_ptr<Customer> &newAktuelCustomer)
{
    aktuelCustomer = newAktuelCustomer;
}

void TravelAgencyUi::on_actioncheck_triggered()
{
   // pruefung = new KonsistenzPruefungen(this);
    pruefung->show();
    emit buchungGeaendert();

}


void TravelAgencyUi::on_actionsave_triggered()
{
    // emit buchungGeaendert();

    QString fileName = QFileDialog::getSaveFileName(this , tr("Speichern unter") , "" , tr("JSon-Dateien (*.json)"));

    json bookingArray = json::array();
    if(!fileName.isEmpty()){
        for (auto &booking : reiseburo->getBookings()) {
            json obj;
            shared_ptr<Customer>actuelCustomer = reiseburo->getCustomer(booking->getTravelId());
            obj["type"] = booking->getType();
            obj["id"] = booking->getId();
            obj["fromDate"] = booking->getFromDate();
            obj["toDate"] = booking->getToDate();
            obj["price"] = booking->getPrice();
            obj["travelId"] = static_cast<int>(booking->getTravelId());
            obj["customerId"] = static_cast<int>(actuelCustomer->getId());
            obj["customerFirstname"] = actuelCustomer->getFirstName();
            obj["customerLastname"] = actuelCustomer->getLastName();
            if(shared_ptr<FlightBooking>flight = dynamic_pointer_cast<FlightBooking>(booking)){
                obj["fromDest"] = flight->getFromDestination();
                obj["toDest"] = flight->getToDestination();
                obj["airline"] = flight->getAirline();
                obj["bookingClass"] = flight->getBookingClass();
                obj["fromDestLatitude"] = flight->getFromDestLatitude();
                obj["fromDestLongitude"] = flight->getFromDestLongitude();
                obj["toDestLatitude"] = flight->getToDestLatitude();
                obj["toDestLongitude"] = flight->getToDestLongitude();
            }
            else if(shared_ptr<HotelBooking>hotel = dynamic_pointer_cast<HotelBooking>(booking)){
                obj["hotel"] =hotel->getHotel();
                obj["town"] =hotel->getTown();
                obj["roomType"] = hotel->getRoomType();
                obj["hotelLatitude"] = hotel->getHotelLatitude();
                obj["hotelLongitude"] = hotel->getHotelLongitude();
            }
            else if(shared_ptr<Trainticket>train = dynamic_pointer_cast<Trainticket>(booking)){
                obj["fromStation"] = train->getFromDestination();
                obj["toStation"] = train->getToDestination();
                obj["departureTime"] = train->getUhrBeginn();
                obj["arrivalTime"] = train->getUhrEnde();
                obj["ticketType"] = train->getTicketType();
                obj["fromStationLatitude"] = train->getFromStationLatitude();
                obj["fromStationLongitude"] = train->getFromStationLongitude();
                obj["toStationLatitude"] = train->getToStationLatitude();
                obj["toStationLongitude"] = train->getToStationLongitude();

                json haltestellen = json::array();
                for (const auto& station : train->getConnectingStation()) {
                    json obj2;
                    obj2["latitude"] = station.getLatitude();
                    obj2["longitude"] = station.getLongitude();
                    obj2["stationName"] = station.getStationName();
                    haltestellen.push_back(obj2);
                }
                obj["connectingStation"] = haltestellen; // immer hinzufügen
            }
            else if(shared_ptr<RentalCarReservation>car = dynamic_pointer_cast<RentalCarReservation>(booking)){
                obj["pickupLocation"] = car->getPickupLocation();
                obj["returnLocation"] = car->getReturnLocation();
                obj["company"] = car->getCompany();
                obj["vehicleClass"] = car->getVehicleClass();
                obj["pickupLatitude"] = car->getPickupLatitude();
                obj["pickupLongitude"] = car->getPickupLongitude();
                obj["returnLatitude"] = car->getReturnLatitude();
                obj["returnLongitude"] = car->getReturnLongitude();
            }
            bookingArray.push_back(obj);
        }
        // Speichern in Datei
        std::ofstream outFile(fileName.toStdString());
        if (!outFile.is_open()) {
            QMessageBox::warning(this, tr("Fehler"), tr("Datei konnte nicht geöffnet werden!"));
            return;
        }
        outFile << bookingArray.dump(4);  // Schöner formatieren
        outFile.close();
        geaendert = false;
        ui->pushButton_Save->setEnabled(false);
    }
}

void TravelAgencyUi::updateCheckSetting(bool checkUeberschneidung, bool checkHotel, bool checkFehlHotel, bool checkMietwagen)
{
    this->checkUeberschneidung = checkUeberschneidung;
    this->checkUeberfluessigeHotel = checkHotel;
    this->checkFehlendeHotel = checkFehlHotel;
    this->checkMietwagen = checkMietwagen;
}


void TravelAgencyUi::on_action_bersicht_triggered()
{
    reiseburo->wertUebersicht();

    TravelAgencyDialog dialog(reiseburo, this);
    dialog.resize(900, 900);
    dialog.exec();

}

TravelAgencyDialog::TravelAgencyDialog(shared_ptr<travelAgency> reise, QWidget *parent)
    : QDialog(parent), reise(reise)
{
    QVBoxLayout* layout = new QVBoxLayout(this);

    customerListWidget = new QListWidget(this);
    layout->addWidget(customerListWidget);

    // Kunden aus reiseburo holen und anzeigen

    for(const auto&customer: reise->getAllCustomers()){
        QListWidgetItem *item  = new QListWidgetItem();
        item->setText(QString::fromStdString(to_string(customer->getId())) +"\t\t"+ QString::fromStdString(customer->getLastName())
                      +"\t\t"+ QString::fromStdString(customer->getFirstName()) +"\t\t"+ QString::fromStdString(to_string(customer->getWert()))
                      +"\t\t"+ QString::fromStdString(to_string(customer->getAnteil()))+"\t\t"+ QString::fromStdString(to_string(customer->getAnteilKum()))
                      +"\t\t"+ QString::fromStdString(customer->getKategorie()));

        customerListWidget->addItem(item);
    }
}

