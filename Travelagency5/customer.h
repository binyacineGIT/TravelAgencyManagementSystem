#ifndef CUSTOMER_H
#define CUSTOMER_H
#include "travel.h"
#include <memory>

class Customer
{
private:
    long id;
    string lastName;
    string firstName;
    double wert = 0;
    double anteil , anteilKum;
    string kategorie;
    vector<std::shared_ptr<Travel>>travelList;
public:
    Customer();
    Customer(long i , string l , string f);
    void addTravel(std::shared_ptr<Travel>travel);
    int anzahlReisenAnzeigen();
    bool reiseSchonVorhanden(long id);


    string getFirstName() const;
    string getLastName() const;
    long getId() const;
    vector<std::shared_ptr<Travel>> getTravelList() const;
    void setTravelList(const vector<std::shared_ptr<Travel>> &newTravelList);
    double getAnteil() const;
    void setAnteil(double newAnteil);
    double getAnteilKum() const;
    void setAnteilKum(double newAnteilKum);
    string getKategorie() const;
    void setKategorie(const string &newKategorie);
    double getWert() const;
    void setWert(double newWert);
};

#endif // CUSTOMER_H
