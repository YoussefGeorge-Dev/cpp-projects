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

### 1. Classes, Encapsulation & Multi-File Split

**General Syntax:**
```cpp
// ClassName.h
#pragma once
#include <iostream>
using namespace std;

class ClassName
{
private:
    Type field;

public:
    ClassName();
    void setField(Type val);
    Type getField();
};

// ClassName.cpp
#include "ClassName.h"

ClassName::ClassName()
{
    field = defaultValue;
}

void ClassName::setField(Type val)
{
    field = val;
}

Type ClassName::getField()
{
    return field;
}
```

**Example ([Circle.h](./Problem01/Circle.h) / [Circle.cpp](./Problem01/Circle.cpp)):**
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
    double getArea();
};

Circle::Circle()
{
    radius = 0.0;
    pi = 3.141592654;
}

double Circle::getArea()
{
    return pi * radius * radius;
}
```

Compile all `.cpp` files together:
```bash
g++ *.cpp -o output && ./output
```

### 2. Setters with Input Validation

**General Syntax:**
```cpp
// In ClassName.cpp
bool ClassName::setField(Type val)
{
    if (/* invalid condition */)
        return false;
    field = val;
    return true;
}

// Caller validation loop
cin >> input;
while (!obj.setField(input))
{
    cout << "Invalid input. Try again: ";
    cin >> input;
}
```

**Example ([Inventory.cpp](./Problem02/Inventory.cpp)):**
```cpp
bool Inventory::setQuantity(int q)
{
    if (q < 0)
        return false;
    quantity = q;
    return true;
}

// Inside Inventory::getAllValues()
cin >> q;
while (!setQuantity(q))
{
    cout << "Quantity cannot be negative. Enter again: ";
    cin >> q;
}
```

---

## Problems Breakdown

### [Problem 01 — Circle](./Problem01)
- **Class:** `Circle` (`radius`, `pi`)
- **Key features:** Default constructor initializes `radius = 0.0` and `pi = 3.141592654`; computed getters `getArea()`, `getDiameter()`, `getCircumference()`; `display()` prints formatted summary.

### [Problem 02 — Inventory](./Problem02)
- **Class:** `Inventory` (`itemNumber`, `quantity`, `cost`, `totalCost`)
- **Key features:** Boolean setters reject negative values; `calTotalCost()` updates `totalCost = quantity * cost`; `getAllValues()` loops on each setter until valid input is entered, then computes total cost.

---

## Common Pitfalls & Gotchas

- **Forgetting `#pragma once`** (or `#ifndef` include guards) causes redefinition compiler errors when multiple files include the same header.
- **Compiling only `main.cpp`** fails at link time with `undefined reference` errors because member definitions live in `ClassName.cpp`.
- **Return type mismatches on getters:** Always match a getter's return type to its member variable's type (e.g., returning `int` for a `double` field silently truncates decimals).
- **Missing semicolon after a class definition (`};`)** produces confusing compiler errors on the next declaration.
