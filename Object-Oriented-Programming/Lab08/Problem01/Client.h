#pragma once
#include <iostream>
#include <string>
using namespace std;

class Client
{
private:
    string name;
    int id;
    double receipt;
    double balance;

public:
    // Constructors
    Client();
    Client(string n, int i, double r, double b);
    // Destructor
    virtual ~Client();
    // Setters
    void setName(string n);
    void setId(int i);
    void setReceipt(double r);
    void setBalance(double b);
    // Getters
    string getName();
    int getId();
    double getReceipt();
    double getBalance();
    // Operations
    virtual double calDiscount();
    virtual void withdraw(double amount);
};
