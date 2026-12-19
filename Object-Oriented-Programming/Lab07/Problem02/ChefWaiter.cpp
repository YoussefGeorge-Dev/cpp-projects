#include "ChefWaiter.h"

ChefWaiter::ChefWaiter(string n, int i, int d, double r, int h, double t)
    : Employee(n, i), Chef(n, i, d, r), Waiter(n, i, h, t)
{
    cout << "ChefWaiter" << endl;
}

double ChefWaiter::calcPay()
{
    return Chef::calcPay() + Waiter::calcPay();
}
