#include "Employee.h"
using namespace std;

// define static member
int Employee::EmployeeCount = 0;

// Constructors / Destructor
Employee::Employee() {
    name = "";
    idNumber = 0;
    department = "";
    position = "";
    ++EmployeeCount;
}

Employee::Employee(string n, int id, string dept, string pos) {
    name = n;
    idNumber = id;
    department = dept;
    position = pos;
    ++EmployeeCount;
}

Employee::Employee(string n, int id) {
    name = n;
    idNumber = id;
    department = "";
    position = "";
    ++EmployeeCount;
}

Employee::~Employee() {
    cout << "Employee object destroyed" << endl;
    --EmployeeCount;
}

// Accessors
string Employee::getName() { return name; }
int    Employee::getIdNumber() { return idNumber; }
string Employee::getDepartment() { return department; }
string Employee::getPosition() { return position; }
int    Employee::getEmployeeCount() { return EmployeeCount; }

// Mutators
void Employee::setName(string n) { name = n; }
void Employee::setIdNumber(int id) { idNumber = id; }
void Employee::setDepartment(string dept) { department = dept; }
void Employee::setPosition(string pos) { position = pos; }

// Tab-separated row
void Employee::displayRow() {
    cout << name << "\t|\t"
        << idNumber << "\t|\t"
        << department << "\t|\t"
        << position << endl;
}
