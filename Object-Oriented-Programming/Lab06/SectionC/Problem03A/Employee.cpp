#include "Employee.h"

Employee::Employee()
{
    name = "";
    id = 0;
}

Employee::Employee(string n, int i, Birthday bd)
{
    name = n;
    id = i;
    dateOfBirth = bd;
}

void Employee::printInfo()
{
    cout << "The employee name is: " << name << endl;
    cout << "and his birthday is on: ";
    dateOfBirth.printBirthday();
}
