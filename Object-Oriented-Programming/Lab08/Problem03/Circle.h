#pragma once
#include "Shape.h"

class Circle : public Shape
{
private:
    double radius;

public:
    // Constructor
    Circle(double r);
    // Setters
    void setRadius(double r);
    // Getters
    double getRadius();
    // Calculate Area
    void calcArea();
};
