#pragma once
#include "Ship.h"

class CargoShip : public Ship
{
private:
    int cargoCapacity;

public:
    // Constructors
    CargoShip();
    CargoShip(string n, string y, int cc);
    // Destructor
    ~CargoShip();
    // Setters
    void setCargoCapacity(int cc);
    // Getters
    int getCargoCapacity();
    // Extra Requests
    void print();
};
