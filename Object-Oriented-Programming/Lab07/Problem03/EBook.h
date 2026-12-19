#pragma once
#include <iostream>
#include <string>
#include "Book.h"
#include "Downloadable.h"
using namespace std;

class EBook : public Book, public Downloadable
{
private:
    string format;

public:
    // Constructor
    EBook(string t, string a, double mb, string f);
    // Destructor
    ~EBook();
    // Extra Requests
    void info();
    void download();
};
