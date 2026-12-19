#pragma once
#include "Account.h"

class ChequeAccount : public Account
{
private:
    double overdraft;

public:
    // Constructor
    ChequeAccount(string cn, string an, double ir, double od);
    // Getters
    double getOverdraft();
    // Operations
    void transaction(double amt);
    void calcInterest();
    // Extra Requests
    string toString();
};
