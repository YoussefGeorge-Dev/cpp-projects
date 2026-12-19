#include "Chef.h"

Chef::Chef(string n, int i, int d, double r) : Employee(n, i)
{
    dishes = d;
    ratePerDish = r;
    cout << "Chef" << endl;
}

double Chef::calcPay()
{
    return dishes * ratePerDish;
}
