#include "Employee.h"

int Employee::employeeCount = 0;

Employee::Employee()
{
    name = "";
    idNumber = 0;
    department = "";
    position = "";
    ++employeeCount;
}

Employee::Employee(string n, int id, string dept, string pos)
{
    name = n;
    idNumber = id;
    department = dept;
    position = pos;
    ++employeeCount;
}

Employee::Employee(string n, int id)
{
    name = n;
    idNumber = id;
    department = "";
    position = "";
    ++employeeCount;
}

Employee::~Employee()
{
    cout << "Employee object destroyed" << endl;
    --employeeCount;
}

void Employee::setName(string n)
{
    name = n;
}

void Employee::setIdNumber(int id)
{
    idNumber = id;
}

void Employee::setDepartment(string dept)
{
    department = dept;
}

void Employee::setPosition(string pos)
{
    position = pos;
}

string Employee::getName()
{
    return name;
}

int Employee::getIdNumber()
{
    return idNumber;
}

string Employee::getDepartment()
{
    return department;
}

string Employee::getPosition()
{
    return position;
}

void Employee::displayRow()
{
    cout << name << "\t|\t"
         << idNumber << "\t|\t"
         << department << "\t|\t"
         << position << endl;
}

int Employee::getEmployeeCount()
{
    return employeeCount;
}
