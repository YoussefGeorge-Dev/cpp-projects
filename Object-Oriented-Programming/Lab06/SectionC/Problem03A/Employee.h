#pragma once
#include <iostream>
#include <string>
#include "Birthday.h"
using namespace std;

class Employee
{
private:
    string name;
    int id;
    Birthday dateOfBirth;

public:
    // Constructors
    Employee();
    Employee(string n, int i, Birthday bd);
    // Extra Requests
    void printInfo();
};
