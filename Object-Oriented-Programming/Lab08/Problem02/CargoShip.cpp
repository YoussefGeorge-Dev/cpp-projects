#include "CargoShip.h"

CargoShip::CargoShip() : Ship()
{
    cargoCapacity = 0;
}

CargoShip::CargoShip(string n, string y, int cc) : Ship(n, y)
{
    cargoCapacity = cc;
}

CargoShip::~CargoShip()
{
    cout << "CargoShip Derived Class Destructor Invoked!" << endl;
}

void CargoShip::setCargoCapacity(int cc)
{
    cargoCapacity = cc;
}

int CargoShip::getCargoCapacity()
{
    return cargoCapacity;
}

void CargoShip::print()
{
    cout << "The name of the ship is: " << getName() << endl;
    cout << "The ship's cargo capacity is: " << cargoCapacity << endl;
}
