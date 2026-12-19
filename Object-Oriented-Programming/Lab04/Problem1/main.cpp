#include <iostream>
#include "Car.h"
using namespace std;
int main() {
    cout << "Live Car objects at start: " << Car::getCarCount() << endl;

    // Create a car with (yearModel, make)
    Car car1(2006, "Porsche");
    cout << "Created car1 (" << car1.getYearModel() << ", " << car1.getMake() << ")\n";
    cout << "Live Car objects: " << Car::getCarCount() << "\n\n";

    // Accelerate by +5, five times
    for (int i = 1; i <= 5; ++i) {
        car1.accelerate();
        cout << "car1 speed after accelerate #" << i << ": " << car1.getSpeed() << endl;
    }

    // Brake -5, five times (never below 0)
    for (int i = 1; i <= 5; ++i) {
        car1.brake();
        cout << "car1 speed after brake #" << i << ": " << car1.getSpeed() << endl;
    }

    // Test the overloaded accelerate(int)
    car1.accelerate(12);
    cout << "car1 speed after accelerate(+12): " << car1.getSpeed() << "\n\n";

    // Use default constructor, then set fields
    Car car2;
    car2.setYearModel(2015);
    car2.setMake("Toyota");
    car2.setSpeed(30);
    cout << "car2 -> (" << car2.getYearModel() << ", " << car2.getMake()
        << "), speed=" << car2.getSpeed() << endl;

    cout << "\nLive Car objects before exiting main: " << Car::getCarCount() << endl;

    Car car3 = car1; //copying the car1 object to car3 object using the default copy constructor
                     //note that when copying an object neither the default constructor nor the parameterized constructor is being called
                     //thats why the carCounter is = 2 even though we have 3 objects
    cout << "car3 -> (" << car3.getYearModel() << ", " << car3.getMake()
        << "), speed=" << car3.getSpeed() << endl;

    cout << "\nLive Car objects before exiting main: " << Car::getCarCount() << endl; //notice that we can call static member variables witout using specific object

    return 0;
}
