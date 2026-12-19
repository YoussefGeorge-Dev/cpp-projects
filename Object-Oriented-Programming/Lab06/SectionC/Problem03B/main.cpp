#include <iostream>
#include "Car.h"
using namespace std;

int main()
{
    Car car1("Mustang", "Ford", 450, "V8");
    cout << endl;
    car1.printCarInfo();

    return 0;
}
