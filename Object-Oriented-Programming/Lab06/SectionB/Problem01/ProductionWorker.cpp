#include "ProductionWorker.h"

ProductionWorker::ProductionWorker()
{
    cout << "ProductionWorker default constructor called" << endl;
    shift = 0;
    hourlyPayRate = 0.0;
}

ProductionWorker::ProductionWorker(string n, int i, string hd, int s, double rate) : Employee(n, i, hd)
{
    cout << "ProductionWorker parameterized constructor called" << endl;
    shift = s;
    hourlyPayRate = rate;
}

ProductionWorker::~ProductionWorker()
{
    cout << "ProductionWorker destructor called" << endl;
}

void ProductionWorker::setShift(int s)
{
    shift = s;
}

void ProductionWorker::setHourlyPayRate(double rate)
{
    hourlyPayRate = rate;
}

int ProductionWorker::getShift()
{
    return shift;
}

double ProductionWorker::getHourlyPayRate()
{
    return hourlyPayRate;
}

string ProductionWorker::getShiftName()
{
    if (shift == 1)
        return "Day";
    else if (shift == 2)
        return "Night";
    else
        return "Unknown";
}

void ProductionWorker::displayWorkerInfo()
{
    displayInfo();
    cout << "Shift number: " << shift << endl;
    cout << "Pay rate: " << hourlyPayRate << endl;
    cout << "The shift name is: " << getShiftName() << endl;
}
