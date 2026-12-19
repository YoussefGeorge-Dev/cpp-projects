#include "Client.h"

Client::Client()
{
    name = "";
    id = 0;
    receipt = 0.0;
    balance = 0.0;
}

Client::Client(string n, int i, double r, double b)
{
    name = n;
    id = i;
    receipt = r;
    balance = b;
}

Client::~Client()
{
    cout << "Client Base Class Destructor Invoked!" << endl;
}

void Client::setName(string n)
{
    name = n;
}

void Client::setId(int i)
{
    id = i;
}

void Client::setReceipt(double r)
{
    receipt = r;
}

void Client::setBalance(double b)
{
    balance = b;
}

string Client::getName()
{
    return name;
}

int Client::getId()
{
    return id;
}

double Client::getReceipt()
{
    return receipt;
}

double Client::getBalance()
{
    return balance;
}

double Client::calDiscount()
{
    cout << "Discount for Client" << endl;
    receipt = receipt * 0.9;
    return receipt;
}

void Client::withdraw(double amount)
{
    if (amount <= balance)
    {
        balance = balance - amount;
        cout << "You have successfully withdrawn the desired amount- As a debit" << endl;
    }
    else
        cout << "Insufficient Balance" << endl;
}
