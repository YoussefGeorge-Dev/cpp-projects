#include "Car.h"

Car::Car(string b, int d) : Vehicle(b)
{
    doors = d;
    cout << "Car constructor (doors: " << doors << ")" << endl;
}

Car::~Car()
{
    cout << "Car destructor" << endl;
}
