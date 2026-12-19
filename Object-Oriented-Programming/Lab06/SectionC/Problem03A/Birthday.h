#pragma once
#include <iostream>
using namespace std;

class Birthday
{
private:
    int day;
    int month;
    int year;

public:
    // Constructors
    Birthday();
    Birthday(int d, int m, int y);
    // Extra Requests
    void printBirthday();
};
