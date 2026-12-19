#include "Downloadable.h"

Downloadable::Downloadable(double mb)
{
    sizeMB = mb;
    cout << "Downloadable(" << sizeMB << ")" << endl;
}

Downloadable::~Downloadable()
{
    cout << "~Downloadable" << endl;
}

double Downloadable::getSize()
{
    return sizeMB;
}

void Downloadable::info()
{
    cout << "Size  : " << sizeMB << " MB" << endl;
}
