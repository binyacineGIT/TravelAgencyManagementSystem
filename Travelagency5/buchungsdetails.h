#ifndef BUCHUNGSDETAILS_H
#define BUCHUNGSDETAILS_H
#include "booking.h"
#include <QDialog>
#include<memory>

namespace Ui {
class buchungsDetails;
}

class buchungsDetails : public QDialog
{
    Q_OBJECT

public:
    explicit buchungsDetails(QWidget *parent = nullptr);
    ~buchungsDetails();

    vector<shared_ptr<Booking>> getBuchugenVerweis() const;
    void setBuchugenVerweis(const vector<shared_ptr<Booking>> &newBuchugenVerweis);
    shared_ptr<Booking> getOneBooking(unsigned int row) const;

    Ui::buchungsDetails *getUi() const;
private:
    Ui::buchungsDetails *ui;
    vector<shared_ptr<Booking>>BuchugenVerweis;
};

#endif // BUCHUNGSDETAILS_H
