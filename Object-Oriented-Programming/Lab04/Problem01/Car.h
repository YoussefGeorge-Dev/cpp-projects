#pragma once
#include <iostream>
#include <string>
using namespace std;

class Car
{
private:
    int yearModel;
    string make;
    int speed;
    static int carCount;

public:
    // Constructors
    Car();
    Car(int ym, string m);
    // Destructor
    ~Car();
    // Setters
    void setYearModel(int ym);
    void setMake(string m);
    void setSpeed(int s);
    // Getters
    int getYearModel();
    string getMake();
    int getSpeed();
    // Operations
    void accelerate();
    void accelerate(int s);
    void brake();
    // Static Functions
    static int getCarCount();
};
