#include "Circle.h"

Circle::Circle(double r)
{
    radius = r;
    calcArea();
}

void Circle::setRadius(double r)
{
    radius = r;
    calcArea();
}

double Circle::getRadius()
{
    return radius;
}

void Circle::calcArea()
{
    setArea(3.14159 * radius * radius);
}
