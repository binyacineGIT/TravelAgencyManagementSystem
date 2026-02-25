#include "travelagency.h"
#include "rentalcarbooking.h"
#include "hotelbooking.h"
#include "flightbooking.h"
#include "trainbooking.h"
#include "datum.h"
#include "json.hpp"
#include <fstream>
#include <algorithm>

using namespace nlohmann;

travelAgency::travelAgency() {}


void travelAgency::einLesen(QString fileName)
{
    anzahlFlugbuchung= 0;
    anzahlHotelbuchung= 0;
    anzahlMietwagenbuchung= 0;
    anzahlZugbuchung= 0;
    totalpreisFlugbuchung= 0;
    totalpreisHotelbuchung= 0;
    totalpreisMietwagenbuchung= 0;
    totalpreisZugbuchung= 0;


    string id , fromDate , toDate , pickupLocation , returnLocation , company, hotel , town , fromDestination , toDestination;
    string uhrbeginn , UhrEnde ,airline , bookingClass, roomType, vehicleClass , ticketType , predecessor1, predecessor2;
    double price;
    string customerFirstName , customerLastName ;
    double plLa , plLo , rlLa , rlLo , fdLa , fdLo , tdLa , tdLo, hLa, hLo, fsLa , fsLo , tsLa, tsLo;
    double customerID=0 , travelId=0;
    double latitude, longitude;
    string StationName;
    vector<station>ALLeStation;
    std::shared_ptr<FlightBooking >bookingFlight ;
    shared_ptr<RentalCarReservation> bookingCar;
    shared_ptr<HotelBooking>bookingHotel;
    shared_ptr<Trainticket>bookingTrain;
    std::shared_ptr<Travel>travel;
    shared_ptr<Customer>customer;

    //ifstream inputFile;
    // inputFile.open(fileName.c_str(), ifstream::in);
    std::ifstream inputFile(fileName.toStdString());
    if (!inputFile.is_open()){
        throw std::invalid_argument("Datei konnte nicht geoeffnet werden");
    }

    json bookingdaten;
    inputFile >> bookingdaten;
    if (inputFile.peek() == std::ifstream::traits_type::eof()) {
        throw std::invalid_argument("Datei ist leer.");
    }

    linectr=1;

    for(auto &nummer:bookingdaten){

        string typ = nummer.at("type").get<string>();linectr++;

        if(typ =="Flight"){
            airline = nummer.at("airline").get<string>();linectr++;
            if(airline ==""){
                throw invalid_argument("Airline leer  in zeile " + to_string(linectr) +" \n");
            }
            bookingClass = nummer.at("bookingClass").get<string>();linectr++;
            if(bookingClass ==""){
                throw invalid_argument("bookingClass leer  in zeile " + to_string(linectr) +" \n");
            }
            customerFirstName = nummer.at("customerFirstName").get<string>();linectr++;
            if(customerFirstName ==""){
                throw invalid_argument("customerFirstName leer  in zeile " + to_string(linectr) +" \n");
            }
            customerID = nummer.at("customerId").get<long>();linectr++;
            if(!customerID){
                throw invalid_argument("customerID leer  in zeile " + to_string(linectr) +" \n");
            }
            customerLastName = nummer.at("customerLastName").get<string>();linectr++;
            if(customerLastName ==""){
                throw invalid_argument("customerLastName leer  in zeile " + to_string(linectr) +" \n");
            }
            fromDate = nummer.at("fromDate").get<string>();linectr++;
            if(fromDate ==""){
                throw invalid_argument( "fromDate leer in zeile " + to_string(linectr) +" \n");
            }
            fromDestination = nummer.at("fromDest").get<string>();linectr++;
            if(fromDestination =="")
                throw invalid_argument( "fromDestination ist leer in zeile" + to_string(linectr) +" \n");
            if(fromDestination.size()>3)
                throw invalid_argument("Falsches Flughafenkuerzel " + to_string(linectr) +" \n");

            fdLa = nummer.at("fromDestLatitude").get<double>();linectr++;
            if(to_string(fdLa) =="")
                throw invalid_argument( "fromDestinationLatitude ist leer in zeile" + to_string(linectr) +" \n");

            fdLo = nummer.at("fromDestLongitude").get<double>();linectr++;
            if(to_string(fdLo) =="")
                throw invalid_argument( "fromDestinationLongitude ist leer in zeile" + to_string(linectr) +" \n");

            id = nummer.at("id").get<string>();linectr++;
            if(id=="")
                throw invalid_argument( "id leer in zeile " + to_string(linectr) +" \n");

            if(nummer.contains("predecessor1")){
                predecessor1 = nummer["predecessor1"].get<string>();;linectr++;
                if(predecessor1=="")
                    throw invalid_argument( "predecessor1 leer in zeile " + to_string(linectr) +" \n");
            }
            else{
                predecessor1 = "";
            }

            if(nummer.contains("predecessor2")){
               predecessor2 = nummer["predecessor2"].get<string>();;linectr++;
                if(predecessor2=="")
                    throw invalid_argument( "predecessor2 leer in zeile " + to_string(linectr) +" \n");
            }
            else{
                predecessor2 = "";
            }

            if(!nummer.at("price").is_number())
                throw invalid_argument( " price  ist keine Nummer zeile " + to_string(linectr) +" \n");
            price = nummer.at("price").get<double>();linectr++;
            if(to_string(price) == "")
                throw invalid_argument(   " Price leer in zeile" + to_string(linectr) +" \n");

            toDate = nummer.at("toDate").get<string>();linectr++;
            if(toDate =="")
                throw invalid_argument( "toDate leer in zeile" + to_string(linectr) +" \n");

            toDestination= nummer.at("toDest").get<string>();linectr++;
            if(toDestination =="")
                throw invalid_argument( "toDestination ist leer in zeile" + to_string(linectr) +" \n");

            tdLa= nummer.at("toDestLatitude").get<double>();linectr++;
            if(to_string(tdLa) =="")
                throw invalid_argument( "toDestinationLatitude ist leer in zeile" + to_string(linectr) +" \n");

            tdLo= nummer.at("toDestLongitude").get<double>();linectr++;
            if(to_string(tdLo) =="")
                throw invalid_argument( "toDestinationLongitude ist leer in zeile" + to_string(linectr) +" \n");

            if(toDestination.size()>3)
                throw invalid_argument("Falsches Flughafenkuerzel " + to_string(linectr) +" \n");
            travelId = nummer.at("travelId").get<long>();linectr++;
            if(!travelId){
                throw invalid_argument("travelId leer  in zeile " + to_string(linectr) +" \n");
            }



            std::shared_ptr<Booking>booking = this->findBooking(id);
            if(booking == nullptr){
                bookingFlight = make_shared<FlightBooking> (typ ,id , price , fromDate, toDate, fromDestination , toDestination , airline , bookingClass
                                                           , travelId, fdLa , fdLo , tdLa, tdLo , predecessor1, predecessor2);
                Bookings.push_back(bookingFlight);
                totalpreisFlugbuchung += price;
                anzahlFlugbuchung++;
            }

            travel = this->findTravel(travelId);
            if(travel==nullptr){
                travel = make_shared<Travel>(travelId , customerID);
                AllTravels.push_back(travel);
            }
            if(!travel->bookingVorhanden(bookingFlight)){
                travel->addBookings(bookingFlight);
            }

            customer = this->findCustomer(customerID);
            if(customer==nullptr){
                customer = make_shared< Customer>(customerID, customerLastName, customerFirstName);
                AllCustomers.push_back(customer);
            }

            if(customer->reiseSchonVorhanden(travel->getId()) == false){
                customer->addTravel(travel);
            }
            linectr+=2;
        }else if(typ =="RentalCar"){
            company = nummer.at("company").get<string>();linectr++;
            if(company =="")
                throw invalid_argument("Company leer in zeile " + to_string(linectr) +" \n");
            customerFirstName = nummer.at("customerFirstName").get<string>();linectr++;
            if(customerFirstName ==""){
                throw invalid_argument("customerFirstName leer  in zeile " + to_string(linectr) +" \n");
            }
            customerID = nummer.at("customerId").get<long>();linectr++;
            if(!customerID){
                throw invalid_argument("customerID leer  in zeile " + to_string(linectr) +" \n");
            }
            customerLastName = nummer.at("customerLastName").get<string>();linectr++;
            if(customerLastName ==""){
                throw invalid_argument("customerLastName leer  in zeile " + to_string(linectr) +" \n");
            }
            fromDate = nummer.at("fromDate").get<string>();linectr++;
            if(fromDate =="")
                throw invalid_argument( "fromDate leer in zeile " + to_string(linectr) +" \n");

            id = nummer.at("id").get<string>();linectr++;
            if(id=="")
                throw invalid_argument( "id leer in zeile " + to_string(linectr) +" \n");

            plLa= nummer.at("pickupLatitude").get<double>();linectr++;
            if(to_string(plLa) =="")
                throw invalid_argument("pickupLatitude leer in zeile " + to_string(linectr) +" \n");

            pickupLocation = nummer.at("pickupLocation").get<string>();linectr++;
            if(pickupLocation =="")
                throw invalid_argument("Pickuplocation leer in zeile " + to_string(linectr) +" \n");

            plLo= nummer.at("pickupLongitude").get<double>();linectr++;
            if(to_string(plLo) =="")
                throw invalid_argument("pickupLongitude leer in zeile " + to_string(linectr) +" \n");


            if(nummer.contains("predecessor1")){
                predecessor1 = nummer["predecessor1"].get<string>();;linectr++;
                if(predecessor1=="")
                    throw invalid_argument( "predecessor1 leer in zeile " + to_string(linectr) +" \n");
            }
            else{
                predecessor1 = "";
            }

            if(nummer.contains("predecessor2")){
                predecessor2 = nummer["predecessor2"].get<string>();;linectr++;
                if(predecessor2=="")
                    throw invalid_argument( "predecessor2 leer in zeile " + to_string(linectr) +" \n");
            }
            else{
                predecessor2 = "";
            }

            if(!nummer.at("price").is_number())
                throw invalid_argument( " price  ist keine Nummer zeile " + to_string(linectr) +" \n");
            price = nummer.at("price").get<double>();linectr++;
            if(to_string(price) == "")
                throw invalid_argument(   " Price leer in zeile" + to_string(linectr) +" \n");

            rlLa= nummer.at("returnLatitude").get<double>();linectr++;
            if(to_string(rlLa) =="")
                throw invalid_argument("returnLatitude leer in zeile " + to_string(linectr) +" \n");

            returnLocation = nummer.at("returnLocation").get<string>();linectr++;
            if(returnLocation =="")
                throw invalid_argument("Returlocation leer in zeile " + to_string(linectr) +" \n");

            rlLo= nummer.at("returnLongitude").get<double>();linectr++;
            if(to_string(rlLo) =="")
                throw invalid_argument("returnLongitude leer in zeile " + to_string(linectr) +" \n");

            toDate = nummer.at("toDate").get<string>();linectr++;
            if(toDate ==""){
                throw invalid_argument( "toDate leer in zeile" + to_string(linectr) +" \n");
            }
            travelId = nummer.at("travelId").get<long>();linectr++;
            if(!travelId){
                throw invalid_argument("travelId leer  in zeile " + to_string(linectr) +" \n");
            }
            vehicleClass = nummer.at("vehicleClass").get<string>();linectr++;
            if(vehicleClass ==""){
                throw invalid_argument("vehicleClass leer  in zeile " + to_string(linectr) +" \n");
            }


            shared_ptr<Booking>booking = this->findBooking(id);
            if(booking == nullptr){
                bookingCar = make_shared< RentalCarReservation>(typ ,id , price , fromDate , toDate  ,pickupLocation, returnLocation, company
                                                               ,vehicleClass, travelId,plLa, plLo, rlLa, rlLo, predecessor1, predecessor2);
                Bookings.push_back(bookingCar);
                totalpreisMietwagenbuchung += price;
                anzahlMietwagenbuchung++;
            }

            travel = this->findTravel(travelId);
            if(travel==nullptr){
                travel = make_shared<Travel>(travelId , customerID);
                AllTravels.push_back(travel);
            }
            if(!travel->bookingVorhanden(bookingCar)){
                travel->addBookings(bookingCar);
            }

            customer = this->findCustomer(customerID);
            if(customer==nullptr){
                customer = make_shared<Customer>(customerID, customerLastName, customerFirstName);
                AllCustomers.push_back(customer);
            }

            if(customer->reiseSchonVorhanden(travel->getId()) == false){
                customer->addTravel(travel);
            }
            linectr+=2;
        }else if(typ =="Hotel"){
            customerFirstName = nummer.at("customerFirstName").get<string>();linectr++;
            if(customerFirstName ==""){
                throw invalid_argument("customerFirstName leer  in zeile " + to_string(linectr) +" \n");
            }
            customerID = nummer.at("customerId").get<long>();linectr++;
            if(!customerID){
                throw invalid_argument("customerID leer  in zeile " + to_string(linectr) +" \n");
            }
            customerLastName = nummer.at("customerLastName").get<string>();linectr++;
            if(customerLastName ==""){
                throw invalid_argument("customerLastName leer  in zeile " + to_string(linectr) +" \n");
            }
            fromDate = nummer.at("fromDate").get<string>();linectr++;
            if(fromDate =="")
                throw invalid_argument( "fromDate leer in zeile " + to_string(linectr) +" \n");

            hotel = nummer.at("hotel").get<string>();linectr++;
            if(hotel =="")
                throw invalid_argument("Hotel leer in zeile " + to_string(linectr) +" \n");

            hLa = nummer.at("hotelLatitude").get<double>();linectr++;
            if(to_string(hLa) =="")
                throw invalid_argument("hotelLatitude leer in zeile " + to_string(linectr) +" \n");

            hLo = nummer.at("hotelLongitude").get<double>();linectr++;
            if(to_string(hLo) =="")
                throw invalid_argument("hotelLongitude leer in zeile " + to_string(linectr) +" \n");

            id = nummer.at("id").get<string>();linectr++;
            if(id=="")
                throw invalid_argument( "id leer in zeile " + to_string(linectr) +" \n");

            if(nummer.contains("predecessor1")){
                predecessor1 = nummer["predecessor1"].get<string>();;linectr++;
                if(predecessor1=="")
                    throw invalid_argument( "predecessor1 leer in zeile " + to_string(linectr) +" \n");
            }
            else{
                predecessor1 = "";
            }

            if(nummer.contains("predecessor2")){
                predecessor2 = nummer["predecessor2"].get<string>();;linectr++;
                if(predecessor2=="")
                    throw invalid_argument( "predecessor2 leer in zeile " + to_string(linectr) +" \n");
            }
            else{
                predecessor2 = "";
            }

            if(!nummer.at("price").is_number())
                throw invalid_argument( " price  ist keine Nummer zeile " + to_string(linectr) +" \n");
            price = nummer.at("price").get<double>();linectr++;
            if(to_string(price) == "")
                throw invalid_argument(   " Price leer in zeile" + to_string(linectr) +" \n");

            roomType = nummer.at("roomType").get<string>();linectr++;
            if(roomType =="")
                throw invalid_argument( "roomType leer in zeile" + to_string(linectr) +" \n");

            toDate = nummer.at("toDate").get<string>();linectr++;
            if(toDate =="")
                throw invalid_argument( "toDate leer in zeile" + to_string(linectr) +" \n");

            town = nummer.at("town").get<string>();linectr++;
            if(town =="")
                throw invalid_argument("Town leer in zeile  " + to_string(linectr) +" \n");

            travelId = nummer.at("travelId").get<long>();linectr++;
            if(!travelId){
                throw invalid_argument("travelId leer  in zeile " + to_string(linectr) +" \n");
            }


            shared_ptr<Booking>booking = this->findBooking(id);
            if(booking == nullptr){
                bookingHotel = make_shared< HotelBooking>(typ, id, price , fromDate , toDate , hotel , town , roomType, travelId
                                                         ,hLa,hLo, predecessor1, predecessor2);
                Bookings.push_back(bookingHotel);
                totalpreisHotelbuchung += price;
                anzahlHotelbuchung++;
            }

            travel = this->findTravel(travelId);
            if(travel==nullptr){
                travel = make_shared< Travel>(travelId , customerID);
                AllTravels.push_back(travel);
            }
            if(!travel->bookingVorhanden(bookingHotel)){
                travel->addBookings(bookingHotel);
            }

            customer = this->findCustomer(customerID);
            if(customer==nullptr){
                customer = make_shared< Customer>(customerID, customerLastName, customerFirstName);
                AllCustomers.push_back(customer);
            }

            if(customer->reiseSchonVorhanden(travel->getId()) == false){
                customer->addTravel(travel);
            }

            linectr+=2;
        }
        else{
            UhrEnde = nummer.at("arrivalTime").get<string>();linectr++;
            if(UhrEnde =="")
                throw invalid_argument("Uhrende leer in zeile  " + to_string(linectr) +" \n");
            ALLeStation.clear();
            for(auto &OneStation:nummer["connectingStations"]){
                latitude = OneStation.at("latitude").get<double>();linectr++;
                longitude = OneStation.at("longitude").get<double>();linectr++;
                StationName=  OneStation.at("stationName").get<string>();linectr++;

                station Station(latitude, longitude, StationName);
                ALLeStation.push_back(Station);
                linectr +=2;
            }

            linectr+=2;
            customerFirstName = nummer.at("customerFirstName").get<string>();linectr++;
            if(customerFirstName ==""){
                throw invalid_argument("customerFirstName leer  in zeile " + to_string(linectr) +" \n");
            }
            customerID = nummer.at("customerId").get<long>();linectr++;
            if(!customerID){
                throw invalid_argument("customerID leer  in zeile " + to_string(linectr) +" \n");
            }
            customerLastName = nummer.at("customerLastName").get<string>();linectr++;
            if(customerLastName ==""){
                throw invalid_argument("customerLastName leer  in zeile " + to_string(linectr) +" \n");
            }
            uhrbeginn = nummer.at("departureTime").get<string>();linectr++;
            if(uhrbeginn =="")
                throw invalid_argument("Uhrbeginn leer in zeile  " + to_string(linectr) +" \n");

            fromDate = nummer.at("fromDate").get<string>();linectr++;
            if(fromDate =="")
                throw invalid_argument( "fromDate leer in zeile " + to_string(linectr) +" \n");

            fromDestination = nummer.at("fromStation").get<string>();linectr++;
            if(fromDestination =="")
                throw invalid_argument("FromDestination leer in zeile  " + to_string(linectr) +" \n");

            fsLa = nummer.at("fromStationLatitude").get<double>();linectr++;
            if(to_string(fsLa) =="")
                throw invalid_argument("fromStationLatitude leer in zeile " + to_string(linectr) +" \n");

            fsLo = nummer.at("fromStationLongitude").get<double>();linectr++;
            if(to_string(fsLo) =="")
                throw invalid_argument("fromStationLongitude leer in zeile " + to_string(linectr) +" \n");

            id = nummer.at("id").get<string>();linectr++;
            if(id=="")
                throw invalid_argument( "id leer in zeile " + to_string(linectr) +" \n");


            if(nummer.contains("predecessor1")){
                predecessor1 = nummer["predecessor1"].get<string>();;linectr++;
                if(predecessor1=="")
                    throw invalid_argument( "predecessor1 leer in zeile " + to_string(linectr) +" \n");
            }
            else{
                predecessor1 = "";
            }

            if(nummer.contains("predecessor2")){
                predecessor2 = nummer["predecessor2"].get<string>();;linectr++;
                if(predecessor2=="")
                    throw invalid_argument( "predecessor2 leer in zeile " + to_string(linectr) +" \n");
            }
            else{
                predecessor2 = "";
            }

            if(!nummer.at("price").is_number())
                throw invalid_argument( " price  ist keine Nummer zeile " + to_string(linectr) +" \n");
            price = nummer.at("price").get<double>();linectr++;
            if(to_string(price) == "")
                throw invalid_argument(   " Price leer in zeile" + to_string(linectr) +" \n");

            ticketType = nummer.at("ticketType").get<string>();linectr++;
            if(ticketType ==""){
                throw invalid_argument("ticketType leer  in zeile " + to_string(linectr) +" \n");
            }
            toDate = nummer.at("toDate").get<string>();linectr++;
            if(toDate =="")
                throw invalid_argument( "toDate leer in zeile" + to_string(linectr) +" \n");

            toDestination = nummer.at("toStation").get<string>();linectr++;
            if(toDestination =="")
                throw invalid_argument("ToDestination leer in zeile  " + to_string(linectr) +" \n");

            tsLa = nummer.at("toStationLatitude").get<double>();linectr++;
            if(to_string(tsLa) =="")
                throw invalid_argument("toStationLatitude leer in zeile " + to_string(linectr) +" \n");

            tsLo =nummer.at("toStationLongitude").get<double>();linectr++;
            if(to_string(tsLo) =="")
                throw invalid_argument("toStationLongitude leer in zeile " + to_string(linectr) +" \n");

            travelId = nummer.at("travelId").get<long>();linectr++;
            if(!travelId){
                throw invalid_argument("travelId leer  in zeile " + to_string(linectr) +" \n");
            }

            shared_ptr<Booking>booking = this->findBooking(id);
            if(booking == nullptr){
                bookingTrain = make_shared< Trainticket>(typ ,id , price , fromDate , toDate , fromDestination , toDestination , uhrbeginn , UhrEnde
                                                        ,ALLeStation, ticketType, travelId,fsLa,fsLo,tsLa,tsLo, predecessor1, predecessor2);
                Bookings.push_back(bookingTrain);
                totalpreisZugbuchung += price;
                anzahlZugbuchung++;
            }

            travel = this->findTravel(travelId);
            if(travel==nullptr){
                travel = make_shared< Travel>(travelId , customerID);
                AllTravels.push_back(travel);
            }
            if(!travel->bookingVorhanden(bookingTrain)){
                travel->addBookings(bookingTrain);
            }

            customer = this->findCustomer(customerID);
            if(customer==nullptr){
                customer = make_shared< Customer>(customerID, customerLastName, customerFirstName);
                AllCustomers.push_back(customer);
            }

            if(customer->reiseSchonVorhanden(travel->getId()) == false){
                customer->addTravel(travel);
            }
            linectr+=2;
        }
    }
}

