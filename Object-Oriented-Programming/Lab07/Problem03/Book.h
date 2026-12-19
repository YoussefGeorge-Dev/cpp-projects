#pragma once
#include <iostream>
#include <string>
using namespace std;

class Book
{
private:
    string title;
    string author;

public:
    // Constructor
    Book(string t, string a);
    // Destructor
    ~Book();
    // Getters
    string getTitle();
    // Extra Requests
    void info();
};
