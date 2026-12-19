#pragma once
#include "Ship.h"

class CruiseShip : public Ship
{
private:
    int maxPassengers;

public:
    // Constructors
    CruiseShip();
    CruiseShip(string n, string y, int mp);
    // Destructor
    ~CruiseShip();
    // Setters
    void setMaxPassengers(int mp);
    // Getters
    int getMaxPassengers();
    // Extra Requests
    void print();
};
