#pragma once
#include "Shape.h"

class Triangle : public Shape
{
private:
    double base;
    double height;

public:
    // Constructor
    Triangle(double b, double h);
    // Setters
    void setBase(double b);
    void setHeight(double h);
    // Getters
    double getBase();
    double getHeight();
    // Calculate Area
    void calcArea();
};
