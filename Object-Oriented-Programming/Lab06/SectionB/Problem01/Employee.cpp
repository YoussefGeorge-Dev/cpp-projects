#include "Employee.h"

Employee::Employee()
{
    cout << "Employee default constructor called" << endl;
    name = "";
    id = 0;
    hireDate = "";
}

Employee::Employee(string n, int i, string hd)
{
    cout << "Employee parameterized constructor called" << endl;
    name = n;
    id = i;
    hireDate = hd;
}

Employee::~Employee()
{
    cout << "Employee destructor called" << endl;
}

void Employee::setName(string n)
{
    name = n;
}

void Employee::setId(int i)
{
    id = i;
}

void Employee::setHireDate(string hd)
{
    hireDate = hd;
}

string Employee::getName()
{
    return name;
}

int Employee::getId()
{
    return id;
}

string Employee::getHireDate()
{
    return hireDate;
}

void Employee::displayInfo()
{
    cout << "Name: " << name << endl;
    cout << "Employee number: " << id << endl;
    cout << "Hire date: " << hireDate << endl;
}
