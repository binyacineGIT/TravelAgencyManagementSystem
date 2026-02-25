#ifndef TRAVEL_H
#define TRAVEL_H
#include "booking.h"
#include "graph.h"
#include <memory>

class Travel
{
private:
    long id;
    long customerId;
    vector<std::shared_ptr<Booking>>travelBookings;
    static constexpr int n =30;
    Graph<std::shared_ptr<Booking> , n  >* TravelGraph = new Graph<std::shared_ptr<Booking> , n  >;

    // Zur schnellen Zuordnung ID -> Vertexindex im Graph
    unordered_map<string,int> idToVertex;

    // Vertexindex zu Booking
    vector<shared_ptr<Booking>> vertices;

    struct VertexData {
        int vertexNumber;
        std::string vertexName;
        int endTime;
    };




public:

    Travel();
    Travel(long i, long CI);
    void addBookings(std::shared_ptr<Booking> booking);
    int anzahlBuchungenAnzeigen();
    bool bookingVorhanden(std::shared_ptr<Booking> booking);


    void GraphFüllen(std::shared_ptr<Travel>travel);
    string TopologischesSortieren(std::shared_ptr<Travel>travel);
    long getId() const;
    long getCustomerId() const;
    vector<std::shared_ptr<Booking >> getTravelBookings() const;
    void setTravelBookings(const vector<std::shared_ptr<Booking>> &newTravelBookings);

    Graph<std::shared_ptr<Booking>, n> *getTravelGraph() const
    {
        return TravelGraph;
    }
};

#endif // TRAVEL_H
