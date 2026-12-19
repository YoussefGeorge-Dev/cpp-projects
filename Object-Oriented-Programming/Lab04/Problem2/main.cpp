#include <iostream>
#include "Employee.h"
using namespace std;

int main() {
    cout << "Live Employee objects at start: " << Employee::getEmployeeCount() << "\n\n";

    // Header (tab-separated)
    cout << "Name\t|\tID Number\t|\tDepartment\t|\tPosition\n";

    // 1) Full constructor
    Employee e1("Susan Meyers", 47899, "Accounting", "Vice president");
    e1.displayRow();

    // 2) Partial constructor, then set department & position via mutators
    Employee e2("Mark Jones", 39119);
    e2.setDepartment("IT");
    e2.setPosition("Programmer");
    e2.displayRow();

    // 3) Copy e1 into e3 (uses the default copy constructor), then change name via mutator
    Employee e3 = e1;      // copy-construct
    e3.setName("John Doe");
    e3.displayRow();

    cout << "\nLive Employee objects before exiting main: "
        << Employee::getEmployeeCount() << '\n';

    return 0;
}
