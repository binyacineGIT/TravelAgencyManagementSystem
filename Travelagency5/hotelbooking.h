#ifndef HOTELBOOKING_H
#define HOTELBOOKING_H
#include "booking.h"

class HotelBooking : public Booking
{
private:
    string hotel;
    string town;
    string roomType;
    double hotelLatitude;
    double hotelLongitude;
public:
    HotelBooking();
    HotelBooking(string ty ,string id , double p , string f , string t , string h, string to, string r , long travelId ,
                 double HotelLatitude , double HotelLongitude , string p1 , string p2);
    QString showDetails() override;

    string getHotel() const;
    string getTown() const;
    string getRoomType() const;
    void setHotel(const string &newHotel);
    void setTown(const string &newTown);
    void setRoomType(const string &newRoomType);
    double getHotelLongitude() const;
    double getHotelLatitude() const;
};

#endif // HOTELBOOKING_H
