#include <iostream>
#include "Circle.h"
#include "Triangle.h"
using namespace std;

int main()
{
    Circle c(5.0);
    cout << "Circle area: " << c.getArea() << endl;

    Triangle t(5.0, 10.0);
    cout << "Triangle area: " << t.getArea() << endl;

    return 0;
}
