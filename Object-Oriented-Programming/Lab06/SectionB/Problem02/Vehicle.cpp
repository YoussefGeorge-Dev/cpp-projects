#include "Vehicle.h"

Vehicle::Vehicle(string b)
{
    brand = b;
    cout << "Vehicle constructor (brand: " << brand << ")" << endl;
}

Vehicle::~Vehicle()
{
    cout << "Vehicle destructor" << endl;
}
