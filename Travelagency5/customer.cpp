#include "customer.h"

string Customer::getFirstName() const
{
    return firstName;
}

string Customer::getLastName() const
{
    return lastName;
}

long Customer::getId() const
{
    return id;
}

vector<shared_ptr<Travel>> Customer::getTravelList() const
{
    return travelList;
}

void Customer::setTravelList(const vector<shared_ptr<Travel>> &newTravelList)
{
    travelList = newTravelList;
}

double Customer::getAnteil() const
{
    return anteil;
}

void Customer::setAnteil(double newAnteil)
{
    anteil = newAnteil;
}

double Customer::getAnteilKum() const
{
    return anteilKum;
}

void Customer::setAnteilKum(double newAnteilKum)
{
    anteilKum = newAnteilKum;
}

string Customer::getKategorie() const
{
    return kategorie;
}

void Customer::setKategorie(const string &newKategorie)
{
    kategorie = newKategorie;
}

double Customer::getWert() const
{
    return wert;
}

void Customer::setWert(double newWert)
{
    wert = newWert;
}

Customer::Customer() {}

Customer::Customer(long i, string l, string f)
{
    this->id = i;
    this->lastName = l;
    this->firstName = f;

}

void Customer::addTravel(std::shared_ptr<Travel> travel)
{
    travelList.push_back(travel);
}

int Customer::anzahlReisenAnzeigen()
{
    return travelList.size();
}

bool Customer::reiseSchonVorhanden(long id)
{
    auto it = std::find_if(travelList.begin(), travelList.end(), [id] (shared_ptr<Travel>t){
        return t->getId() == id;
    });

    if(it != travelList.end()){
        return true;
    }else{
        return false;
    }
}
