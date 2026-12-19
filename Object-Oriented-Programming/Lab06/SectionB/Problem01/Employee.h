#pragma once
#include <iostream>
#include <string>
using namespace std;

class Employee
{
private:
    string name;
    int id;
    string hireDate;

public:
    // Constructors
    Employee();
    Employee(string n, int i, string hd);
    // Destructor
    ~Employee();
    // Setters
    void setName(string n);
    void setId(int i);
    void setHireDate(string hd);
    // Getters
    string getName();
    int getId();
    string getHireDate();
    // Extra Requests
    void displayInfo();
};
