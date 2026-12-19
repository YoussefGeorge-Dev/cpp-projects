#pragma once
#include <iostream>
#include <string>
#include "Transaction.h"
using namespace std;

class Account
{
private:
    string custName;
    string accNum;
    double interestRate;
    string type;

protected:
    int transIndex;
    double balance;
    Transaction* transactions;

public:
    // Constructor
    Account(string cn, string an, double ir, string ty);
    // Destructor
    virtual ~Account();
    // Getters
    string getCustName();
    string getAccNum();
    Transaction* getTransactions();
    string getType();
    double getInterestRate();
    double getBalance();
    // Extra Requests
    virtual string toString();
    // Pure Virtual Functions
    virtual void transaction(double amt) = 0;
    virtual void calcInterest() = 0;
};
