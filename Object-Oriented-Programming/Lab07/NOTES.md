# Lab 07 Notes — Multiple Inheritance, Name Ambiguity & the Diamond Problem

## Topics Covered

- Multiple inheritance syntax (`class Derived : public Base1, public Base2`)
- Base class constructor and destructor order (declaration order vs. initializer list order)
- Name ambiguity and resolving it with `::` or method redefinition
- The Diamond Problem and `virtual` base classes

---

## Core Concepts

### 1. Multiple Inheritance & Constructor Order

**General Syntax:**
```cpp
class Derived : public Base1, public Base2
{
public:
    Derived(Type1 a, Type2 b) : Base1(a), Base2(b)
    {
    }
};
```

**Example ([EBook.h](./Problem03/EBook.h) / [EBook.cpp](./Problem03/EBook.cpp)):**
```cpp
class EBook : public Book, public Downloadable
{
private:
    string format;
public:
    EBook(string t, string a, double mb, string f);
};

// Even if written Downloadable first, Book STILL constructs first!
EBook::EBook(string t, string a, double mb, string f)
    : Downloadable(mb), Book(t, a)
{
    format = f;
}
```

- **Constructor order** always follows the **class declaration's base list** (`Book` then `Downloadable`), **not** the initializer list.
- **Destructor order** is the exact reverse: `~EBook` → `~Downloadable` → `~Book`.

### 2. Name Ambiguity & Resolution (`::` or Redefinition)

**General Syntax:**
```cpp
// Fix 1: Qualify call with scope resolution operator ::
obj.Base1::method();
obj.Base2::method();

// Fix 2: Redefine in Derived and delegate
void Derived::method()
{
    Base1::method();
    Base2::method();
}
```

**Example ([Bat.cpp](./Problem01/Bat.cpp) & [EBook.cpp](./Problem03/EBook.cpp)):**
```cpp
// Calling hidden base version from main()
b1.fact();                 // Bat::fact()
b1.WingedAnimal::fact();   // WingedAnimal::fact()

// Redefining ambiguous info() in EBook
void EBook::info()
{
    Book::info();
    Downloadable::info();
    cout << "Format: " << format << endl;
}
```

### 3. The Diamond Problem & Virtual Base Classes

**General Syntax:**
```cpp
class Top { ... };
class Middle1 : virtual public Top { ... };
class Middle2 : virtual public Top { ... };

class Bottom : public Middle1, public Middle2
{
public:
    // Most derived class constructs the single shared Top directly
    Bottom(Type t, Type m1, Type m2)
        : Top(t), Middle1(t, m1), Middle2(t, m2)
    {
    }
};
```

**Example ([ChefWaiter.h](./Problem02/ChefWaiter.h) / [ChefWaiter.cpp](./Problem02/ChefWaiter.cpp)):**
```cpp
class Chef : virtual public Employee { ... };
class Waiter : virtual public Employee { ... };

class ChefWaiter : public Chef, public Waiter
{
public:
    ChefWaiter(string n, int i, int d, double r, int h, double t);
    double calcPay();
};

ChefWaiter::ChefWaiter(string n, int i, int d, double r, int h, double t)
    : Employee(n, i), Chef(n, i, d, r), Waiter(n, i, h, t)
{
    cout << "ChefWaiter" << endl;
}

double ChefWaiter::calcPay()
{
    return Chef::calcPay() + Waiter::calcPay();
}
```

Key rules of virtual base classes:
- Only **one shared copy** of `Employee` exists inside `ChefWaiter`.
- The **most derived class** (`ChefWaiter`) calls `Employee(n, i)` directly; the `Employee(...)` calls inside `Chef` and `Waiter` are **ignored**.
- If `ChefWaiter` omits `Employee(...)`, the virtual base's **default constructor** runs instead.
- `virtual` inheritance only removes duplicate copies of `Employee` — sibling collisions (like `Chef::calcPay()` vs `Waiter::calcPay()`) still require redefinition or `::`.

---

## Problems Breakdown

```mermaid
classDiagram
    Mammal <|-- Bat
    WingedAnimal <|-- Bat
    Employee <|-- Chef : virtual public
    Employee <|-- Waiter : virtual public
    Chef <|-- ChefWaiter
    Waiter <|-- ChefWaiter
    Book <|-- EBook
    Downloadable <|-- EBook
```

### [Problem 01 — Mammal & WingedAnimal → Bat](./Problem01)
- Multiple inheritance from two unrelated bases (`Mammal`, `WingedAnimal`).
- `Bat` redefines `fact()`, and `main()` demonstrates calling both `b1.fact()` and the hidden base version via `b1.WingedAnimal::fact()`.

### [Problem 02 — Employee → Chef, Waiter → ChefWaiter](./Problem02)
- Classic diamond hierarchy solved with `virtual public Employee`.
- `ChefWaiter` directly invokes `Employee(n, i)` first, printing `Employee(Sam)` only once, then `Chef`, `Waiter`, `ChefWaiter`.
- `ChefWaiter::calcPay()` resolves `Chef`/`Waiter` ambiguity by summing `Chef::calcPay() + Waiter::calcPay()`.

### [Problem 03 — Book & Downloadable → EBook](./Problem03)
- Demonstrates that base class declaration order (`Book`, then `Downloadable`) overrides reverse initializer list order (`: Downloadable(mb), Book(t, a)`).
- Redefines `info()` to call `Book::info()` and `Downloadable::info()` before printing `Format`.

---

## Quick Theory Review (Sections A, B & Exit Questions)

- **Can we instantiate normal base classes?** Yes (e.g., `Mammal m;`), unless the base class is abstract.
- **Two ways to handle the diamond problem:**
  1. Scope resolution (`cw.Chef::getName()`) — resolves syntax, **two copies still exist**.
  2. Virtual base classes (`virtual public Employee`) — **removes the extra copy** (one shared copy).
- **Access specifiers quick check (`Phone : public Device`, `Laptop : protected Device`, `Tablet : private Device`):**
  - `private` base members are never accessible in any derived class.
  - `protected` inheritance turns base `public` members into `protected` (so `l.brand` fails in `main`).
  - `private` inheritance turns base `public`/`protected` members into `private` (usable inside `Tablet::test()`, inaccessible in `main`).
- **Exit Question 1 (`class X : public A, public B`):** Constructors `A, B, X`; Destructors `X, B, A`.
- **Exit Question 2 (setting ambiguous `count` in both bases):** `d.B1::count = 0;` and `d.B2::count = 0;`.

---

## Common Pitfalls & Gotchas

- **Forgetting to call the virtual base constructor in the most derived class:** Silently falls back to the virtual base's default constructor (or fails to compile if no default constructor exists).
- **Expecting initializer list order to control base construction:** Compilers always follow the base class declaration list order (and `-Wall` warns with `-Wreorder`).
- **Assuming `virtual` fixes non-base name collisions:** Methods defined separately in sibling bases (like `Chef::calcPay()` and `Waiter::calcPay()`) still require redefinition or `::`.