bool travelAgency::AirportDatenEinlesen(QString fileName)
{

    std::string name{}, iso{} , municipality{} , iata{};
    std::ifstream inputFile(fileName.toStdString());

    json Flughafen;
    inputFile>>Flughafen;

    for(auto &OneAirport:Flughafen){
        name = OneAirport.at("name").get<std::string>();
        iso = OneAirport.at("iso_country").get<std::string>();
        municipality = OneAirport.at("municipality").get<string>();
        iata = OneAirport.at("iata_code").get<string>();

        shared_ptr<Airport> airport = make_shared<Airport>(name, iso , municipality , iata );
        AirportDaten.insert({iata , airport});

    }
    return true;
}

int travelAgency::getAnzahlFlugbuchung() const
{
    return anzahlFlugbuchung;
}

int travelAgency::getAnzahlHotelbuchung() const
{
    return anzahlHotelbuchung;
}

int travelAgency::getAnzahlMietwagenbuchung() const
{
    return anzahlMietwagenbuchung;
}

int travelAgency::getAnzahlZugbuchung() const
{
    return anzahlZugbuchung;
}

double travelAgency::getTotalpreisFlugbuchung() const
{
    return totalpreisFlugbuchung;
}

double travelAgency::getTotalpreisHotelbuchung() const
{
    return totalpreisHotelbuchung;
}

