#pragma once
#include <iostream>
#include <string>
using namespace std;

class Engine
{
private:
    int horsePower;
    string type;

public:
    // Constructors
    Engine();
    Engine(int hp, string t);
    // Extra Requests
    void printEngineDetails();
};
