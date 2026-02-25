#ifndef TRAVELAGENCY_H
#define TRAVELAGENCY_H
#include "booking.h"
#include "customer.h"
#include"travel.h"
#include "station.h"
#include <map>
#include "airport.h"

class travelAgency
{
public:
    travelAgency();
    void einLesen(QString fileName);
    bool AirportDatenEinlesen(QString fileName);
    vector<std::shared_ptr<Booking >> getBookings() const;
    void bookingleeren();
    std::shared_ptr<Booking > findBooking(string id);
    std::shared_ptr<Travel > findTravel(long id);
    std::shared_ptr<Customer > findCustomer(long id);
    int anzahlAllerKunden();
    int anzahlAllerreisen();
    int anzahlReisenEinerKunde(long id);
    int anzahlBuchungenEinerReise(long id);
    void sortBuchungenAufsteigend(vector<std::shared_ptr<Booking >>&aVectorWithBookings);
    void sortBuchungenAbsteigend(vector<std::shared_ptr<Booking >>&aVectorWithBookings);
    int GetWochentag(string tag , string monat, string jahr);
    std::shared_ptr<Customer > getCustomer(long id);

    int getAnzahlFlugbuchung() const;
    int getAnzahlHotelbuchung() const;
    int getAnzahlMietwagenbuchung() const;
    int getAnzahlZugbuchung() const;
    double getTotalpreisFlugbuchung() const;
    double getTotalpreisHotelbuchung() const;
    double getTotalpreisMietwagenbuchung() const;
    double getTotalpreisZugbuchung() const;

    int getLinectr() const;


    map<string, shared_ptr<Airport> > &getAirportDaten() ;

    vector<std::shared_ptr<Customer> > getAllCustomers() const;

    vector<std::shared_ptr<Travel> > getAllTravels() const;



    void wertUebersicht();
private:
    vector<std::shared_ptr<Booking >> Bookings;
    vector<std::shared_ptr<Customer >>AllCustomers;
    vector<std::shared_ptr<Travel >>AllTravels;
    map<string , shared_ptr<Airport>>AirportDaten;
    int anzahlFlugbuchung;
    int anzahlHotelbuchung;
    int anzahlMietwagenbuchung;
    int anzahlZugbuchung;
    double totalpreisFlugbuchung;
    double totalpreisHotelbuchung;
    double totalpreisMietwagenbuchung;
    double totalpreisZugbuchung;
    int linectr;
};

#endif // TRAVELAGENCY_H
