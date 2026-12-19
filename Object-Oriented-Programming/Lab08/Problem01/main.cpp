#include <iostream>
#include "GoldClient.h"
using namespace std;

int main()
{
    Client c("Sarah", 9867, 980.5, 11500);
    cout << c.calDiscount() << endl;
    c.withdraw(11000);
    c.withdraw(580);

    GoldClient gc("Moaz", 8965, 980.75, 11500, 5000);
    cout << gc.calDiscount() << endl;
    gc.withdraw(11000);
    gc.withdraw(580);

    cout << endl;
    Client* p = &gc;
    cout << p->calDiscount() << endl;
    p->withdraw(600);

    return 0;
}
