#include "AccountList.h"

AccountList::AccountList(int num)
{
    accounts = new Account*[num];
    count = 0;
    capacity = num;
}

AccountList::~AccountList()
{
    for (int i = 0; i < count; i++)
    {
        delete accounts[i];
    }
    delete[] accounts;
}

Account* AccountList::findAccount(string an)
{
    for (int i = 0; i < count; i++)
    {
        if (accounts[i]->getAccNum() == an)
            return accounts[i];
    }
    return nullptr;
}

bool AccountList::addAccount(Account* a)
{
    if (count >= capacity)
    {
        cout << "Can't add more accounts." << endl;
        return false;
    }

    if (findAccount(a->getAccNum()) != nullptr)
    {
        cout << "Account number " << a->getAccNum() << " already exists." << endl;
        return false;
    }

    accounts[count] = a;
    count++;
    return true;
}

double AccountList::totalBalance()
{
    double sumBalance = 0.0;
    for (int i = 0; i < count; i++)
    {
        sumBalance += accounts[i]->getBalance();
    }
    return sumBalance;
}

void AccountList::doInterestCalculations()
{
    for (int i = 0; i < count; i++)
    {
        accounts[i]->calcInterest();
    }
}

string AccountList::toString()
{
    string result = "";
    for (int i = 0; i < count; i++)
    {
        result += accounts[i]->toString();
    }
    return result;
}

string AccountList::customersWithHighestPoints()
{
    int maxPoints = 0;
    for (int i = 0; i < count; i++)
    {
        if (accounts[i]->getType() == "Savings")
        {
            SavingsAccount* sa = (SavingsAccount*)accounts[i];
            if (sa->getPoints() > maxPoints)
                maxPoints = sa->getPoints();
        }
    }

    if (maxPoints == 0)
        return "None";

    string names = "";
    for (int i = 0; i < count; i++)
    {
        if (accounts[i]->getType() == "Savings")
        {
            SavingsAccount* sa = (SavingsAccount*)accounts[i];
            if (sa->getPoints() == maxPoints)
            {
                if (names != "")
                    names += ", ";
                names += sa->getCustName();
            }
        }
    }
    return names;
}
