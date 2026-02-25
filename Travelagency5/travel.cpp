#include "travel.h"
#include "flightbooking.h"
#include "hotelbooking.h"
#include "travelagency.h"
#include <algorithm>

long Travel::getId() const
{
    return id;
}

long Travel::getCustomerId() const
{
    return customerId;
}

vector<std::shared_ptr<Booking >> Travel::getTravelBookings() const
{
    return travelBookings;
}

void Travel::setTravelBookings(const vector<std::shared_ptr<Booking> > &newTravelBookings)
{
    travelBookings = newTravelBookings;
}





Travel::Travel() {}

Travel::Travel(long i, long CI)
{
    this->id = i;
    this->customerId = CI;
}

void Travel::addBookings(std::shared_ptr<Booking> booking)
{
    travelBookings.push_back(booking);
}

int Travel::anzahlBuchungenAnzeigen()
{
    return travelBookings.size();
}

bool Travel::bookingVorhanden(std::shared_ptr<Booking> booking)
{
    auto it = std::find_if(travelBookings.begin(), travelBookings.end(), [booking]( std::shared_ptr<Booking>a){
        return a == booking;
    });

    if(it == travelBookings.end()){
        return false;
    }else{
        return true;
    }

}

void Travel::GraphFüllen(std::shared_ptr<Travel> travel)
{
    int i = 1;
    for(const auto &booking:travel->getTravelBookings()){
        idToVertex[booking->getId()] = i;
        TravelGraph->insertVertex(i++, booking);
    }


    for(const auto &[bookingId, vertexIndex]:idToVertex){
        auto booking = TravelGraph->getVertexValue(vertexIndex);

        string pred1 = booking->getPredecessor1();
        string pred2 = booking->getPredecessor2();

        if(!pred1.empty()  &&  idToVertex.count(pred1)){
            TravelGraph->insertEdge(idToVertex[pred1] , vertexIndex);
        }

        if(!pred2.empty()  && idToVertex.count(pred2)){
            TravelGraph->insertEdge(idToVertex[pred2] , vertexIndex);
        }
    }

}


// string Travel::TopologischesSortieren(std::shared_ptr<Travel> travel)
// {

//     int size = this->getTravelBookings().size();
//     this->GraphFüllen(travel);

//     DepthFirstSearch(*travel->getTravelGraph());



//     shared_ptr<travelAgency> reiseBuro;
//     std::vector <VertexData > toBeSorted;

//     for (int i = 1; i<=size; i++) {
//         VertexData vertexData;
//         vertexData.vertexNumber = i;
//         vertexData.vertexName = travel->getTravelGraph()->getVertexValue(i)->getId();
//         vertexData.endTime = travel->getTravelGraph()->getEnd(i);

//         toBeSorted.push_back(vertexData);
//     }

//     std::sort(toBeSorted.begin(), toBeSorted.end() , [](const VertexData &a, const VertexData &b){
//         return a.endTime<b.endTime;
//     });

//     for(unsigned int i = 0; i<toBeSorted.size();i++){
//         if(auto flight = dynamic_pointer_cast<FlightBooking>(reiseBuro->findBooking(toBeSorted[i].vertexName))){

//             for(unsigned int j = i+1; j<toBeSorted.size();j++){
//                 if(auto hotel = dynamic_pointer_cast<HotelBooking>(reiseBuro->findBooking(toBeSorted[j].vertexName))){
//                     if(hotel->getFromDate()!=flight->getToDate()){
//                         string message ="Fuer Kunde "+ to_string(travel->getCustomerId())+
//                                          " und Reise "+to_string(travel->getId())+" fehlt eine HotelBuchung zwischen dem "
//                                          +flight->getToDate()+" und dem "+hotel->getFromDate()+". Beteiligte Buchungen: "+
//                                          flight->getId()+ hotel->getId();

//                         return message;
//                     }
//                 }
//             }

//         }
//     }
//     return "";
// }



// string Travel::TopologischesSortieren(std::shared_ptr<Travel> travel) {
//     int size = travel->getTravelBookings().size();

//     // Fills the graph associated with this travel
//     travel->GraphFüllen(travel);

//     // Perform DFS to get finish times
//     DepthFirstSearch(*travel->getTravelGraph());

//     std::vector<VertexData> toBeSorted;

//     for (int i = 1; i <= size; i++) {
//         VertexData vertexData;
//         vertexData.vertexNumber = i;
//         vertexData.vertexName = travel->getTravelGraph()->getVertexValue(i)->getId();
//         vertexData.endTime = travel->getTravelGraph()->getEnd(i);
//         toBeSorted.push_back(vertexData);
//     }

//     // Sort descending by end time (topological order)
//     std::sort(toBeSorted.begin(), toBeSorted.end(), [](const VertexData &a, const VertexData &b) {
//         return a.endTime > b.endTime;
//     });


//     // Check for missing hotel bookings between flight and next hotel
//     for (unsigned int i = 0; i < toBeSorted.size(); i++) {
//         auto currentBooking = reiseBuro->findBooking(toBeSorted[i].vertexName);
//         auto flight = std::dynamic_pointer_cast<FlightBooking>(currentBooking);

//         if (!flight) continue;

//         for (unsigned int j = i + 1; j < toBeSorted.size(); j++) {
//             auto nextBooking = reiseBuro->findBooking(toBeSorted[j].vertexName);
//             auto hotel = std::dynamic_pointer_cast<HotelBooking>(nextBooking);

//             if (!hotel) continue;

//             if (hotel->getFromDate() != flight->getToDate()) {
//                 return "Fuer Kunde " + std::to_string(travel->getCustomerId()) +
//                        " und Reise " + std::to_string(travel->getId()) +
//                        " fehlt eine HotelBuchung zwischen dem " +
//                        flight->getToDate() + " und dem " + hotel->getFromDate() +
//                        ". Beteiligte Buchungen: " + flight->getId() + " " + hotel->getId();
//             }
//         }
//     }

//     return "";
// }

