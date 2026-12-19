#pragma once
#include "Vehicle.h"

class Car : public Vehicle
{
protected:
    int doors;

public:
    // Constructor
    Car(string b, int d);
    // Destructor
    ~Car();
};
