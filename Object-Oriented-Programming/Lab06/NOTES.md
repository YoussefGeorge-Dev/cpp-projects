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
- **Member access specification** (`private`, `protected`, `public` inside a class) controls who can access each member:
  - `private`: accessible only inside the same class (inaccessible even to derived classes).
  - `protected`: accessible inside the same class **and** its derived classes, but not outside code (`main`).
  - `public`: accessible everywhere.
- **Class access specification** (`class Derived : public/protected/private Base`) caps the visibility of inherited members in `Derived`:

| Base Member | `public` Inheritance | `protected` Inheritance | `private` Inheritance |
|---|---|---|---|
| `public` | `public` | `protected` | `private` |
| `protected` | `protected` | `protected` | `private` |
| `private` | Inaccessible | Inaccessible | Inaccessible |

### 2. Inheritance & Passing Parameters to Base Constructors
Inheritance models an **`is-a`** relationship (e.g., `ProductionWorker` is an `Employee`; `ElectricCar` is a `Car`, which is a `Vehicle`).
Use a member initializer list to invoke a base class's parameterized constructor:

```cpp
ProductionWorker::ProductionWorker(string n, int i, string hd, int s, double rate)
    : Employee(n, i, hd)
{
    shift = s;
    hourlyPayRate = rate;
}
```

### 3. Constructor & Destructor Call Order
- **Constructors** run **top-down** (base class first, then derived class):
  `Vehicle` → `Car` → `ElectricCar`.
- **Destructors** run **bottom-up** (exact reverse order):
  `~ElectricCar` → `~Car` → `~Vehicle`.
- **Stack lifetime (LIFO):** Among sibling local objects (`c1` created before `ec2`), the last constructed object (`ec2`) is destroyed first. Objects inside an inner `{ }` block are destroyed immediately when that block exits.

### 4. Aggregation vs. Composition (`has-a`)
Both represent a **`has-a`** relationship where one class holds an object of another class:

| Feature | Aggregation | Composition |
|---|---|---|
| UML Symbol | Hollow diamond (`◇`) | Filled diamond (`◆`) |
| Ownership | Contained object created **outside** and passed in | Container **creates and owns** the contained object |
| Lifetime | Contained object can outlive the container | Contained object is destroyed with the container |
| Lab Example | `Employee` has a `Birthday` passed into constructor | `Car` constructs its own `Engine` via `: engine(hp, t)` |

> In composition, the member object's constructor (`Engine`) runs **before** the container's constructor body (`Car`) because all members must exist before the container body executes.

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
