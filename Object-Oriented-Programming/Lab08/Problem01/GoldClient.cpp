#include "GoldClient.h"

GoldClient::GoldClient() : Client()
{
    limit = 0.0;
    borrowedAmount = 0.0;
}

GoldClient::GoldClient(string n, int i, double r, double b, double l, double ba) : Client(n, i, r, b)
{
    limit = l;
    borrowedAmount = ba;
}

GoldClient::~GoldClient()
{
    cout << "Gold Client Derived Class Destructor Invoked!" << endl;
}

void GoldClient::setLimit(double l)
{
    limit = l;
}

void GoldClient::setBorrowedAmount(double ba)
{
    borrowedAmount = ba;
}

double GoldClient::getLimit()
{
    return limit;
}

double GoldClient::getBorrowedAmount()
{
    return borrowedAmount;
}

double GoldClient::calDiscount()
{
    cout << "Discount for GoldClient" << endl;
    setReceipt(getReceipt() * 0.8);
    return getReceipt();
}

void GoldClient::withdraw(double amount)
{
    if (amount <= getBalance())
    {
        setBalance(getBalance() - amount);
        cout << "You have successfully withdrawn the desired amount- As a debit" << endl;
    }
    else if (amount <= limit)
    {
        borrowedAmount = borrowedAmount + amount;
        limit = limit - amount;
        cout << "You have successfully withdrawn the desired amount based on your limit- As a credit" << endl;
    }
    else
        cout << "The limit is exceeded." << endl;
}
