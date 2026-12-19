#pragma once
#include <iostream>
#include <string>
#include "Mammal.h"
#include "WingedAnimal.h"
using namespace std;

class Bat : public Mammal, public WingedAnimal
{
private:
    string name;

public:
    // Constructor
    Bat(string n);
    // Extra Requests
    void fact();
};
