#pragma once
#include "Employee.h"

class Chef : virtual public Employee
{
protected:
    int dishes;
    double ratePerDish;

public:
    // Constructor
    Chef(string n, int i, int d, double r);
    // Calculate Pay
    double calcPay();
};
