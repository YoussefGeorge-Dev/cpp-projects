# Lab 04 Notes — Overloaded Constructors, Destructors, Static Members & Method Overloading

## Topics Covered

- Constructor overloading (default, partial, and full parameterized constructors)
- Destructors (`~ClassName()`) and object lifetime
- Static member variables and static member functions
- Default copy constructor behavior with static counters
- Function / method overloading

---

## Core Concepts

### 1. Constructor Overloading & Destructors

**General Syntax:**
```cpp
class ClassName
{
public:
    ClassName();                         // Default constructor
    ClassName(Type1 a);                  // Partial constructor
    ClassName(Type1 a, Type2 b);         // Full constructor
    ~ClassName();                        // Destructor (only one allowed)
};
```

**Example ([Employee.h](./Problem02/Employee.h) / [Employee.cpp](./Problem02/Employee.cpp)):**
```cpp
Employee::Employee()
{
    name = "";
    idNumber = 0;
    department = "";
    position = "";
    ++employeeCount;
}

Employee::Employee(string n, int id)
{
    name = n;
    idNumber = id;
    department = "";
    position = "";
    ++employeeCount;
}

Employee::~Employee()
{
    cout << "Employee object destroyed" << endl;
    --employeeCount;
}
```

> Defining **any** parameterized constructor disables the compiler's automatic default constructor — declare `ClassName();` yourself if needed. Local stack objects are destroyed in **LIFO** (reverse creation) order.

### 2. Static Data Members & Static Functions

**General Syntax:**
```cpp
// In ClassName.h
class ClassName
{
private:
    static Type sharedVar;

public:
    static Type getSharedVar();
};

// In ClassName.cpp (NO 'static' keyword here)
Type ClassName::sharedVar = initialValue;

Type ClassName::getSharedVar()
{
    return sharedVar;
}

// Usage without an object
cout << ClassName::getSharedVar() << endl;
```

**Example ([Car.h](./Problem01/Car.h) / [Car.cpp](./Problem01/Car.cpp)):**
```cpp
// Car.cpp
int Car::carCount = 0;

int Car::getCarCount()
{
    return carCount;
}

// main.cpp
cout << "Live Car objects at start: " << Car::getCarCount() << endl;
```

### 3. Method Overloading

**General Syntax:**
```cpp
class ClassName
{
public:
    ReturnType methodName();
    ReturnType methodName(Type arg);   // Same name, different parameter list
};
```

**Example ([Car.cpp](./Problem01/Car.cpp)):**
```cpp
void Car::accelerate()
{
    speed += 5;
}

void Car::accelerate(int s)
{
    speed += s;
}
```

### 4. Default Copy Constructor Caveat

**General Syntax & Example:**
```cpp
// Syntax: ClassName copyObj = existingObj;
Car car3 = car1;
```

Writing `Car car3 = car1;` invokes the compiler-generated **default copy constructor**, which copies member values without running your default or parameterized constructors:
- `++carCount` does **not** run for `car3`, yet `~Car()` still runs `--carCount` when `car3` is destroyed!
- To track copies accurately, define a custom copy constructor `Car(const Car& other)` that also increments `carCount`.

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
