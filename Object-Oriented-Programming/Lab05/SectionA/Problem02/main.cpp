#include <iostream>
#include "VideoGame.h"
using namespace std;

int main()
{
    VideoGame g1("Elden Ring", "RPG", 59.99, 9.5);
    VideoGame g2("Stardew Valley", "Simulation", 14.99, 8.8);

    g1.displayDetails();
    cout << endl;
    g2.displayDetails();
    cout << endl;
    cout << "Total games: " << VideoGame::getGameCount() << endl;

    return 0;
}
