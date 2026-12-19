#include "Triangle.h"

Triangle::Triangle(double b, double h)
{
    base = b;
    height = h;
    calcArea();
}

void Triangle::setBase(double b)
{
    base = b;
    calcArea();
}

void Triangle::setHeight(double h)
{
    height = h;
    calcArea();
}

double Triangle::getBase()
{
    return base;
}

double Triangle::getHeight()
{
    return height;
}

void Triangle::calcArea()
{
    setArea(0.5 * base * height);
}
