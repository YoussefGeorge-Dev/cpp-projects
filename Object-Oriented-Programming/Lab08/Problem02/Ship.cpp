#include "Ship.h"

Ship::Ship()
{
    name = "";
    year = "";
}

Ship::Ship(string n, string y)
{
    name = n;
    year = y;
}

Ship::~Ship()
{
    cout << "Ship Base Class Destructor Invoked!" << endl;
}

void Ship::setName(string n)
{
    name = n;
}

void Ship::setYear(string y)
{
    year = y;
}

string Ship::getName()
{
    return name;
}

string Ship::getYear()
{
    return year;
}

void Ship::print()
{
    cout << "The ship name is: " << name << endl;
    cout << "The year it was built is: " << year << endl;
}
