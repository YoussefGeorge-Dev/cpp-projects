#include <iostream>
#include "Car.h"
using namespace std;

int main()
{
    cout << "Live Car objects at start: " << Car::getCarCount() << endl;

    Car car1(2006, "Porsche");
    cout << "Created car1 (" << car1.getYearModel() << ", " << car1.getMake() << ")" << endl;
    cout << "Live Car objects: " << Car::getCarCount() << endl << endl;

    for (int i = 1; i <= 5; ++i)
    {
        car1.accelerate();
        cout << "car1 speed after accelerate #" << i << ": " << car1.getSpeed() << endl;
    }

    for (int i = 1; i <= 5; ++i)
    {
        car1.brake();
        cout << "car1 speed after brake #" << i << ": " << car1.getSpeed() << endl;
    }

    car1.accelerate(12);
    cout << "car1 speed after accelerate(+12): " << car1.getSpeed() << endl << endl;

    Car car2;
    car2.setYearModel(2015);
    car2.setMake("Toyota");
    car2.setSpeed(30);
    cout << "car2 -> (" << car2.getYearModel() << ", " << car2.getMake()
         << "), speed=" << car2.getSpeed() << endl;

    cout << endl << "Live Car objects before copying: " << Car::getCarCount() << endl;

    Car car3 = car1;
    cout << "car3 -> (" << car3.getYearModel() << ", " << car3.getMake()
         << "), speed=" << car3.getSpeed() << endl;

    cout << endl << "Live Car objects before exiting main: " << Car::getCarCount() << endl;

    return 0;
}
