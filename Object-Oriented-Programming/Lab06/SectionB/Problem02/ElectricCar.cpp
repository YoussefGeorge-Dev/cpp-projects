#include "ElectricCar.h"

ElectricCar::ElectricCar(string b, int d, int kwh) : Car(b, d)
{
    batteryKWh = kwh;
    cout << "ElectricCar constructor (battery: " << batteryKWh << " kWh)" << endl;
}

ElectricCar::~ElectricCar()
{
    cout << "ElectricCar destructor" << endl;
}
