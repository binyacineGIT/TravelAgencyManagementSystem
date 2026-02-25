#ifndef CHECKE_H
#define CHECKE_H

#include <QDialog>
#include "travelagency.h"
#include "customer.h"
#include "travel.h"

namespace Ui {
class Checke;
}

class Checke : public QDialog
{
    Q_OBJECT

public:
    explicit Checke(shared_ptr<travelAgency> t, QWidget *parent = nullptr);
    ~Checke();
    struct VertexData {
        int vertexNumber;
        std::string vertexName;
        int endTime;
    };

    void clearTable();
    bool checkTravelDisjunct( shared_ptr<Customer> customer);
    void checkNoMissingsHotels(std::shared_ptr<Travel>travel);
    void checkNoOverlappingHotels(std::shared_ptr<Travel>travel);
    void checkNoOverlappingRentalcar(std::shared_ptr<Travel>travel);
    bool operator()(QString& message, shared_ptr<Customer> customer,std::shared_ptr<Travel>travel , bool checkUeberschneidung,
                                       bool checkHotel , bool checkFehlHotel , bool checkMietwagen );


private:
    Ui::Checke *ui;

    int counter;
    std::shared_ptr<travelAgency>TravelAgency;

    std::vector<VertexData> toBeSorted;
};

#endif // CHECKE_H
