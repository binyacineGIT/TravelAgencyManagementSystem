#ifndef RENTALCARRESERVATION_H
#define RENTALCARRESERVATION_H
#include "booking.h"


class RentalCarReservation : public Booking
{
private:
    string PickupLocation;
    string returnLocation;
    string company;
    string vehicleClass;
    double pickupLatitude;
    double pickupLongitude;
    double returnLatitude;
    double returnLongitude;
public:
    RentalCarReservation();
    RentalCarReservation(string ty,string id , double p , string fd, string td , string pl , string rl , string c , string v , long travelId,
                          double PickupLatitude , double PickupLongitude,double ReturnLatitude ,double ReturnLongitude,
                          string p1 , string p2);
    QString showDetails() override;

    string getPickupLocation() const;
    string getReturnLocation() const;
    string getCompany() const;
    string getVehicleClass() const;
    void setPickupLocation(const string &newPickupLocation);
    void setReturnLocation(const string &newReturnLocation);
    void setCompany(const string &newCompany);
    void setVehicleClass(const string &newVehicleClass);
    double getPickupLatitude() const;
    double getPickupLongitude() const;
    double getReturnLongitude() const;
    double getReturnLatitude() const;
};

#endif // RENTALCARRESERVATION_H
