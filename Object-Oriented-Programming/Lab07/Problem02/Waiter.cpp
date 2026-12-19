#include "Waiter.h"

Waiter::Waiter(string n, int i, int h, double t) : Employee(n, i)
{
    hours = h;
    tips = t;
    cout << "Waiter" << endl;
}

double Waiter::calcPay()
{
    return hours * 50 + tips;
}
