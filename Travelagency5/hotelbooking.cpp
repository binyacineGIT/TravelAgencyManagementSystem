#include "hotelbooking.h"

string HotelBooking::getHotel() const
{
    return hotel;
}

string HotelBooking::getTown() const
{
    return town;
}

string HotelBooking::getRoomType() const
{
    return roomType;
}

void HotelBooking::setHotel(const string &newHotel)
{
    hotel = newHotel;
}

void HotelBooking::setTown(const string &newTown)
{
    town = newTown;
}

void HotelBooking::setRoomType(const string &newRoomType)
{
    roomType = newRoomType;
}

double HotelBooking::getHotelLatitude() const
{
    return hotelLatitude;
}

double HotelBooking::getHotelLongitude() const
{
    return hotelLongitude;
}

HotelBooking::HotelBooking() {}

HotelBooking::HotelBooking(string ty, string id, double p, string f, string t, string h, string to, string r, long travelId
                           , double HotelLatitude , double HotelLongitude, string p1, string p2){
    this->type = ty;
    this->id = id;
    this->price = p;
    this->fromDate = f;
    this->toDate = t;
    this->hotel = h;
    this->town = to;
    this->roomType = r;
    this->travelId = travelId;
    this->hotelLatitude= HotelLatitude;
    this->hotelLongitude = HotelLongitude;
    this->predecessor1 =p1;
    this->predecessor2 = p2;
}

QString HotelBooking::showDetails()
{
    //cout<<"Hotelreservierung im "<<hotel<<" in "<<town<<" vom "<<fromDate<<" bis "<<toDate<<" . Preis: "<<price<<" Euro"<<endl;
    return QString("Hotelreservierung %1  im %2, in %3 , vom %4 , bis %5. Preis: %6 , Euro. \n")
        .arg(QString::fromStdString(id))
        .arg(QString::fromStdString(hotel))
        .arg(QString::fromStdString(town))
        .arg(QString::fromStdString(fromDate))
        .arg(QString::fromStdString(toDate))
        .arg(QString::fromStdString(to_string(price)));
}

