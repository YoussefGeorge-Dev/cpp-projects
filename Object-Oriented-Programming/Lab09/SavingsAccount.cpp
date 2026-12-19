#include "SavingsAccount.h"

SavingsAccount::SavingsAccount(string cn, string an, double ir) : Account(cn, an, ir, "Savings")
{
    minIntEarnedForPoints = 10.0;
    points = 0;
}

int SavingsAccount::getPoints()
{
    return points;
}

void SavingsAccount::transaction(double amt)
{
    if (transIndex >= 100)
        return;

    if (amt < 0)
    {
        if (balance + amt >= 0)
        {
            balance += amt;
            transactions[transIndex] = Transaction("Withdrawal", amt);
            transIndex++;
        }
        else
            cout << "Warning! Insufficient balance." << endl;
    }
    else if (amt > 0)
    {
        balance += amt;
        transactions[transIndex] = Transaction("Deposit", amt);
        transIndex++;
    }
}

void SavingsAccount::calcInterest()
{
    if (balance > 0 && transIndex < 100)
    {
        double interest = balance * (getInterestRate() / 100.0) * (1.0 / 12.0);
        balance += interest;
        transactions[transIndex] = Transaction("Interest", interest);
        transIndex++;

        if (interest > minIntEarnedForPoints)
            points += (int)interest;
    }
}

string SavingsAccount::toString()
{
    return Account::toString() + ", Points: " + to_string(points) + "\n";
}
