# Lab 08 Notes — Polymorphism, Virtual Functions, Virtual Destructors & Abstract Classes

## Topics Covered

- Runtime polymorphism through base class pointers (`Base*`)
- `virtual` member functions and dynamic binding (late binding)
- `virtual` destructors and safe polymorphic deletion
- Abstract base classes and pure virtual functions (`= 0`)

---

## Core Concepts

### 1. Static Binding vs. Dynamic Binding (`virtual`)
When calling a method through a base class pointer (`Client* p = &gc;` or `Ship* ships[4]`):
- **Without `virtual` (static / early binding):** The compiler looks only at the **pointer type** (`Client*`) and always calls `Client::withdraw()`, ignoring `GoldClient`.
- **With `virtual` (dynamic / late binding):** C++ inspects the **actual runtime object** at `p` (via the vtable) and calls `GoldClient::withdraw()`.

```cpp
class Client
{
public:
    virtual double calDiscount();
    virtual void withdraw(double amount);
    virtual ~Client();
};
```

> Once a function is marked `virtual` in the base class, it remains `virtual` in all derived classes automatically.

### 2. Virtual Destructors
Whenever a class is intended to be used polymorphically (deleting a derived object through a `Base*` pointer, like `delete ships[i];`), **the base class destructor MUST be `virtual`**:

```cpp
virtual ~Ship();
```

- **With `virtual ~Ship()`:** `delete ships[i]` invokes `~CruiseShip()` first, then `~Ship()` — full cleanup, no leaks.
- **Without `virtual ~Ship()`:** Undefined behavior — only `~Ship()` runs, skipping the derived destructor!

### 3. Abstract Base Classes & Pure Virtual Functions (`= 0`)
A **pure virtual function** has no implementation in the base class and forces every concrete derived class to implement it:

```cpp
class Shape
{
private:
    double area;

public:
    virtual ~Shape();
    virtual void calcArea() = 0; // pure virtual
};
```

- Any class with at least one pure virtual function is an **abstract class**.
- You **cannot instantiate** an abstract class directly (`Shape s;` is a compile error), **but** you can create pointers/references to it (`Shape* ptr = new Circle(5.0);`).
- A derived class that forgets to override a pure virtual function also becomes abstract.

---

## Problems Breakdown

```mermaid
classDiagram
    class Shape {
        <<abstract>>
        -double area
        +calcArea()* void
    }
    Client <|-- GoldClient
    Ship <|-- CruiseShip
    Ship <|-- CargoShip
    Shape <|-- Circle
    Shape <|-- Triangle
```

### [Problem 01 — Client → GoldClient](./Problem01)
- `Client` applies a 10% discount and allows debit-only withdrawals (`amount <= balance`).
- `GoldClient` overrides `calDiscount()` (20% discount) and `withdraw()` (debit first, else credit up to `limit` tracking `borrowedAmount`).
- Demonstrates polymorphism via `Client* p = &gc;`, invoking `GoldClient`'s methods through a `Client*` pointer.

### [Problem 02 — Ship → CruiseShip, CargoShip](./Problem02)
- `Ship` has `virtual void print()` and `virtual ~Ship()`.
- `CruiseShip` overrides `print()` to show name & `maxPassengers`; `CargoShip` overrides `print()` to show name & `cargoCapacity`.
- `Ship* ships[4]` stores dynamically allocated `Ship`, `CruiseShip`, and `CargoShip` objects, prints each polymorphically, and cleans them up with `delete ships[i]`.

### [Problem 03 — Abstract Shape → Circle, Triangle](./Problem03)
- `Shape` is an abstract base class with `virtual void calcArea() = 0`.
- `Circle` implements `calcArea()` (`3.14159 * r * r`) and `Triangle` implements `calcArea()` (`0.5 * base * height`), storing the result via `setArea()`.

---

## Common Pitfalls & Gotchas

- **Deleting a pointer that points to a stack object:** If `Client* p = &gc;`, NEVER call `delete p;` — `gc` lives on the stack and is destroyed automatically when `main()` ends. Only `delete` pointers allocated with `new`.
- **Signature mismatch breaks overriding:** If the base has `virtual void withdraw(double)` and the derived has `void Withdraw(double)` (different capitalization) or wrong parameter type (`int` vs `double`), it does **not** override — it creates a separate function and polymorphism silently fails!
- **Forgetting `virtual` on the base destructor:** Always add `virtual ~Base()` whenever a class has any `virtual` methods.
- **Object slicing:** Polymorphism works through **pointers (`Base*`)** or **references (`Base&`)**, not by-value copies (`Base b = derived;` slices off the derived part).