double travelAgency::getTotalpreisMietwagenbuchung() const
{
    return totalpreisMietwagenbuchung;
}

double travelAgency::getTotalpreisZugbuchung() const
{
    return totalpreisZugbuchung;
}

int travelAgency::getLinectr() const
{
    return linectr;
}

map<string, shared_ptr<Airport> > &travelAgency::getAirportDaten()
{
    return AirportDaten;
}

vector<std::shared_ptr<Customer> > travelAgency::getAllCustomers() const
{
    return AllCustomers;
}

vector<std::shared_ptr<Travel> > travelAgency::getAllTravels() const
{
    return AllTravels;
}

void travelAgency::wertUebersicht()
{

    double GesamtWert = 0.0;

    for(const auto &customer:AllCustomers){
        double wert = 0.0;
        for(const auto &travel:customer->getTravelList()){
            for(const auto &booking: travel->getTravelBookings()){
                wert += booking->getPrice();
            }
        }

        customer->setWert(wert);
        GesamtWert+=customer->getWert();
    }

    for(const auto &customer:AllCustomers){
        customer->setAnteil(customer->getWert()/GesamtWert);
    }

    std::sort(AllCustomers.begin(), AllCustomers.end() , [](const auto& a , const auto&b){
        return a->getAnteil() >b->getAnteil();
    });

    double anteilKum{};

    for(const auto &customer:AllCustomers){
        anteilKum +=customer->getAnteil();
        customer->setAnteilKum(anteilKum);

        if(customer->getAnteilKum()<=0.8){
            customer->setKategorie("A");
        }else if(customer->getAnteilKum()>0.8 && customer->getAnteilKum()<0.9){
            customer->setKategorie("B");
        }else{
            customer->setKategorie("C");
        }

    }
}

