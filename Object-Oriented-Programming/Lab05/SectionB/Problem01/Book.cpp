#include "Book.h"

int Book::BookCount = 0;

Book::Book()
{
    title = "";
    author = "";
    price = 0.0;
    ++BookCount;
}

Book::Book(string t, string a, double p)
{
    title = t;
    author = a;
    price = p;
    ++BookCount;
}

Book::~Book()
{
    cout << "Book object destroyed" << endl;
    --BookCount;
}

void Book::setTitle(string t)
{
    title = t;
}

void Book::setAuthor(string a)
{
    author = a;
}

void Book::setPrice(double p)
{
    price = p;
}

string Book::getTitle()
{
    return title;
}

string Book::getAuthor()
{
    return author;
}

double Book::getPrice()
{
    return price;
}

bool Book::operator==(Book& other)
{
    return (title == other.title) && (author == other.author);
}

int Book::getBookCount()
{
    return BookCount;
}
