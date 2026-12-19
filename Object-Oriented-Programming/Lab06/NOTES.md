# Lab 06 Notes — Inheritance, Access Specifiers, Constructor/Destructor Order, Aggregation & Composition

## Topics Covered

- `public`, `protected`, and `private` member & inheritance access specifiers
- Single and multilevel inheritance (`is-a` relationship)
- Passing arguments from derived constructors to base constructors
- Constructor and destructor call order in inheritance hierarchies
- Aggregation vs. Composition (`has-a` relationships)

---

## Core Concepts

### 1. Access Specifiers (Member vs. Class Inheritance)
- **Member access** (`private`, `protected`, `public` inside a class) controls visibility inside the class, derived classes, and `main`.
- **Class inheritance access** (`class Derived : public/protected/private Base`) caps visibility of inherited members:

| Base Member | `public` Inheritance | `protected` Inheritance | `private` Inheritance |
|---|---|---|---|
| `public` | `public` | `protected` | `private` |
| `protected` | `protected` | `protected` | `private` |
| `private` | Inaccessible | Inaccessible | Inaccessible |

### 2. Inheritance & Delegating to Base Constructors

**General Syntax:**
```cpp
// Derived.h
class Derived : public Base
{
private:
    Type derivedField;

public:
    Derived(Type baseArg, Type derivedArg);
    ~Derived();
};

// Derived.cpp
Derived::Derived(Type baseArg, Type derivedArg) : Base(baseArg)
{
    derivedField = derivedArg;
}
```

**Example ([ProductionWorker.h](./SectionB/Problem01/ProductionWorker.h) / [ProductionWorker.cpp](./SectionB/Problem01/ProductionWorker.cpp)):**
```cpp
class ProductionWorker : public Employee
{
private:
    int shift;
    double hourlyPayRate;

public:
    ProductionWorker(string n, int i, string hd, int s, double rate);
};

ProductionWorker::ProductionWorker(string n, int i, string hd, int s, double rate)
    : Employee(n, i, hd)
{
    shift = s;
    hourlyPayRate = rate;
}
```

### 3. Constructor & Destructor Call Order
- **Constructors** run **top-down** (base first, then derived): `Vehicle` → `Car` → `ElectricCar`.
- **Destructors** run **bottom-up** (reverse order): `~ElectricCar` → `~Car` → `~Vehicle`.
- **Stack lifetime (LIFO):** Among sibling local objects (`c1` created before `ec2`), the last constructed (`ec2`) is destroyed first. Objects inside `{ }` die immediately when that block exits.

### 4. Aggregation vs. Composition (`has-a`)

| Feature | Aggregation | Composition |
|---|---|---|
| UML Symbol | Hollow diamond (`◇`) | Filled diamond (`◆`) |
| Ownership | Created **outside** and passed in | Container **creates and owns** part |
| Lifetime | Part can outlive container | Part dies with container |

**General Syntax:**
```cpp
// Aggregation: external object passed into constructor
class Container
{
private:
    Part partObj;
public:
    Container(Part p)
    {
        partObj = p;
    }
};

// Composition: container builds member via initializer list
class Container
{
private:
    Part partObj;
public:
    Container(Type arg) : partObj(arg)
    {
    }
};
```

**Example ([Employee.cpp](./SectionC/Problem03A/Employee.cpp) & [Car.cpp](./SectionC/Problem03B/Car.cpp)):**
```cpp
// Aggregation: Birthday created outside in main()
Birthday bd(25, 5, 2002);
Employee emp1("Hesham", 1256, bd);

// Composition: Car builds its own Engine
Car::Car(string mo, string ma, int hp, string t) : engine(hp, t)
{
    model = mo;
    make = ma;
    cout << "Car constructor called" << endl;
}
```

> In composition, `Engine`'s constructor runs **before** `Car`'s constructor body.

---

## Problems Breakdown

```mermaid
classDiagram
    Employee <|-- ProductionWorker
    Vehicle <|-- Car
    Car <|-- ElectricCar
    EmployeeAgg o-- Birthday : Aggregation
    CarComp *-- Engine : Composition
```

### Section B — Inheritance & Call Order
- **[Problem 01 — Employee → ProductionWorker](./SectionB/Problem01):** Single inheritance; `ProductionWorker` delegates `name`, `id`, `hireDate` to `Employee(n, i, hd)`; `displayWorkerInfo()` calls inherited `displayInfo()`; shows LIFO destruction (`emp1` destroyed before `pw`).
- **[Problem 02 — Vehicle → Car → ElectricCar](./SectionB/Problem02):** Multilevel inheritance with `protected` fields (`# brand`, `# doors`); demonstrates inner block `{ }` scope destruction (`ec1`) vs. end-of-`main` LIFO destruction (`ec2` then `c1`).

### Section C — Aggregation & Composition
- **[Problem 03A — Employee & Birthday (Aggregation)](./SectionC/Problem03A):** `Birthday bd(25, 5, 2002)` created externally and passed into `Employee emp1("Hesham", 1256, bd)`.
- **[Problem 03B — Car & Engine (Composition)](./SectionC/Problem03B):** `Car` owns `Engine` and initializes it with `: engine(hp, t)` — printing `Engine constructor called` before `Car constructor called`.

---

## Quick Theory Review (Section A)

1. **`private` vs `protected`:** `private` is inaccessible in derived classes; `protected` is accessible in derived classes (still hidden from outside callers).
2. **Private inheritance of base `private` methods:** Still **inaccessible** in the derived class.
3. **Can derived constructors pass args to base constructors?** **Yes**, via the initializer list (`: Base(args)`).
4. **Relationship types:** Inheritance = `is-a`; Aggregation & Composition = `has-a`.
5. **Which ends the contained object's life?** **Composition** (filled diamond `◆`).

---

## Common Pitfalls & Gotchas

- **Forgetting to delegate to the base parameterized constructor:** If the base class has no default constructor (like `Vehicle(string b)`), omitting `: Vehicle(b)` in `Car` causes a compile error.
- **Accessing `private` base fields directly in derived classes:** Use `protected` or call the base class's `public` getters/setters.
