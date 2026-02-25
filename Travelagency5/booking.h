#ifndef BOOKING_H
#define BOOKING_H
#include <QString>
using namespace std;


class Booking
{
protected:
    string type;
    string id;
    double price;
    string fromDate;
    string toDate;
    long travelId;
    string predecessor1;
    string predecessor2;
public:
    Booking();
    virtual QString showDetails() = 0;
    virtual  ~Booking();;
    string getId() const;
    double getPrice() const;
    string getFromDate() const;
    string getToDate() const;
    string getType() const;
    void setId(const string &newId);
    void setFromDate(const string &newFromDate);
    void setToDate(const string &newToDate);
    void setPrice(double newPrice);
    long getTravelId() const;
    void setTravelId(long newTravelId);
    string getPredecessor2() const;
    void setPredecessor2(const string &newPredecessor2);
    string getPredecessor1() const;
    void setPredecessor1(const string &newPredecessor1);
};

#endif // BOOKING_H
