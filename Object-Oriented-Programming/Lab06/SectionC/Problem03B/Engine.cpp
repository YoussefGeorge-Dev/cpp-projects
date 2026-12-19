#include "Engine.h"

Engine::Engine()
{
    horsePower = 0;
    type = "";
}

Engine::Engine(int hp, string t)
{
    horsePower = hp;
    type = t;
    cout << "Engine constructor called" << endl;
}

void Engine::printEngineDetails()
{
    cout << horsePower << " HP " << type << endl;
}
