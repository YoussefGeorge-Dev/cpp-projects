#pragma once
#include <iostream>
#include <string>
using namespace std;

class Employee
{
private:
    string name;
    int idNumber;
    string department;
    string position;
    static int employeeCount;

public:
    // Constructors
    Employee();
    Employee(string n, int id, string dept, string pos);
    Employee(string n, int id);
    // Destructor
    ~Employee();
    // Setters
    void setName(string n);
    void setIdNumber(int id);
    void setDepartment(string dept);
    void setPosition(string pos);
    // Getters
    string getName();
    int getIdNumber();
    string getDepartment();
    string getPosition();
    // Extra Requests
    void displayRow();
    // Static Functions
    static int getEmployeeCount();
};
