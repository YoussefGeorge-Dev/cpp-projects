#pragma once
#include "Client.h"

class GoldClient : public Client
{
private:
    double limit;
    double borrowedAmount;

public:
    // Constructors
    GoldClient();
    GoldClient(string n, int i, double r, double b, double l, double ba = 0.0);
    // Destructor
    ~GoldClient();
    // Setters
    void setLimit(double l);
    void setBorrowedAmount(double ba);
    // Getters
    double getLimit();
    double getBorrowedAmount();
    // Operations
    double calDiscount();
    void withdraw(double amount);
};
