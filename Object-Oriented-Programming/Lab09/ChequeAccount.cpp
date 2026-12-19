#include "ChequeAccount.h"

ChequeAccount::ChequeAccount(string cn, string an, double ir, double od) : Account(cn, an, ir, "Cheque")
{
    overdraft = od;
}

double ChequeAccount::getOverdraft()
{
    return overdraft;
}

void ChequeAccount::transaction(double amt)
{
    if (transIndex >= 100)
        return;

    if (amt < 0)
    {
        if (balance + amt >= -overdraft)
        {
            balance += amt;
            transactions[transIndex] = Transaction("Withdrawal", amt);
            transIndex++;
        }
        else
            cout << "Warning! Withdrawal exceeds overdraft limit." << endl;
    }
    else if (amt > 0)
    {
        balance += amt;
        transactions[transIndex] = Transaction("Deposit", amt);
        transIndex++;
    }
}

void ChequeAccount::calcInterest()
{
    if (balance < 0 && transIndex < 100)
    {
        double interest = (-balance) * (getInterestRate() / 100.0) * (1.0 / 12.0);
        balance -= interest;
        transactions[transIndex] = Transaction("Interest", -interest);
        transIndex++;
    }
}

string ChequeAccount::toString()
{
    return Account::toString() + ", Overdraft: " + to_string(overdraft) + "\n";
}
