#pragma once
#include "Chef.h"
#include "Waiter.h"

class ChefWaiter : public Chef, public Waiter
{
public:
    // Constructor
    ChefWaiter(string n, int i, int d, double r, int h, double t);
    // Calculate Pay
    double calcPay();
};
