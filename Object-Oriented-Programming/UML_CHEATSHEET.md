# UML Class Diagram Cheat Sheet (C++ OOP)

A visual and syntax reference for reading and translating UML class diagrams into C++ across Labs 03–09.

![UML Class Diagram Visual Reference](./assets/uml-anatomy.svg)

---

## 1. Visibility & Modifier Symbols

| UML Notation | C++ Equivalent | Access Rule |
| :--- | :--- | :--- |
| `-` | `private:` | Same class only (hidden from derived classes and `main`) |
| `#` | `protected:` | Same class + derived classes (hidden from `main`) |
| `+` | `public:` | Accessible everywhere |
| <u>underlined</u> | `static` | Shared across all objects; define once in `.cpp` (`int A::x = 0;`) |
| `{virtual}` | `virtual` | Enables dynamic binding via base pointer/reference |
| *Italics* or `{abstract}` | `virtual ... = 0;` | Pure virtual function; makes the class abstract (cannot instantiate) |
| `name : type` | `type name;` | UML puts type **after** `:`; C++ puts type **before** name |

---

## 2. Relationships Reference

| Relationship | UML Arrow | Meaning | Ownership / Lifetime | C++ Implementation | Lab Example |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Inheritance (Generalization)** | Solid line + hollow triangle (`──▷`) | `is-a` | Derived extends base | `class Derived : public Base` | `ProductionWorker ──▷ Employee` ([Lab06](./Lab06/SectionB/Problem01)) |
| **Realization (Abstract)** | Dashed/solid line + hollow triangle (`- -▷`) | Implements abstract contract | Must override all `= 0` methods | `class Circle : public Shape` | `Circle ──▷ Shape` ([Lab08](./Lab08/Problem03)) |
| **Aggregation** | Solid line + **hollow** diamond (`◇──`) | Weak `has-a` | Created **outside**, passed in; survives container | Member object or pointer passed into constructor | `Employee ◇── Birthday` ([Lab06](./Lab06/SectionC/Problem03A)) |
| **Composition** | Solid line + **filled** diamond (`◆──`) | Strong `has-a` | Container **creates & owns** part; dies with container | Direct member constructed in `: part(...)` or `new`/`delete` in ctor/dtor | `Car ◆── Engine` ([Lab06](./Lab06/SectionC/Problem03B)), `Account ◆── Transaction` ([Lab09](./Lab09)) |
| **Association** | Solid line / open arrow (`──>`) | Knows / holds link | Independent objects | Pointer / reference / container (`Account** accounts`) | `AccountList ──> Account` ([Lab09](./Lab09)) |
| **Dependency** | Dashed line + open arrow (`- ->`) | Temporary `uses-a` | Only during one function call | Parameter or local variable (`getCheaperBook(Book, Book)`) | `Book` helper ([Lab05](./Lab05/SectionB/Problem01)) |

> **Diamond Tip:** The diamond ALWAYS sits on the **whole (container)** side, never on the part side.
> - Hollow diamond (`◇`) = **Aggregation** ("part can exist alone")
> - Filled diamond (`◆`) = **Composition** ("part dies with container")

---

## 3. Course Patterns in Live Mermaid UML

> In Mermaid `classDiagram`: `$` underlines `static` members, `*` italicizes `abstract` methods, and `<<abstract>>` marks abstract classes.

### Static Members & Encapsulation ([Lab05 — BankAccount](./Lab05/SectionA/Problem01))
```mermaid
classDiagram
    class BankAccount {
        -int accountNumber
        -string ownerName
        -double balance
        -string bankName$
        +BankAccount()
        +BankAccount(accNum, owner, bal)
        +~BankAccount()
        +deposit(amount) void
        +withdraw(amount) void
        +displayInfo() void
        +setBankName(name)$ void
        +getBankName()$ string
    }
```

### Diamond Inheritance with Virtual Base ([Lab07 — ChefWaiter](./Lab07/Problem02))
```mermaid
classDiagram
    class Employee {
        #string name
        #int id
        +Employee(n, i)
        +getName() string
        +print() void
    }
    class Chef {
        #int dishes
        #double ratePerDish
        +calcPay() double
    }
    class Waiter {
        #int hours
        #double tips
        +calcPay() double
    }
    class ChefWaiter {
        +calcPay() double
    }
    Employee <|-- Chef : virtual public
    Employee <|-- Waiter : virtual public
    Chef <|-- ChefWaiter
    Waiter <|-- ChefWaiter
```

### Abstract Base Class & Pure Virtual ([Lab08 — Shape](./Lab08/Problem03))
```mermaid
classDiagram
    class Shape {
        <<abstract>>
        -double area
        +Shape()
        +~Shape()
        +setArea(a) void
        +getArea() double
        +calcArea()* void
    }
    class Circle {
        -double radius
        +Circle(r)
        +calcArea() void
    }
    class Triangle {
        -double base
        -double height
        +Triangle(b, h)
        +calcArea() void
    }
    Shape <|-- Circle
    Shape <|-- Triangle
```

---

## 4. Full Case Study Diagram ([Lab09 — BankAccount](./Lab09))

![Lab 09 BankAccount System UML](./assets/lab09-bankaccount-uml.svg)

---

## 5. UML → C++ Translation Checklist (Exam Recipe)

1. **Header guard & includes:** Start `.h` with `#pragma once`, include base/part headers (`#include "Base.h"`).
2. **Class header:** Check inheritance arrows first (`class Derived : public Base`, or `virtual public Base` for diamonds).
3. **Fields:** Map `-` → `private:`, `#` → `protected:`, `+` → `public:`. Flip `name : type` to `type name;`. Add `static` for underlined attributes.
4. **Static definitions:** For every `static` attribute in `.h`, add `Type ClassName::var = init;` at the top of `.cpp`.
5. **Constructors & destructor:**
   - Delegate base fields via `: Base(args)`.
   - Initialize composed members via `: member(args)`.
   - Mark `virtual ~Base()` whenever the class has any `virtual` methods.
6. **Virtual & abstract methods:**
   - `{virtual}` → `virtual` in `.h` (never repeat `virtual` in `.cpp`).
   - `{abstract}` / italic → `virtual ... = 0;` in `.h` (no `.cpp` body).
7. **Aggregation vs. Composition cleanup:**
   - Composition with `new` → `delete` / `delete[]` inside the container's destructor.
   - Aggregation with external stack/shared object → do **not** `delete` what you don't own.
