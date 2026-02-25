#include "airport.h"

std::string Airport::getName() const
{
    return name;
}

std::string Airport::getIso_country() const
{
    return iso_country;
}

std::string Airport::getMunicipality() const
{
    return municipality;
}

std::string Airport::getIata_code() const
{
    return iata_code;
}

Airport::Airport(std::string n, std::string i, std::string m, std::string iata) {
    this->name = n;
    this->iso_country = i;
    this->municipality = m;
    this->iata_code = iata;
}
