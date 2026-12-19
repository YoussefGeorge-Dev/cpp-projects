#include <iostream>
#include "Bat.h"
using namespace std;

int main()
{
    Mammal m;
    m.printMDetails();

    Bat b1("Little Brown Bat");
    b1.printMDetails();
    b1.printWDetails();
    b1.fact();
    b1.WingedAnimal::fact();

    return 0;
}
