#include "flightbooking.h"

string FlightBooking::getFromDestination() const
{
    return fromDestination;
}

string FlightBooking::getToDestination() const
{
    return toDestination;
}

string FlightBooking::getAirline() const
{
    return airline;
}

string FlightBooking::getBookingClass() const
{
    return bookingClass;
}

void FlightBooking::setFromDestination(const string &newFromDestination)
{
    fromDestination = newFromDestination;
}

void FlightBooking::setAirline(const string &newAirline)
{
    airline = newAirline;
}

void FlightBooking::setToDestination(const string &newToDestination)
{
    toDestination = newToDestination;
}

void FlightBooking::setBookingClass(const string &newBookingClass)
{
    bookingClass = newBookingClass;
}

double FlightBooking::getFromDestLatitude() const
{
    return fromDestLatitude;
}

double FlightBooking::getFromDestLongitude() const
{
    return fromDestLongitude;
}

double FlightBooking::getToDestLatitude() const
{
    return toDestLatitude;
}

double FlightBooking::getToDestLongitude() const
{
    return toDestLongitude;
}

FlightBooking::FlightBooking() {}

FlightBooking::FlightBooking(string ty, string id, double p, string f, string t, string fd, string td, string air, string b, long travelId
                             , double FromDestLatitude, double FromDestLongitude, double ToDestLatitude, double ToDestLongitude, string p1, string p2){
    this->type = ty;
    this->id = id;
    this->price = p;
    this->fromDate = f;
    this->toDate= t;
    this->fromDestination = fd;
    this->toDestination = td;
    this->airline = air;
    this->bookingClass = b;
    this->travelId = travelId;
    this->fromDestLatitude = FromDestLatitude;
    this->fromDestLongitude = FromDestLongitude;
    this->toDestLatitude = ToDestLatitude;
    this->toDestLongitude = ToDestLongitude;
    this->predecessor1 =p1;
    this->predecessor2 = p2;
}

QString FlightBooking::showDetails()
{
    return QString("Flugbuchung %1 : BookingClass %2 , von  %3, nach %4 , mit %5 , am %6 ,. Preis: %7 , Euro. \n")
    .arg(QString::fromStdString(id))
        .arg(QString::fromStdString(fromDestination))
        .arg(QString::fromStdString(bookingClass))
        .arg(QString::fromStdString(toDestination))
        .arg(QString::fromStdString(airline))
        .arg(QString::fromStdString(fromDate))
        .arg(QString::fromStdString(to_string(price)));

}


