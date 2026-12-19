#include "Car.h"

int Car::carCount = 0;

Car::Car()
{
    yearModel = 0;
    make = "";
    speed = 0;
    ++carCount;
}

Car::Car(int ym, string m)
{
    yearModel = ym;
    make = m;
    speed = 0;
    ++carCount;
}

Car::~Car()
{
    cout << "The object has been destroyed" << endl;
    --carCount;
}

void Car::setYearModel(int ym)
{
    yearModel = ym;
}

void Car::setMake(string m)
{
    make = m;
}

void Car::setSpeed(int s)
{
    speed = s;
    if (speed < 0)
        speed = 0;
}

int Car::getYearModel()
{
    return yearModel;
}

string Car::getMake()
{
    return make;
}

int Car::getSpeed()
{
    return speed;
}

void Car::accelerate()
{
    speed += 5;
}

void Car::accelerate(int s)
{
    speed += s;
}

void Car::brake()
{
    speed -= 5;
    if (speed < 0)
        speed = 0;
}

int Car::getCarCount()
{
    return carCount;
}
