# Lab 08 Notes — Polymorphism, Virtual Functions, Virtual Destructors & Abstract Classes

## Topics Covered

- Runtime polymorphism through base class pointers (`Base*`)
- `virtual` member functions and dynamic binding (late binding)
- `virtual` destructors and safe polymorphic deletion
- Abstract base classes and pure virtual functions (`= 0`)

---

## Core Concepts

### 1. Virtual Functions & Runtime Polymorphism

**General Syntax:**
```cpp
// Base.h
class Base
{
public:
    virtual ReturnType action(Type arg);
    virtual ~Base();
};

// Derived.h
class Derived : public Base
{
public:
    ReturnType action(Type arg);   // overrides Base::action
    ~Derived();
};

// Polymorphic call in main()
Base* ptr = &derivedObj;
ptr->action(val);   // resolves to Derived::action at runtime
```

**Example ([Client.h](./Problem01/Client.h) & [Lab08/Problem01/main.cpp](./Problem01/main.cpp)):**
```cpp
class Client
{
public:
    virtual double calDiscount();
    virtual void withdraw(double amount);
    virtual ~Client();
};

// In main()
GoldClient gc("Moaz", 8965, 980.75, 11500, 5000);
Client* p = &gc;
cout << p->calDiscount() << endl;   // calls GoldClient::calDiscount() (20% off)
p->withdraw(600);                   // calls GoldClient::withdraw()
```

- **Without `virtual`:** Static binding calls `Base`'s method based on pointer type alone.
- **With `virtual`:** Dynamic binding calls the actual runtime object's override.

### 2. Virtual Destructors & Polymorphic Arrays

**General Syntax:**
```cpp
Base* arr[N] = {
    new Derived1(args1),
    new Derived2(args2)
};

for (int i = 0; i < N; i++)
{
    arr[i]->print();
    delete arr[i];   // requires virtual ~Base() so ~Derived runs first!
}
```

**Example ([Lab08/Problem02/main.cpp](./Problem02/main.cpp)):**
```cpp
Ship* ships[4] = {
    new Ship("USS Voyager", "1995"),
    new CruiseShip("Ocean King", "2018", 30000),
    new CargoShip("Pringles", "2020", 60),
    new CargoShip("Ever Given", "2005", 1000000)
};

for (int i = 0; i < 4; i++)
{
    ships[i]->print();
    delete ships[i];
}
```

### 3. Abstract Base Classes & Pure Virtual Functions (`= 0`)

**General Syntax:**
```cpp
class AbstractBase
{
public:
    virtual ~AbstractBase();
    virtual ReturnType mustOverride() = 0;   // pure virtual
};

class Concrete : public AbstractBase
{
public:
    ReturnType mustOverride();               // MUST implement
};
```

**Example ([Shape.h](./Problem03/Shape.h) & [Circle.cpp](./Problem03/Circle.cpp)):**
```cpp
class Shape
{
private:
    double area;

public:
    Shape();
    virtual ~Shape();
    void setArea(double a);
    double getArea();
    virtual void calcArea() = 0;
};

void Circle::calcArea()
{
    setArea(3.14159 * radius * radius);
}
```

- You **cannot instantiate** `Shape s;`, **but** you can use `Shape* ptr = new Circle(5.0);`.
- Any derived class that omits a pure virtual override stays abstract.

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