vector<shared_ptr<Booking>> travelAgency::getBookings() const
{
    return Bookings;
}

void travelAgency::bookingleeren()
{
    Bookings.clear();

}



shared_ptr<Booking>travelAgency::findBooking(string id)
{
    for(unsigned int i= 0; i<Bookings.size();i++){
        if(Bookings[i]->getId() == id){
            return Bookings[i];
        }
    }

    return nullptr;
}

shared_ptr<Travel>travelAgency::findTravel(long id)
{
    for(unsigned int i = 0; i<AllTravels.size();i++){
        if(AllTravels[i]->getId() == id){
            return AllTravels[i];
        }
    }

    return nullptr;
}

std::shared_ptr<Customer>travelAgency::findCustomer(long id)
{
    for(unsigned int i = 0; i<AllCustomers.size();i++){
        if(AllCustomers[i]->getId() == id){
            return AllCustomers[i];
        }
    }
    return nullptr;
}


int travelAgency::anzahlAllerKunden()
{
    return AllCustomers.size();
}

int travelAgency::anzahlAllerreisen()
{
    return AllTravels.size();
}

int travelAgency::anzahlReisenEinerKunde(long id)
{
    shared_ptr<Customer>kunde = this->findCustomer(id);
    if(kunde == nullptr){
        return 0;
    }else{
        return kunde->anzahlReisenAnzeigen();
    }
}

