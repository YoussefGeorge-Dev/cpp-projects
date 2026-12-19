# Lab 09 Notes — Case Study: Bank Account System

## Topics Covered

- Combining all major OOP pillars in a single multi-class architecture:
  - Encapsulation & multi-file design (5 classes + driver)
  - Abstract base classes & pure virtual functions (`Account`)
  - Inheritance & polymorphism (`ChequeAccount`, `SavingsAccount`)
  - Composition (`Account` owns a dynamic `Transaction` array)
  - Container management (`AccountList` holds polymorphic `Account**` pointer array)
  - Dynamic memory management and leak-free destruction

---

## Architecture Overview

![Lab 09 BankAccount System UML](../assets/lab09-bankaccount-uml.svg)

| Class | Role | Key Members |
|---|---|---|
| [`Transaction`](./Transaction.h) | Value record of a single account event | `type` (`"Deposit"`, `"Withdrawal"`, `"Interest"`), `amount`, `toString()` |
| [`Account`](./Account.h) | Abstract base class for all accounts | `custName`, `accNum`, `interestRate`, `type`; `protected`: `balance`, `transactions`, `transIndex`; pure virtual `transaction(double)` & `calcInterest()`; virtual `toString()` & `~Account()` |
| [`ChequeAccount`](./ChequeAccount.h) | Account with overdraft protection | `overdraft`; allows balance down to `-overdraft`; charges monthly interest when `balance < 0` |
| [`SavingsAccount`](./SavingsAccount.h) | Interest-bearing account with reward points | `minIntEarnedForPoints` (`10.0`), `points`; forbids negative balance; earns monthly interest and awards `(int)interest` points when `interest > minIntEarnedForPoints` |
| [`AccountList`](./AccountList.h) | Polymorphic container managing accounts | `Account** accounts`, `count`, `capacity`; `addAccount()` (rejects duplicates), `totalBalance()`, `doInterestCalculations()`, `toString()`, `customersWithHighestPoints()`, private `findAccount()` |

---

## Core Patterns (General Syntax → Example)

### 1. Dynamic Array of Polymorphic Pointers (`Base**`)

**General Syntax:**
```cpp
// Allocation in container constructor
Base** items = new Base*[capacity];
items[count++] = new Derived(args);

// Polymorphic loop
for (int i = 0; i < count; i++)
    items[i]->virtualMethod();

// Cleanup in container destructor (requires virtual ~Base())
for (int i = 0; i < count; i++)
    delete items[i];
delete[] items;
```

**Example ([AccountList.cpp](./AccountList.cpp)):**
```cpp
AccountList::AccountList(int num)
{
    accounts = new Account*[num];
    count = 0;
    capacity = num;
}

void AccountList::doInterestCalculations()
{
    for (int i = 0; i < count; i++)
    {
        accounts[i]->calcInterest();
    }
}

AccountList::~AccountList()
{
    for (int i = 0; i < count; i++)
    {
        delete accounts[i];
    }
    delete[] accounts;
}
```

### 2. Extending a Base Method (`Base::method()`)

**General Syntax:**
```cpp
string Derived::toString()
{
    return Base::toString() + ", extra: " + to_string(extraField);
}
```

**Example ([ChequeAccount.cpp](./ChequeAccount.cpp) & [SavingsAccount.cpp](./SavingsAccount.cpp)):**
```cpp
string ChequeAccount::toString()
{
    return Account::toString() + ", Overdraft: " + to_string(overdraft) + "\n";
}

string SavingsAccount::toString()
{
    return Account::toString() + ", Points: " + to_string(points) + "\n";
}
```

### 3. Dynamic Composition Cleanup (`new[]` / `delete[]`)

**General Syntax:**
```cpp
// In owner constructor
partArr = new Part[MAX_SIZE];

// In owner virtual destructor
delete[] partArr;
```

**Example ([Account.cpp](./Account.cpp)):**
```cpp
Account::Account(string cn, string an, double ir, string ty)
{
    transactions = new Transaction[100];
    transIndex = 0;
    balance = 0.0;
}

Account::~Account()
{
    delete[] transactions;
}
```

---

## Key Business Rules & Formulas

1. **Transactions (`transaction(double amt)`):**
   - `amt > 0` → **Deposit** (adds to `balance`, records `"Deposit"`).
   - `amt < 0` → **Withdrawal** (subtracts from `balance` if allowed, records `"Withdrawal"`):
     - `ChequeAccount`: allowed if `balance + amt >= -overdraft`.
     - `SavingsAccount`: allowed if `balance + amt >= 0`.
2. **Monthly Interest (`calcInterest()`):**
   - Formula: `interest = |balance| * (interestRate / 100.0) * (1.0 / 12.0)`.
   - `ChequeAccount`: charged only when `balance < 0`, **deducted** from `balance` (can exceed overdraft), recorded as `"Interest"`.
   - `SavingsAccount`: earned when `balance > 0`, **added** to `balance`, recorded as `"Interest"`.
3. **Reward Points (`SavingsAccount`):**
   - If calculated monthly `interest > minIntEarnedForPoints` (default `10.0`), award `(int)interest` points.
   - Example: `balance = 3000.0`, `rate = 5%` → `3000 * 5/100 * 1/12 = 12.50` → `12` points.
4. **Duplicate Account Prevention (`AccountList::addAccount`):**
   - Uses private `findAccount(accNum)` to reject duplicate account numbers; caller deletes rejected pointers.
5. **Highest Points (`customersWithHighestPoints`):**
   - Returns comma-separated savings customer names with highest points (`> 0`), or `"None"`.

---

## Common Pitfalls & Gotchas

- **Sign error on `ChequeAccount` interest:** When `balance` is negative (e.g. `-500`), computing `balance * rate` gives a negative number; `balance -= negative` accidentally *adds* money! Take `-balance` first, then subtract `interest`.
- **Integer division trap:** `1 / 12` evaluates to `0` in C++. Always write `1.0 / 12.0`.
- **Returning inside a loop in `AccountList::toString()`:** Accumulate into a `string result` across all accounts before returning, rather than returning on index `0`.
- **Forgetting `virtual` on `Account::toString()` or `~Account()`:** Without `virtual`, `accounts[i]->toString()` prints only base fields and `delete accounts[i]` risks undefined behavior.
