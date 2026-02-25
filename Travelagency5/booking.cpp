#include "booking.h"

string Booking::getPredecessor2() const
{
    return predecessor2;
}

void Booking::setPredecessor2(const string &newPredecessor2)
{
    predecessor2 = newPredecessor2;
}

string Booking::getPredecessor1() const
{
    return predecessor1;
}

void Booking::setPredecessor1(const string &newPredecessor1)
{
    predecessor1 = newPredecessor1;
}

Booking::Booking() {}

string Booking::getId() const
{
    return id;
}

double Booking::getPrice() const
{
    return price;
}

string Booking::getFromDate() const
{
    return fromDate;
}

string Booking::getToDate() const
{
    return toDate;
}

string Booking::getType() const
{
    return type;
}

void Booking::setId(const string &newId)
{
    id = newId;
}

void Booking::setFromDate(const string &newFromDate)
{
    fromDate = newFromDate;
}

void Booking::setToDate(const string &newToDate)
{
    toDate = newToDate;
}

void Booking::setPrice(double newPrice)
{
    price = newPrice;
}

long Booking::getTravelId() const
{
    return travelId;
}

void Booking::setTravelId(long newTravelId)
{
    travelId = newTravelId;
}

Booking::~Booking() {
    //delete this;
}
