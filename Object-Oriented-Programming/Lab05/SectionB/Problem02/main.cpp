#include <iostream>
#include "Box.h"
using namespace std;

Box compareBoxes(Box b1, Box b2)
{
    if (b1 > b2)
        return b1;
    else
        return b2;
}

int main()
{
    Box b1(2, 3, 4);
    Box b2(4, 4, 2);

    if (b1 > b2)
        cout << "b1 is larger than b2." << endl;
    else if (b2 > b1)
        cout << "b2 is larger than b1." << endl;
    else
        cout << "b1 and b2 have equal volume." << endl;

    Box b3 = compareBoxes(b1, b2);
    cout << "Larger box:" << endl;
    b3.display();

    Box storage[3] = {
        Box(1.0, 2.0, 3.0),
        Box(5.0, 1.0, 1.0),
        Box(2.0, 2.0, 2.0)
    };

    for (int i = 0; i < 3; ++i)
    {
        cout << "Storage[" << i << "]:" << endl;
        storage[i].display();
    }

    int idxLargest = 0;
    for (int i = 1; i < 3; ++i)
    {
        if (storage[i] > storage[idxLargest])
            idxLargest = i;
    }

    cout << "Largest box in storage is at index " << idxLargest << ":" << endl;
    storage[idxLargest].display();

    cout << "Current Box count: " << Box::getBoxCount() << endl;

    return 0;
}
