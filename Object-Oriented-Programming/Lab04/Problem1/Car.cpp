#include "Car.h"
#include <iostream>
using namespace std;

int Car::CarCount = 0;

// Constructors
Car::Car()
{
    yearModel = 0;
    make = "";
    speed = 0;
    ++CarCount;
}

Car::Car(int ym, string m)
{
    yearModel = ym;
    make = m;
    speed = 0;
    ++CarCount;
}
// Destructor
Car::~Car()
{
    cout << "The object has been destroyed" << endl;
    --CarCount;
}

// Accessors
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
int Car::getCarCount()
{
    return CarCount;
}

// Mutators
void Car::setYearModel(int ym)
{
    yearModel = ym;
}
void Car::setMake(string mk)
{
    make = mk;
}
void Car::setSpeed(int sp)
{
    speed = sp;
    if (speed < 0)
        speed = 0;
}

// Operations
void Car::accelerate()
{
    speed += 5;
}
// Overloaded Function
void Car::accelerate(int sp)
{
    speed += sp;
}
void Car::brake()
{
    speed -= 5;
    if (speed < 0)
        speed = 0;
}
