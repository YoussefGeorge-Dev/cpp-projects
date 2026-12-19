#pragma once
#include "Employee.h"

class ProductionWorker : public Employee
{
private:
    int shift;
    double hourlyPayRate;

public:
    // Constructors
    ProductionWorker();
    ProductionWorker(string n, int i, string hd, int s, double rate);
    // Destructor
    ~ProductionWorker();
    // Setters
    void setShift(int s);
    void setHourlyPayRate(double rate);
    // Getters
    int getShift();
    double getHourlyPayRate();
    string getShiftName();
    // Extra Requests
    void displayWorkerInfo();
};
