#include "buchungsdetails.h"
#include "ui_buchungsdetails.h"

buchungsDetails::buchungsDetails(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::buchungsDetails)
{
    ui->setupUi(this);
}

buchungsDetails::~buchungsDetails()
{
    delete ui;
}

vector<shared_ptr<Booking>> buchungsDetails::getBuchugenVerweis() const
{
    return BuchugenVerweis;
}

void buchungsDetails::setBuchugenVerweis(const vector<shared_ptr<Booking>> &newBuchugenVerweis)
{
    BuchugenVerweis = newBuchugenVerweis;
}

shared_ptr<Booking> buchungsDetails::getOneBooking(unsigned int row) const
{
    if(row>=0 && row<BuchugenVerweis.size()){
        return BuchugenVerweis.at(row);
    }
    return nullptr;
}

Ui::buchungsDetails *buchungsDetails::getUi() const
{
    return ui;
}

