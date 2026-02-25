#include "checke.h"
#include "flightbooking.h"
#include "ui_checke.h"
#include "customer.h"
#include "hotelbooking.h"
#include "qdatetime.h"
#include "rentalcarbooking.h"
#include "travel.h"
#include "booking.h"
#include <QIcon>




Checke::Checke(shared_ptr<travelAgency> t,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Checke)
    ,counter(0)
    ,TravelAgency(t)
{
    resize(250,600);
    ui->setupUi(this);
    ui->tableWidget->setColumnCount(2);
    ui->tableWidget->horizontalHeader()->hide();
    ui->tableWidget->verticalHeader()->hide();

    ui->tableWidget->insertRow(0);
    ui->tableWidget->setColumnWidth(0 , 12);
    ui->tableWidget->setColumnWidth(1 , 120);

    // ui->tableWidget->setItem(0 , 0 , new QTableWidgetItem("FehlerTyp"));
    // ui->tableWidget->setItem(0 , 1, new QTableWidgetItem("Beschreibung"));
    ui->tableWidget->horizontalHeader()->show();
    ui->tableWidget->setHorizontalHeaderLabels(QStringList() << "FehlerTyp" << "Beschreibung");
}

Checke::~Checke()
{
    delete ui;
}

void Checke::clearTable()
{

    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(1);
    ui->tableWidget->setHorizontalHeaderLabels(QStringList() << "FehlerTyp" << "Beschreibung");

    ui->tableWidget->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Interactive);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    ui->tableWidget->setColumnWidth(0, ui->tableWidget->viewport()->width() / 12);

    counter = 0;

}


bool Checke::checkTravelDisjunct(shared_ptr<Customer> customer)
{
    QIcon iconUebrschneidung("/Users/yassincheikh/Downloads/collision.jpeg");
    struct ReiseZeitraum{
        long travelId;
        QDate start;
        QDate end;
    };

    QString message  =QString::fromStdString("");

    vector<shared_ptr<Travel>>TravelList = customer->getTravelList();

    vector<ReiseZeitraum>reiseZeitraueme;

    //frühste und späteste Buchung jeder Reisen
    for(const auto &travel:TravelList){
        QDate fruehste = QDate::fromString("99991231" , "yyyyMMdd");
        QDate spaeteste = QDate::fromString("00000101" , "yyyyMMdd");

        for(const auto &booking:travel->getTravelBookings()){
            QDate from = QDate::fromString(QString::fromStdString(booking->getFromDate()) ,"yyyyMMdd");
            QDate to = QDate::fromString(QString::fromStdString(booking->getToDate()) ,"yyyyMMdd");

            if(!from.isValid()|| !to.isValid()) continue;

            if(from<fruehste) fruehste=from;
            if(to>spaeteste) spaeteste = to;
        }

        reiseZeitraueme.push_back({travel->getId() , fruehste, spaeteste});
    }

    //Prüfen , ob es Überschneidung gibt

    for(unsigned int i= 0; i<reiseZeitraueme.size();i++){
        for(unsigned int j = i+1;j<reiseZeitraueme.size();j++){
            const auto &a = reiseZeitraueme[i];
            const auto &b = reiseZeitraueme[j];

            if(a.start < b.end && b.start < a.end){
                message = "Es gibt eine Ueberschneidung beim Kunden "+ QString::fromStdString(customer->getFirstName())+
                          QString::fromStdString(customer->getLastName()) +"(" +QString::fromStdString(to_string(customer->getId()))+") "+
                          "\n Reise "+QString::number(a.travelId)+" mit Reise "+QString::number(b.travelId)+"\n";

                //QMessageBox::critical(nullptr, "Fehler ", message );
                //return true;

                QTableWidgetItem* item = new QTableWidgetItem();
                item->setIcon(iconUebrschneidung);

                ui->tableWidget->insertRow(counter);
                ui->tableWidget->setItem(counter , 0 , item);
                ui->tableWidget->setItem(counter++ , 1, new QTableWidgetItem(message));
                return true;
            }

        }
    }
    if(!message.isEmpty()){

    }

    //QMessageBox::information(nullptr , "information" , "Keine Ueberschneidung vorhanden");
    return false;
}

