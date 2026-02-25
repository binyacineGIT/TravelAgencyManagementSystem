#ifndef TRAINTICKET_H
#define TRAINTICKET_H
#include "booking.h"
#include "station.h"
class Trainticket : public Booking
{
private:
    string fromDestination ;
    string toDestination;
    string UhrBeginn;
    string UhrEnde;
    vector<station>connectingStation;
    string ticketType;
    double fromStationLatitude;
    double fromStationLongitude;
    double toStationLatitude;
    double toStationLongitude;
public:
    Trainticket();
    Trainticket(string ty,string id, double p , string f ,string t, string fd, string td , string ub , string ue , vector<station>station , string tt ,
                long traId,double FromStationLatitude,double FromStationLongitude,double ToStationLatitude, double ToStationLongitude,
                string p1 , string p2);
    void showStation();
    QString showDetails() override;

    string getFromDestination() const;
    string getToDestination() const;
    string getUhrBeginn() const;
    string getUhrEnde() const;
    vector<station> getConnectingStation() const;
    string getTicketType() const;
    void setFromDestination(const string &newFromDestination);
    void setToDestination(const string &newToDestination);
    void setUhrBeginn(const string &newUhrBeginn);
    void setUhrEnde(const string &newUhrEnde);
    void setTicketType(const string &newTicketType);
    void setConnectingStation(const vector<station> &newConnectingStation);
    double getFromStationLatitude() const;
    double getFromStationLongitude() const;
    double getToStationLatitude() const;
    double getToStationLongitude() const;
};

#endif // TRAINTICKET_H
