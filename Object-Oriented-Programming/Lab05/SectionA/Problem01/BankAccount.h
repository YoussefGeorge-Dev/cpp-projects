#pragma once
#include <iostream>
#include <string>
using namespace std;

class BankAccount
{
private:
    int accountNumber;
    string ownerName;
    double balance;
    static string bankName;

public:
    // Constructors
    BankAccount();
    BankAccount(int accNum, string owner, double bal);
    // Destructor
    ~BankAccount();
    // Setters
    void setAccountNumber(int number);
    void setOwnerName(string name);
    void setBalance(double amount);
    // Getters
    int getAccountNumber();
    string getOwnerName();
    double getBalance();
    // Operations
    void deposit(double amount);
    void withdraw(double amount);
    void displayInfo();
    // Static Functions
    static void setBankName(string name);
    static string getBankName();
};
