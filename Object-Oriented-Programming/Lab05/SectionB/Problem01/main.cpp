#include <iostream>
#include "Book.h"
using namespace std;

Book getCheaperBook(Book b1, Book b2)
{
    if (b1.getPrice() <= b2.getPrice())
        return b1;
    else
        return b2;
}

int main()
{
    Book b1("The Alchemist", "Paulo Coelho", 250.5);
    Book b2("The Alchemist", "Paulo Coelho", 300.0);

    if (b1 == b2)
        cout << "b1 and b2 represent the same book (title & author equal)." << endl;
    else
        cout << "b1 and b2 are different." << endl;

    Book b3 = getCheaperBook(b1, b2);
    cout << "Cheaper book (b3): " << b3.getTitle() << endl;

    Book library[3] = {
        Book("1984", "George Orwell", 200.0),
        Book("Brave New World", "Aldous Huxley", 180.0),
        Book("The Alchemist", "Paulo Coelho", 250.5)
    };

    for (int i = 0; i < 3; ++i)
    {
        cout << "Library[" << i << "]: " << library[i].getTitle() << endl;
    }

    for (int i = 0; i < 3; ++i)
    {
        for (int j = i + 1; j < 3; ++j)
        {
            if (library[i] == library[j])
            {
                cout << "Duplicate found at indices " << i << " and " << j << ": "
                     << library[i].getTitle() << endl;
            }
        }
    }

    Book* ptr = new Book("1984", "George Orwell", 200.0);
    cout << ptr->getTitle() << endl;

    bool exists = false;
    for (int i = 0; i < 3; ++i)
    {
        if (*ptr == library[i])
        {
            cout << "Dynamically allocated book already exists in the library at index " << i << endl;
            exists = true;
            break;
        }
    }
    if (!exists)
        cout << "Dynamic book is not in the library." << endl;

    delete ptr;

    cout << "Current Book count: " << Book::getBookCount() << endl;

    return 0;
}
