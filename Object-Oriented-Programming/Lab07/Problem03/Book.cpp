#include "Book.h"

Book::Book(string t, string a)
{
    title = t;
    author = a;
    cout << "Book(" << title << ")" << endl;
}

Book::~Book()
{
    cout << "~Book" << endl;
}

string Book::getTitle()
{
    return title;
}

void Book::info()
{
    cout << "Title : " << title << " by " << author << endl;
}
