#include <iostream>
#include "Employee.h"
using namespace std;

int main()
{
    cout << "Live Employee objects at start: " << Employee::getEmployeeCount() << endl << endl;

    cout << "Name\t|\tID Number\t|\tDepartment\t|\tPosition" << endl;

    Employee e1("Susan Meyers", 47899, "Accounting", "Vice president");
    e1.displayRow();

    Employee e2("Mark Jones", 39119);
    e2.setDepartment("IT");
    e2.setPosition("Programmer");
    e2.displayRow();

    Employee e3 = e1;
    e3.setName("John Doe");
    e3.displayRow();

    cout << endl << "Live Employee objects before exiting main: "
         << Employee::getEmployeeCount() << endl;

    return 0;
}
