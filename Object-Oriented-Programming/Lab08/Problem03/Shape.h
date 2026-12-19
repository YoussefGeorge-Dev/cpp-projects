#pragma once
#include <iostream>
using namespace std;

class Shape
{
private:
    double area;

public:
    // Constructor
    Shape();
    // Destructor
    virtual ~Shape();
    // Setters
    void setArea(double a);
    // Getters
    double getArea();
    // Pure Virtual Functions
    virtual void calcArea() = 0;
};
