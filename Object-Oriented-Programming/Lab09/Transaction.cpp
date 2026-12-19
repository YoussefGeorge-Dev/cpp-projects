#include "Transaction.h"

Transaction::Transaction()
{
    type = "";
    amount = 0.0;
}

Transaction::Transaction(string ty, double amt)
{
    type = ty;
    amount = amt;
}

string Transaction::getType()
{
    return type;
}

double Transaction::getAmount()
{
    return amount;
}

string Transaction::toString()
{
    return "type: " + type + ", amount: " + to_string(amount);
}
