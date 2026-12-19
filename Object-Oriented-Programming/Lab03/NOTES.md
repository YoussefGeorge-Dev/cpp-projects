# Lab 03 Notes — Classes, Objects, Encapsulation & Multi-File Organization

## Topics Covered

- Classes and objects in C++
- Access specifiers (`private` and `public`)
- Default constructors
- Encapsulation with getters (accessors) and setters (mutators)
- Input validation inside setters
- Header (`.h`) and implementation (`.cpp`) separation

---

## Core Concepts

### 1. Classes & Encapsulation
A **class** bundles data (member variables) and behavior (member functions) into a single type. Marking data members `private` hides internal state from outside code and forces all reads and writes through `public` methods:

```cpp
class Circle
{
private:
    double radius;
    double pi;

public:
    Circle();
    void setRadius(double r);
    double getRadius();
};
```

### 2. Multi-File Separation (`.h`, `.cpp`, `main.cpp`)
Each class is split across three files:
- **`ClassName.h`** — Class declaration (blueprint). Starts with `#pragma once` to prevent duplicate inclusion.
- **`ClassName.cpp`** — Member function definitions using the scope resolution operator (`ClassName::methodName`).
- **`main.cpp`** — Driver program that instantiates objects and tests their behavior.

Compile all `.cpp` files together:
```bash
g++ *.cpp -o output && ./output
```

### 3. Default Constructor
A constructor has the exact same name as the class and **no return type**. A default constructor takes no parameters and initializes member variables to safe defaults (such as `0` or `0.0`) so objects never start with garbage values.

### 4. Setters with Validation
Returning `bool` from a setter lets the caller know whether an input value was accepted or rejected:

```cpp
bool Inventory::setQuantity(int q)
{
    if (q < 0)
        return false;
    quantity = q;
    return true;
}
```

The caller can then loop until valid input is entered (`while (!setQuantity(q))`).

---

## Problems Breakdown

### [Problem 01 — Circle](./Problem01)
- **Class:** `Circle` (`radius`, `pi`)
- **Key features:** Default constructor initializes `radius = 0.0` and `pi`; computed getters `getArea()`, `getDiameter()`, `getCircumference()`; `display()` prints formatted summary.

### [Problem 02 — Inventory](./Problem02)
- **Class:** `Inventory` (`itemNumber`, `quantity`, `cost`, `totalCost`)
- **Key features:** Boolean setters reject negative values; `calTotalCost()` updates `totalCost = quantity * cost`; `getAllValues()` loops on each setter until valid input is entered, then computes total cost.

---

## Common Pitfalls & Gotchas

- **Forgetting `#pragma once`** (or `#ifndef` include guards) causes redefinition compiler errors when multiple files include the same header.
- **Compiling only `main.cpp`** fails at link time with `undefined reference` errors because member definitions live in `ClassName.cpp`.
- **Return type mismatches on getters:** Always match a getter's return type to its member variable's type (e.g., returning `int` for a `double` field silently truncates decimals).
- **Missing semicolon after a class definition (`};`)** produces confusing compiler errors on the next declaration.
