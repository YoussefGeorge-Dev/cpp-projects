#include <iostream>
#include "ProductionWorker.h"
using namespace std;

int main()
{
    ProductionWorker pw("Youssef", 89657, "5/6/2020", 2, 18.5);
    cout << endl;
    pw.displayWorkerInfo();
    cout << endl;

    Employee emp1("Yassin", 97568, "8/9/2021");
    cout << endl;
    emp1.displayInfo();
    cout << endl;

    return 0;
}
