#include "Box.h"
#include <iomanip>

int Box::boxCount = 0;

Box::Box()
{
    length = 0.0;
    width = 0.0;
    height = 0.0;
    ++boxCount;
}

Box::Box(double l, double w, double h)
{
    length = l;
    width = w;
    height = h;
    ++boxCount;
}

Box::~Box()
{
    cout << "Box object destroyed" << endl;
    --boxCount;
}

void Box::setLength(double l)
{
    length = l;
}

void Box::setWidth(double w)
{
    width = w;
}

void Box::setHeight(double h)
{
    height = h;
}

double Box::getLength()
{
    return length;
}

double Box::getWidth()
{
    return width;
}

double Box::getHeight()
{
    return height;
}

double Box::getVolume()
{
    return length * width * height;
}

bool Box::operator>(Box& other)
{
    return getVolume() > other.getVolume();
}

void Box::display()
{
    cout << "Dimensions (LxWxH): " << length << " x " << width << " x " << height << endl;
    cout << "Volume: " << fixed << setprecision(2) << getVolume() << endl;
}

int Box::getBoxCount()
{
    return boxCount;
}
