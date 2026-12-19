# Lab 09 Notes — Case Study: Bank Account System

## Topics Covered

- Combining all major OOP pillars in a single multi-class architecture:
  - Encapsulation & multi-file design (5 classes + driver)
  - Abstract base classes & pure virtual functions (`Account`)
  - Inheritance & polymorphism (`ChequeAccount`, `SavingsAccount`)
  - Composition (`Account` owns a dynamic `Transaction` array)
  - Aggregation / container management (`AccountList` holds polymorphic `Account*` array)
  - Dynamic memory management and leak-free destruction

---

## Architecture Overview

```text
AccountList  ◇──>  Account* (abstract)  ◆──>  Transaction[]
                       ▲
          ┌────────────┴────────────┐
    ChequeAccount             SavingsAccount
```

| Class | Role | Key Members |
|---|---|---|
| [`Transaction`](./Transaction.h) | Value record of a single account event | `type` (`"Deposit"`, `"Withdrawal"`, `"Interest"`), `amount`, `toString()` |
| [`Account`](./Account.h) | Abstract base class for all accounts | `custName`, `accNum`, `interestRate`, `type`; `protected`: `balance`, `transactions`, `transIndex`; pure virtual `transaction(double)` & `calcInterest()`; virtual `toString()` & `~Account()` |
| [`ChequeAccount`](./ChequeAccount.h) | Account with overdraft protection | `overdraft`; allows balance down to `-overdraft`; charges monthly interest when `balance < 0` |
| [`SavingsAccount`](./SavingsAccount.h) | Interest-bearing account with reward points | `minIntEarnedForPoints` (`10.0`), `points`; forbids negative balance; earns monthly interest and awards `(int)interest` points when `interest > minIntEarnedForPoints` |
| [`AccountList`](./AccountList.h) | Polymorphic container managing accounts | `Account** accounts`, `count`, `capacity`; `addAccount()` (rejects duplicates), `totalBalance()`, `doInterestCalculations()`, `toString()`, `customersWithHighestPoints()`, private `findAccount()` |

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
   - Uses private `findAccount(accNum)` to verify no existing account shares the same account number before inserting. Returns `false` if duplicate or full.
5. **Highest Points (`customersWithHighestPoints`):**
   - Scans all `"Savings"` accounts, finds `maxPoints`, and returns all matching customer names (or `"None"` if no savings accounts have points > 0).

---

## Dynamic Memory & Ownership Checklist

Two layers of heap allocation exist in this system:
1. **`Account` owns `Transaction* transactions = new Transaction[100];`**
   - Freed inside `virtual Account::~Account()` via `delete[] transactions;`.
2. **`AccountList` owns `Account** accounts = new Account*[num];` AND every `Account*` added to it**
   - `AccountList::~AccountList()` loops `delete accounts[i];` (which triggers `virtual ~Account()` and frees each account's `transactions` array), then calls `delete[] accounts;`.
   - If `addAccount(ptr)` returns `false` (duplicate or full), the caller must `delete ptr;` because `AccountList` did not take ownership.

---

## Common Pitfalls & Gotchas

- **Sign error on `ChequeAccount` interest:** When `balance` is negative (e.g. `-500`), computing `balance * rate` gives a negative number; doing `balance -= negative` accidentally *adds* money instead of deducting interest! Always take `-balance` (positive magnitude) first, then subtract `interest`.
- **Integer division trap:** Writing `1 / 12` in C++ evaluates to `0`! Always use floating-point literals (`1.0 / 12.0`).
- **Returning inside a loop in `AccountList::toString()`:** Accumulate into a `string result` across all accounts before returning, rather than returning on index `0`.
- **Forgetting `virtual` on `Account::toString()` or `~Account()`:** Without `virtual`, calling `accounts[i]->toString()` prints only the base `Account` fields, and `delete accounts[i]` risks undefined behavior.
