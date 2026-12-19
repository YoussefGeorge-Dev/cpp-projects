#include "Account.h"

Account::Account(string cn, string an, double ir, string ty)
{
    custName = cn;
    accNum = an;
    interestRate = ir;
    type = ty;
    transactions = new Transaction[100];
    transIndex = 0;
    balance = 0.0;
}

Account::~Account()
{
    delete[] transactions;
}

string Account::getCustName()
{
    return custName;
}

string Account::getAccNum()
{
    return accNum;
}

Transaction* Account::getTransactions()
{
    return transactions;
}

string Account::getType()
{
    return type;
}

double Account::getInterestRate()
{
    return interestRate;
}

double Account::getBalance()
{
    return balance;
}

string Account::toString()
{
    return "Customer name: " + custName + ", Account number: " + accNum + ", Type: " + type + ", Balance: " + to_string(balance);
}
