#pragma once
#include <iostream>
using namespace std;

class Box
{
private:
    double length;
    double width;
    double height;
    static int boxCount;

public:
    // Constructors
    Box();
    Box(double l, double w, double h);
    // Destructor
    ~Box();
    // Setters
    void setLength(double l);
    void setWidth(double w);
    void setHeight(double h);
    // Getters
    double getLength();
    double getWidth();
    double getHeight();
    double getVolume();
    // Operator Overloading
    bool operator>(Box& other);
    // Extra Requests
    void display();
    // Static Functions
    static int getBoxCount();
};
