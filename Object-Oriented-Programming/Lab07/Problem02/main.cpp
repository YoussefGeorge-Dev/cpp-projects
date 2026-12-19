#include <iostream>
#include "ChefWaiter.h"
using namespace std;

int main()
{
    Chef c("Omar", 1, 40, 25);
    Waiter w("Mona", 2, 8, 120);
    ChefWaiter cw("Sam", 3, 10, 25, 4, 60);

    cout << "----- Payroll -----" << endl;
    c.print();
    cout << " [Chef]        pay = " << c.calcPay() << endl;
    w.print();
    cout << " [Waiter]      pay = " << w.calcPay() << endl;
    cw.print();
    cout << " [Chef+Waiter] pay = " << cw.calcPay() << endl;
    cout << "Total payroll = " << c.calcPay() + w.calcPay() + cw.calcPay() << endl;
    cout << "Name of cw: " << cw.getName() << endl;

    return 0;
}
