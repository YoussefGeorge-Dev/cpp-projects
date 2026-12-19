#pragma once
#include "Account.h"

class SavingsAccount : public Account
{
private:
    int points;

public:
    double minIntEarnedForPoints;

    // Constructor
    SavingsAccount(string cn, string an, double ir);
    // Getters
    int getPoints();
    // Operations
    void transaction(double amt);
    void calcInterest();
    // Extra Requests
    string toString();
};
