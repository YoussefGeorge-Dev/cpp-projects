#pragma once
#include <iostream>
using namespace std;
class Car
{
private:
    int yearModel;
    string make;
    int speed;
    static int CarCount;

public:
    // Constructors / Destructor
    Car();                           // default
    Car(int yearModel, string make); // parameterized
    ~Car();                          // destructor prints a message

    // Accessors
    int getYearModel();
    string getMake();
    int getSpeed();
    static int getCarCount();

    // Mutators
    void setYearModel(int ym);
    void setMake(string mk);
    void setSpeed(int sp);

    // Operations
    void accelerate();       // +5
    void accelerate(int sp); // +speed (overload)
    void brake();            // -5, not below 0
};
