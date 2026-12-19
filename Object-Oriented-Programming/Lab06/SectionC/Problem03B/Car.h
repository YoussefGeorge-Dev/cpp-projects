#pragma once
#include "Engine.h"

class Car
{
private:
    string model;
    string make;
    Engine engine;

public:
    // Constructors
    Car();
    Car(string mo, string ma, int hp, string t);
    // Extra Requests
    void printCarInfo();
};
