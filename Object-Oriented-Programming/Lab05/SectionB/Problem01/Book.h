#pragma once
#include <iostream>
#include <string>
using namespace std;

class Book
{
private:
    string title;
    string author;
    double price;
    static int BookCount;

public:
    // Constructors
    Book();
    Book(string t, string a, double p);
    // Destructor
    ~Book();
    // Setters
    void setTitle(string t);
    void setAuthor(string a);
    void setPrice(double p);
    // Getters
    string getTitle();
    string getAuthor();
    double getPrice();
    // Operator Overloading
    bool operator==(Book& other);
    // Static Functions
    static int getBookCount();
};