void travelAgency::sortBuchungenAufsteigend(vector<shared_ptr<Booking>> &aVectorWithBookings)
{
    std::sort(aVectorWithBookings.begin(),aVectorWithBookings.end(), [] (const shared_ptr<Booking>a, const shared_ptr<Booking>b){
        return a->getFromDate() < b->getFromDate();
    });
}

void travelAgency::sortBuchungenAbsteigend(vector<shared_ptr<Booking>> &aVectorWithBookings)
{
    std::sort(aVectorWithBookings.begin(), aVectorWithBookings.end(), [] (const shared_ptr<Booking>a, const shared_ptr<Booking>b){
        return a->getFromDate() > b->getFromDate();
    });
}

int travelAgency::GetWochentag(string tag, string monat, string jahr)
{
    Datum montag(1,4,2019);
    Datum date(stoi(tag),stoi(monat),stoi(jahr));
    long counter{};

    if(montag < date){
        while(montag < date){
            montag++;
            counter++;
        }
    }
    return counter%7;
}

shared_ptr<Customer>travelAgency::getCustomer(long id)
{
    long GesuchteId = 0;
    for(unsigned int i = 0; i<AllTravels.size();i++){
        if(AllTravels[i]->getId() == id){
            GesuchteId = AllTravels[i]->getCustomerId();
            for(unsigned int j = 0; j<AllCustomers.size();j++){
                if(AllCustomers[j]->getId() == GesuchteId){
                    return AllCustomers[j];
                    break;
                }
            }
            break;
        }
    }

    return nullptr;
}


int travelAgency::anzahlBuchungenEinerReise(long id)
{
    shared_ptr<Travel>reise = this->findTravel(id);

    if(reise == nullptr){
        return 0;
    }else{
        return reise->anzahlBuchungenAnzeigen();
    }
}

