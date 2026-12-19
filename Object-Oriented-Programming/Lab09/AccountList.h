#pragma once
#include <iostream>
#include <string>
#include "Account.h"
#include "ChequeAccount.h"
#include "SavingsAccount.h"
using namespace std;

class AccountList
{
private:
    Account** accounts;
    int count;
    int capacity;

    Account* findAccount(string an);

public:
    // Constructor
    AccountList(int num);
    // Destructor
    ~AccountList();
    // Operations
    bool addAccount(Account* a);
    double totalBalance();
    void doInterestCalculations();
    // Extra Requests
    string toString();
    string customersWithHighestPoints();
};
