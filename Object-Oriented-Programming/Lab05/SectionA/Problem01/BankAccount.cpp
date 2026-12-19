#include "BankAccount.h"
#include <iomanip>

string BankAccount::bankName = "Default Bank";

BankAccount::BankAccount()
{
    accountNumber = 0;
    ownerName = "";
    balance = 0.0;
}

BankAccount::BankAccount(int accNum, string owner, double bal)
{
    accountNumber = accNum;
    ownerName = owner;
    balance = bal;
}

BankAccount::~BankAccount()
{
    cout << "Bank Account object has been destroyed!" << endl;
}

void BankAccount::setAccountNumber(int number)
{
    accountNumber = number;
}

void BankAccount::setOwnerName(string name)
{
    ownerName = name;
}

void BankAccount::setBalance(double amount)
{
    balance = amount;
}

int BankAccount::getAccountNumber()
{
    return accountNumber;
}

string BankAccount::getOwnerName()
{
    return ownerName;
}

double BankAccount::getBalance()
{
    return balance;
}

void BankAccount::deposit(double amount)
{
    if (amount > 0)
        balance += amount;
    else
        cout << "Deposit failed: invalid amount." << endl;
}

void BankAccount::withdraw(double amount)
{
    if (amount > 0 && amount <= balance)
        balance -= amount;
    else
        cout << "Withdraw failed: invalid amount or insufficient funds." << endl;
}

void BankAccount::displayInfo()
{
    cout << "Bank: " << bankName << endl;
    cout << "Account Number: " << accountNumber << endl;
    cout << "Owner: " << ownerName << endl;
    cout << "Balance: " << fixed << setprecision(2) << balance << endl;
}

void BankAccount::setBankName(string name)
{
    bankName = name;
}

string BankAccount::getBankName()
{
    return bankName;
}
