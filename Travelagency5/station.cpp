#include "station.h"

double station::getLatitude() const
{
    return latitude;
}

double station::getLongitude() const
{
    return longitude;
}

std::string station::getStationName() const
{
    return stationName;
}

station::station() {}

station::station(double la, double lo, std::string st)
{
    this->latitude = la;
    this->longitude = lo;
    this->stationName = st;
}
