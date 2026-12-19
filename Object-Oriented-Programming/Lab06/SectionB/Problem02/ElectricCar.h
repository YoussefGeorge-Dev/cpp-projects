#pragma once
#include "Car.h"

class ElectricCar : public Car
{
private:
    int batteryKWh;

public:
    // Constructor
    ElectricCar(string b, int d, int kwh);
    // Destructor
    ~ElectricCar();
};
