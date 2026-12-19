#include <iostream>
#include "AccountList.h"
using namespace std;

int main()
{
    AccountList accList(10);

    Account* ac1 = new ChequeAccount("Ahmed", "0001", 5.0, 1000.0);
    accList.addAccount(ac1);
    ac1->transaction(500);
    ac1->transaction(800);

    Account* ac2 = new ChequeAccount("Lina", "0002", 5.0, 1000.0);
    accList.addAccount(ac2);
    ac2->transaction(500);
    ac2->transaction(300);
    ac2->transaction(-200);

    Account* ac3 = new SavingsAccount("Mohamed", "0003", 7.0);
    accList.addAccount(ac3);
    ac3->transaction(3000);

    Account* ac4 = new SavingsAccount("Mariam", "0004", 7.0);
    accList.addAccount(ac4);
    ac4->transaction(500);

    Account* ac5 = new ChequeAccount("Karim", "0005", 5.0, 1000.0);
    accList.addAccount(ac5);
    ac5->transaction(-500);

    Account* ac6 = new SavingsAccount("Belal", "0006", 8.0);
    accList.addAccount(ac6);
    ac6->transaction(10000);

    Account* dup = new SavingsAccount("Duplicate", "0001", 5.0);
    if (!accList.addAccount(dup))
        delete dup;

    accList.doInterestCalculations();

    cout << accList.toString();
    cout << "Highest points customer(s): " << accList.customersWithHighestPoints() << endl;
    cout << "Total balance of all accounts is: " << accList.totalBalance() << endl;

    return 0;
}
