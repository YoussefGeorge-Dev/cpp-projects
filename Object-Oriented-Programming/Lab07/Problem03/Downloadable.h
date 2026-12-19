#pragma once
#include <iostream>
using namespace std;

class Downloadable
{
private:
    double sizeMB;

public:
    // Constructor
    Downloadable(double mb);
    // Destructor
    ~Downloadable();
    // Getters
    double getSize();
    // Extra Requests
    void info();
};
