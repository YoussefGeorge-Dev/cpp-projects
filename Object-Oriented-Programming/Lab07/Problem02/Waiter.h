#pragma once
#include "Employee.h"

class Waiter : virtual public Employee
{
protected:
    int hours;
    double tips;

public:
    // Constructor
    Waiter(string n, int i, int h, double t);
    // Calculate Pay
    double calcPay();
};