void Checke::checkNoMissingsHotels(std::shared_ptr<Travel> travel)
{
    toBeSorted.clear();


    QIcon iconNoHotel("/Users/yassincheikh/Downloads/no_Hotel.jpeg");
    QString message  =QString::fromStdString("");

    int size = travel->getTravelBookings().size();

    // Fills the graph associated with this travel
    travel->GraphFüllen(travel);

    // Perform DFS to get finish times
    DepthFirstSearch(*travel->getTravelGraph());

    for (int i = 1; i <= size; i++) {
        VertexData vertexData;
        vertexData.vertexNumber = i;
        vertexData.vertexName = travel->getTravelGraph()->getVertexValue(i)->getId();
        vertexData.endTime = travel->getTravelGraph()->getEnd(i);
        toBeSorted.push_back(vertexData);
    }

    // Sort descending by end time (topological order)
    std::sort(toBeSorted.begin(), toBeSorted.end(), [](const VertexData &a, const VertexData &b) {
        return a.endTime > b.endTime;
    });


    // Check for missing hotel bookings between flight and next hotel
    for (unsigned int i = 0; i < toBeSorted.size(); i++) {
        auto currentBooking = TravelAgency->findBooking(toBeSorted[i].vertexName);
       //auto flight = std::dynamic_pointer_cast<FlightBooking>(currentBooking);

        //if (!flight) continue;

        for (unsigned int j = i + 1; j < toBeSorted.size(); j++) {
            auto nextBooking = TravelAgency->findBooking(toBeSorted[j].vertexName);
            // auto hotel = std::dynamic_pointer_cast<HotelBooking>(nextBooking);

            // if (!hotel) continue;

            if (nextBooking->getFromDate() < currentBooking->getToDate()) {
                string von = nextBooking->getFromDate();
                string bis = currentBooking->getToDate();
                message = QString::fromStdString( "Fuer Kunde " + std::to_string(travel->getCustomerId()) +
                                                 " und Reise " + std::to_string(travel->getId()) +
                                                 " fehlt eine HotelBuchung zwischen dem " + bis.substr(6,2)+"."+bis.substr(4,2)+"."
                                                 +bis.substr(0,4) + " und dem " + von.substr(6,2)+"."+von.substr(4,2)+"." +bis.substr(0,4)+
                                                 ". Beteiligte Buchungen: " + currentBooking->getId() + " " + nextBooking->getId());


                QTableWidgetItem* item = new QTableWidgetItem();
                item->setIcon(iconNoHotel);

                ui->tableWidget->insertRow(counter);
                ui->tableWidget->setItem(counter , 0 , item);
                ui->tableWidget->setItem(counter++ , 1, new QTableWidgetItem(message));
                return;
            }
        }
    }

    if(!message.isEmpty()){

    }

}

void Checke::checkNoOverlappingHotels(std::shared_ptr<Travel> travel)
{
    toBeSorted.clear();

    QIcon iconhotel("/Users/yassincheikh/Downloads/hotel.jpeg");

    int size = travel->getTravelBookings().size();

    // Fills the graph associated with this travel
    travel->GraphFüllen(travel);

    // Perform DFS to get finish times
    DepthFirstSearch(*travel->getTravelGraph());

    for (int i = 1; i <= size; i++) {
        VertexData vertexData;
        vertexData.vertexNumber = i;
        vertexData.vertexName = travel->getTravelGraph()->getVertexValue(i)->getId();
        vertexData.endTime = travel->getTravelGraph()->getEnd(i);
        toBeSorted.push_back(vertexData);
    }

    // Sort descending by end time (topological order)
    std::sort(toBeSorted.begin(), toBeSorted.end(), [](const VertexData &a, const VertexData &b) {
        return a.endTime > b.endTime;
    });

    QString message  =QString::fromStdString("");

    for(unsigned int i = 0; i< toBeSorted.size();i++){
        if(auto hotel1 = TravelAgency->findBooking(toBeSorted[i].vertexName)){

            for(unsigned int j = i+1; j<toBeSorted.size();j++){
                if(auto hotel2 = TravelAgency->findBooking(toBeSorted[j].vertexName)){
                    string hotel1von = hotel1->getFromDate();
                    string hotel2bis = hotel2->getToDate();
                    if(hotel1->getFromDate()<hotel2->getToDate() && hotel2->getFromDate()<hotel1->getToDate()){
                        message = QString::fromStdString("HotelBuchung fuer Kunde "+to_string(travel->getCustomerId())+ " und Reise "+to_string(travel->getId())+
                                                         " ueberlappt sich mit benachbarter Buchung vom "+ hotel1von.substr(6,2)+"."+hotel1von.substr(4,2)+"." +hotel1von.substr(0,4)+" bis zum "+
                                                          hotel2bis.substr(6,2)+"."+hotel2bis.substr(4,2)+"." +hotel2bis.substr(0,4)+" . Beteigligte Buchungen: "+hotel1->getId()+hotel2->getId());

                        QTableWidgetItem* item = new QTableWidgetItem();
                        item->setIcon(iconhotel);
                        ui->tableWidget->insertRow(counter);
                        ui->tableWidget->setItem(counter , 0 , item);
                        ui->tableWidget->setItem(counter++ , 1, new QTableWidgetItem(message));

                        return;
                    }
                }
            }

        }

    }

}

