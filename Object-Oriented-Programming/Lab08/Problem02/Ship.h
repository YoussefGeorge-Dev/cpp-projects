#pragma once
#include <iostream>
#include <string>
using namespace std;

class Ship
{
private:
    string name;
    string year;

public:
    // Constructors
    Ship();
    Ship(string n, string y);
    // Destructor
    virtual ~Ship();
    // Setters
    void setName(string n);
    void setYear(string y);
    // Getters
    string getName();
    string getYear();
    // Extra Requests
    virtual void print();
};
