#include "EBook.h"

EBook::EBook(string t, string a, double mb, string f) : Downloadable(mb), Book(t, a)
{
    format = f;
    cout << "EBook" << endl;
}

EBook::~EBook()
{
    cout << "~EBook" << endl;
}

void EBook::info()
{
    Book::info();
    Downloadable::info();
    cout << "Format: " << format << endl;
}

void EBook::download()
{
    cout << "Downloading " << getTitle() << " (" << getSize() << " MB) as " << format << "..." << endl;
}
