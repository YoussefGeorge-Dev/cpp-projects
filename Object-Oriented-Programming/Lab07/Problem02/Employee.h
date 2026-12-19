#pragma once
#include <iostream>
#include <string>
using namespace std;

class Employee
{
protected:
    string name;
    int id;

public:
    // Constructor
    Employee(string n = "?", int i = 0);
    // Getters
    string getName();
    // Extra Requests
    void print();
};
