#include "Shape.h"

Shape::Shape()
{
    area = 0.0;
}

Shape::~Shape()
{
}

void Shape::setArea(double a)
{
    area = a;
}

double Shape::getArea()
{
    return area;
}
