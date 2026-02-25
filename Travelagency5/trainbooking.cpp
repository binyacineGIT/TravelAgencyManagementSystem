#include "trainbooking.h"
#include <iostream>

string Trainticket::getFromDestination() const
{
    return fromDestination;
}

string Trainticket::getToDestination() const
{
    return toDestination;
}

string Trainticket::getUhrBeginn() const
{
    return UhrBeginn;
}

string Trainticket::getUhrEnde() const
{
    return UhrEnde;
}

vector<station> Trainticket::getConnectingStation() const
{
    return connectingStation;
}



string Trainticket::getTicketType() const
{
    return ticketType;
}

void Trainticket::setFromDestination(const string &newFromDestination)
{
    fromDestination = newFromDestination;
}

void Trainticket::setToDestination(const string &newToDestination)
{
    toDestination = newToDestination;
}

void Trainticket::setUhrBeginn(const string &newUhrBeginn)
{
    UhrBeginn = newUhrBeginn;
}

void Trainticket::setUhrEnde(const string &newUhrEnde)
{
    UhrEnde = newUhrEnde;
}

void Trainticket::setTicketType(const string &newTicketType)
{
    ticketType = newTicketType;
}

void Trainticket::setConnectingStation(const vector<station> &newConnectingStation)
{
    connectingStation = newConnectingStation;
}

double Trainticket::getFromStationLatitude() const
{
    return fromStationLatitude;
}

double Trainticket::getFromStationLongitude() const
{
    return fromStationLongitude;
}

double Trainticket::getToStationLatitude() const
{
    return toStationLatitude;
}

double Trainticket::getToStationLongitude() const
{
    return toStationLongitude;
}

Trainticket::Trainticket() {}
Trainticket::Trainticket(string ty, string id, double p , string f, string t, string fd, string td , string ub , string ue, vector<station> station , string tt
                         , long traId, double FromStationLatitude, double FromStationLongitude, double ToStationLatitude, double ToStationLongitude, string p1, string p2) {
    this->type = ty;
    this->id = id;
    this->price = p;
    this->fromDate = f;
    this->toDate = t;
    this->fromDestination = fd;
    this->toDestination = td;
    this->UhrBeginn = ub;
    this->UhrEnde = ue;
    this->connectingStation = station;
    this->ticketType = tt;
    this->travelId = traId;
    this->fromStationLatitude = FromStationLatitude;
    this->fromStationLongitude = FromStationLongitude;
    this->toStationLatitude = ToStationLatitude;
    this->toStationLongitude = ToStationLongitude;
    this->predecessor1 =p1;
    this->predecessor2 = p2;
}


void Trainticket::showStation()
{
    for(unsigned int i= 0; i<connectingStation.size();i++){
        cout << connectingStation[i].getStationName()<<" , "<<connectingStation[i].getLatitude()<<" , "<<connectingStation[i].getLongitude()<<"\n";
    }
}

QString Trainticket::showDetails()
{
    QString Haltestellen;
    for (auto& halte : connectingStation) {
        Haltestellen += QString::fromStdString(halte.getStationName()) + ", " + QString::fromStdString(to_string(halte.getLatitude()))
            + QString::fromStdString(to_string(halte.getLongitude()))+"\n";
    }

    if (!Haltestellen.isEmpty())
        Haltestellen.chop(2); // Entfernt letztes ", "

    return QString("Zugticket id %1 von %2, Hbf nach %3 , hbf am %4 , von %5 , bis %6 , Haltestellen: [%7] ,. Preis: %8 , Euro. \n")
        .arg(QString::fromStdString(id))
        .arg(QString::fromStdString(fromDestination))
        .arg(QString::fromStdString(toDestination))
        .arg(QString::fromStdString(fromDate))
        .arg(QString::fromStdString(UhrBeginn))
        .arg(QString::fromStdString(UhrEnde))
        .arg(Haltestellen)
        .arg(QString::fromStdString(to_string(price)));
}


