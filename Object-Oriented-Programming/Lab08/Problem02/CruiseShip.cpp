#include "CruiseShip.h"

CruiseShip::CruiseShip() : Ship()
{
    maxPassengers = 0;
}

CruiseShip::CruiseShip(string n, string y, int mp) : Ship(n, y)
{
    maxPassengers = mp;
}

CruiseShip::~CruiseShip()
{
    cout << "CruiseShip Derived Class Destructor Invoked!" << endl;
}

void CruiseShip::setMaxPassengers(int mp)
{
    maxPassengers = mp;
}

int CruiseShip::getMaxPassengers()
{
    return maxPassengers;
}

void CruiseShip::print()
{
    cout << "The name of the ship is: " << getName() << endl;
    cout << "The maximum number of passengers is: " << maxPassengers << endl;
}
