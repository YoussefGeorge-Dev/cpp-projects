#include <iostream>
#include "EBook.h"
using namespace std;

int main()
{
    EBook e("Algorithms", "Cormen", 2.5, "PDF");
    cout << "---" << endl;
    e.info();
    e.download();
    cout << "---" << endl;
    e.Book::info();
    e.Downloadable::info();
    cout << "---" << endl;

    return 0;
}
