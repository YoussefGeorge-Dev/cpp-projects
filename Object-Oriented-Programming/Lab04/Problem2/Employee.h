#pragma once
#include <iostream>
using namespace std;
class Employee
{
private:
    string name;
    int    idNumber;
    string department;
    string position;
    static int EmployeeCount;

public:
    // Constructors / Destructor
    Employee();                                                    // default
    Employee(string name, int idNumber, string department, string position); // full
    Employee(string name, int idNumber);                           // partial
    ~Employee();                                                   // prints a message & --count

    // Accessors
    string getName();
    int    getIdNumber();
    string getDepartment();
    string getPosition();
    static int getEmployeeCount();

    // Mutators
    void setName(string n);
    void setIdNumber(int id);
    void setDepartment(string dept);
    void setPosition(string pos);

    // One row (tab-separated)
    void displayRow();

};

