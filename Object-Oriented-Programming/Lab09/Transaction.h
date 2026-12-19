#pragma once
#include <iostream>
#include <string>
using namespace std;

class Transaction
{
private:
    string type;
    double amount;

public:
    // Constructors
    Transaction();
    Transaction(string ty, double amt);
    // Getters
    string getType();
    double getAmount();
    // Extra Requests
    string toString();
};
