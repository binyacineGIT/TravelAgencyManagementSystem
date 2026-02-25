#ifndef FLIGHTBOOKING_H
#define FLIGHTBOOKING_H

#include "booking.h"

class FlightBooking : public Booking
{
private:
    string fromDestination;
    string toDestination;
    string airline;
    string bookingClass;
    double fromDestLatitude;
    double fromDestLongitude;
    double toDestLatitude;
    double toDestLongitude;
public:
    FlightBooking();
    FlightBooking(string ty, string id , double p , string f, string t, string fd , string td , string air , string b , long travelId,
                  double FromDestLatitude, double FromDestLongitude, double ToDestLatitude, double ToDestLongitude,
                  string p1 , string p2);
    QString showDetails() override;

    string getFromDestination() const;
    string getToDestination() const;
    string getAirline() const;
    string getBookingClass() const;
    void setFromDestination(const string &newFromDestination);
    void setAirline(const string &newAirline);
    void setToDestination(const string &newToDestination);
    void setBookingClass(const string &newBookingClass);
    double getFromDestLatitude() const;
    double getFromDestLongitude() const;
    double getToDestLatitude() const;
    double getToDestLongitude() const;
};

#endif // FLIGHTBOOKING_H
