# Lab 04 Notes — Overloaded Constructors, Destructors, Static Members & Method Overloading

## Topics Covered

- Constructor overloading (default, partial, and full parameterized constructors)
- Destructors (`~ClassName()`) and object lifetime
- Static member variables and static member functions
- Default copy constructor behavior with static counters
- Function / method overloading

---

## Core Concepts

### 1. Constructor Overloading
A class can have multiple constructors as long as their parameter lists differ (number or types of parameters):

```cpp
Employee();                                                              // default
Employee(string name, int idNumber);                                     // partial
Employee(string name, int idNumber, string department, string position); // full
```

> Once you define **any** parameterized constructor, the compiler no longer generates an automatic default constructor — you must declare `ClassName();` yourself if you need it.

### 2. Destructors (`~ClassName()`)
A destructor runs automatically when an object leaves scope (stack objects) or is freed with `delete` (heap objects).
- Same name as the class prefixed with `~`.
- Takes **no parameters** and has **no return type**.
- Cannot be overloaded (only one destructor per class).
- Local stack objects are destroyed in **reverse order of creation** (LIFO).

### 3. Static Data Members & Static Member Functions
A `static` data member is **shared across all objects** of the class — only one copy exists in memory.
- Declared inside the class (`static int carCount;`).
- **Must be defined once** outside the class in the `.cpp` file (`int Car::carCount = 0;`).
- A `static` member function (e.g., `Car::getCarCount()`) can be called without an object using `ClassName::func()` and can only access other `static` members (no `this` pointer).

### 4. Default Copy Constructor Caveat
Writing `Car car3 = car1;` invokes the compiler-generated **default copy constructor**, which performs a member-wise copy without running your default or parameterized constructors.
- Because `++carCount` only lives in your default/parameterized constructors, `carCount` is **not incremented** for `car3`, yet `~Car()` still decrements it when `car3` is destroyed!
- To track copies accurately, you would define a custom copy constructor `Car(const Car& other)` that also increments the counter.

### 5. Method Overloading
Two methods in the same class can share a name if their parameter lists differ:

```cpp
void accelerate();       // adds +5
void accelerate(int sp); // adds +sp
```

---

## Problems Breakdown

### [Problem 01 — Car](./Problem01)
- **Class:** `Car` (`yearModel`, `make`, `speed`, `static carCount`)
- **Key features:** Default and parameterized constructors; destructor decrements `carCount`; overloaded `accelerate()` / `accelerate(int)`; `brake()` clamps speed at `0`; demonstrates `Car car3 = car1` copy behavior with `Car::getCarCount()`.

### [Problem 02 — Employee](./Problem02)
- **Class:** `Employee` (`name`, `idNumber`, `department`, `position`, `static employeeCount`)
- **Key features:** Three overloaded constructors (default, partial, full); `displayRow()` prints tab-separated employee data; demonstrates copy construction (`Employee e3 = e1`) followed by mutating `e3` without affecting `e1`.

---

## Common Pitfalls & Gotchas

- **Forgetting to define static variables in `.cpp`** causes an `undefined reference` linker error even though the variable is declared in `.h`.
- **Repeating `static` in the `.cpp` definition** is a syntax error — write `static` only inside the class header, not in `int Car::carCount = 0;` or `int Car::getCarCount()`.
- **Non-negative clamping:** Remember to clamp speed both in `brake()` and in `setSpeed(int)` so invalid negative speeds can never sneak in.
