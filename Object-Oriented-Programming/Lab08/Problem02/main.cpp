#include <iostream>
#include "Ship.h"
#include "CruiseShip.h"
#include "CargoShip.h"
using namespace std;

int main()
{
    Ship* ships[4] = {
        new Ship("USS Voyager", "1995"),
        new CruiseShip("Ocean King", "2018", 30000),
        new CargoShip("Pringles", "2020", 60),
        new CargoShip("Ever Given", "2005", 1000000)
    };

    for (int i = 0; i < 4; i++)
    {
        cout << "Ship " << i + 1 << " Info:" << endl;
        ships[i]->print();
        cout << endl;
    }

    for (int i = 0; i < 4; i++)
    {
        delete ships[i];
    }

    return 0;
}
