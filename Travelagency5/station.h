#ifndef STATION_H
#define STATION_H

#include <string>
class station
{
private:
    double latitude;
    double longitude;
    std::string stationName;
public:
    station();
    station(double la, double lo, std::string st);
    double getLatitude() const;
    double getLongitude() const;
    std::string getStationName() const;
};

#endif // STATION_H
