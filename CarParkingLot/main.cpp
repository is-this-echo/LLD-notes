/* Debjyoti Ghosh*/
#pragma GCC optimize("Ofast")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,fma")
#pragma GCC optimize("unroll-loops")
#include<bits/stdc++.h>
using namespace std;

#define fastio() ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL)
#define ll long long
#define INF 2e18
#define PI 3.1415926535897932384626
#define mod 998244353
#define f first
#define s second 

double eps = 1e-12;

ll gcd(ll a, ll b) {if (b > a) {return gcd(b, a);} if (b == 0) {return a;} return gcd(b, a % b);}
void google(int t) {cout << "Case #" << t << ": ";}



/*
Requirements :
1) 3 types of vehicle supported : Motorcycle, car, SUV
2) On vehicle entry, system auto assigns an available compatible spot, if
    no spot available then reject entry
3) When vehicle exits, user provides ticketId
    - system validates the ticket and calculates fee based on time spent (hourly, rounded up)
    - system rejects exit if ticket in invalid or already used
    - frees up the taken spot
4) Hourly pricing with same rate for all vehicles

Out of scope:
- Payment processing
- Security cameras or monitoring
- Reservations or pre-booking

*/

enum class VehicleType
{
    BIKE,
    CAR,
    SUV
};

enum class SpotType
{
    SMALL,
    MEDIUM,
    LARGE
};


class Vehicle
{
public:
    Vehicle(const std::string& licenseNumber, VehicleType vehicleType)
        : id(id), spotType(spotType) {}

    std::string getLicensePlate() const { return licensePlate; }
    VehicleType getVehicleType() const { return vehicleType; }

private:
    string licensePlate;
    VehicleType vehicleType;
};


class ParkingSpot
{
public:
    ParkingSpot(const std::string& id, SpotType spotType)
        : id(id), spotType(spotType) {}

    SpotType getSpotType() const { return spotType; }
    std::string getId() const { return id; }

private:
    string id;
    SpotType spotType;
};


class Ticket
{
public:
    Ticket(const std::string& id, const std::string& spotId, VehicleType vehicleType, long entryTime)
        : id(id), spotId(spotId), vehicleType(vehicleType), entryTime(entryTime) {}

    std::string getId() const { return id; }
    std::string getSpotId() const { return spotId; }
    VehicleType getVehicleType() const { return vehicleType; }
    long getEntryTime() const { return entryTime; }

    void setExitTime(long exitTime)
    {
        exitTimeinMs = exitTime;
    }

private:
    string id;
    string spotId;
    VehichleType vehicleType;
    long entryTimeinMs;
    long exitTimeinMs;
};


class ParkingLot
{
public:
    ParkingLot(const vector<ParkingSpot>& spots, long hourlyRate)
        : spots(spots), hourlyRateInRupees(hourlyRate) {}
    Ticket enter(VehichleType type);
    long exit(string ticketId);

private:
    vector<ParkingSpot> spots;
    unordered_map<string, Ticket> activeTickets; // ticketId -> Ticket
    unordered_set<string> occupiedSpots; // spotIds 
    long hourlyRateInRupees;

    SpotType mapVehicleTypeToSpotType(VehichleType vehichleType)
    {
        switch(vehichleType)
        {
            case BIKE:
                return SpotType::SMALL;
            
            case CAR:
                return 
        }
    }
};



int main()
{
    fastio();
    
    return 0;
}