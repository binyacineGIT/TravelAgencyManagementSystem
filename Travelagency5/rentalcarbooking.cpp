#include "rentalcarbooking.h"

string RentalCarReservation::getPickupLocation() const
{
    return PickupLocation;
}

string RentalCarReservation::getReturnLocation() const
{
    return returnLocation;
}

string RentalCarReservation::getCompany() const
{
    return company;
}

string RentalCarReservation::getVehicleClass() const
{
    return vehicleClass;
}

void RentalCarReservation::setPickupLocation(const string &newPickupLocation)
{
    PickupLocation = newPickupLocation;
}

void RentalCarReservation::setReturnLocation(const string &newReturnLocation)
{
    returnLocation = newReturnLocation;
}

void RentalCarReservation::setCompany(const string &newCompany)
{
    company = newCompany;
}

void RentalCarReservation::setVehicleClass(const string &newVehicleClass)
{
    vehicleClass = newVehicleClass;
}

double RentalCarReservation::getPickupLatitude() const
{
    return pickupLatitude;
}

double RentalCarReservation::getPickupLongitude() const
{
    return pickupLongitude;
}

double RentalCarReservation::getReturnLongitude() const
{
    return returnLongitude;
}

double RentalCarReservation::getReturnLatitude() const
{
    return returnLatitude;
}

RentalCarReservation::RentalCarReservation() {}

RentalCarReservation::RentalCarReservation(string ty, string id, double p, string fd, string td, string pl, string rl, string c, string v, long travelId
                                           , double PickupLatitude , double PickupLongitude, double ReturnLatitude , double ReturnLongitude, string p1, string p2){
    this->type = ty;
    this->id = id;
    this->price = p;
    this->fromDate= fd;
    this->toDate = td;
    this->PickupLocation = pl;
    this->returnLocation = rl;
    this->company = c;
    this->vehicleClass = v;
    this->travelId = travelId;
    this->pickupLatitude = PickupLatitude;
    this->pickupLongitude = PickupLongitude;
    this->returnLatitude = ReturnLatitude;
    this->returnLongitude = ReturnLongitude;
    this->predecessor1 =p1;
    this->predecessor2 = p2;
}

QString RentalCarReservation::showDetails()
{
    return QString("Mietwagenreservierung  %1 mit %2, . Abholung am %3 , in %4 ,Rueckgabe am  %5 ,in %6 , . Preis: %7 , Euro. \n")
    .arg(QString::fromStdString(id))
        .arg(QString::fromStdString(company))
        .arg(QString::fromStdString(fromDate))
        .arg(QString::fromStdString(PickupLocation))
        .arg(QString::fromStdString(toDate))
        .arg(QString::fromStdString(returnLocation))
        .arg(QString::fromStdString(to_string(price)));
}