void Checke::checkNoOverlappingRentalcar( std::shared_ptr<Travel> travel)
{
    toBeSorted.clear();

    QString message  =QString::fromStdString("");
    QIcon iconAuto("/Users/yassincheikh/Downloads/auto.jpeg");

    int size = travel->getTravelBookings().size();

    // Fills the graph associated with this travel
    travel->GraphFüllen(travel);

    // Perform DFS to get finish times
    DepthFirstSearch(*travel->getTravelGraph());

    for (int i = 1; i <= size; i++) {
        VertexData vertexData;
        vertexData.vertexNumber = i;
        vertexData.vertexName = travel->getTravelGraph()->getVertexValue(i)->getId();
        vertexData.endTime = travel->getTravelGraph()->getEnd(i);
        toBeSorted.push_back(vertexData);
    }

    // Sort descending by end time (topological order)
    std::sort(toBeSorted.begin(), toBeSorted.end(), [](const VertexData &a, const VertexData &b) {
        return a.endTime > b.endTime;
    });


    for(unsigned int i = 0; i< toBeSorted.size();i++){
        if(auto car1 = TravelAgency->findBooking(toBeSorted[i].vertexName)){

            for(unsigned int j = i+1; j<toBeSorted.size();j++){
                if(auto car2 = TravelAgency->findBooking(toBeSorted[j].vertexName)){
                    string car1von = car1->getFromDate();
                    string car2bis = car2->getToDate();

                    if(car1->getFromDate()<car2->getToDate() && car2->getFromDate()<car1->getToDate()){
                        message = QString::fromStdString("Mietwagenreservierung fuer Kunde "+to_string(travel->getCustomerId())+ " und Reise "+to_string(travel->getId())+
                                                         " ueberlappt sich mit benachbarter Buchung vom "+car1von.substr(6,2)+"."+car1von.substr(4,2)+"." +car1von.substr(0,4)+" bis zum "+
                                                         car2bis.substr(6,2)+"."+car2bis.substr(4,2)+"." +car2bis.substr(0,4)+" . Beteigligte Buchungen: "+car1->getId()+car1->getId());

                        QTableWidgetItem* item = new QTableWidgetItem();
                        item->setIcon(iconAuto);

                        ui->tableWidget->insertRow(counter);
                        ui->tableWidget->setItem(counter , 0 , item);
                        ui->tableWidget->setItem(counter++ , 1, new QTableWidgetItem(message));

                        return;
                    }
                }
            }

        }
    }
}




bool Checke::operator()(QString &message, shared_ptr<Customer> customer, std::shared_ptr<Travel> travel,
                        bool checkUeberschneidung,bool checkHotel , bool checkFehlHotel , bool checkMietwagen)
{
    if(checkUeberschneidung){
        checkTravelDisjunct( customer);
    }
    if( checkFehlHotel){
        checkNoMissingsHotels(travel);
    }

    if(checkHotel){
        checkNoOverlappingHotels(travel);
    }

    if(checkMietwagen){
        checkNoOverlappingRentalcar(travel);
    }

    return false;
}
