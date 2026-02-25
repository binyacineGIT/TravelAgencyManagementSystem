#ifndef AIRPORT_H
#define AIRPORT_H

#include <string>
class Airport
{
private:
    std::string name;
    std::string iso_country;
    std::string municipality;
    std::string iata_code;
public:
    Airport(std::string n , std::string i, std::string m, std::string iata);
    std::string getName() const;
    std::string getIso_country() const;
    std::string getMunicipality() const;
    std::string getIata_code() const;
};

#endif // AIRPORT_H
