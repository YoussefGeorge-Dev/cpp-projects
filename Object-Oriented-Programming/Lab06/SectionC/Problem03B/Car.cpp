#include "Car.h"

Car::Car()
{
    model = "";
    make = "";
}

Car::Car(string mo, string ma, int hp, string t) : engine(hp, t)
{
    model = mo;
    make = ma;
    cout << "Car constructor called" << endl;
}

void Car::printCarInfo()
{
    cout << "Model: " << model << endl;
    cout << "Make: " << make << endl;
    cout << "Engine: ";
    engine.printEngineDetails();
}
