# UML Class Diagram Cheat Sheet (C++ OOP)

A quick reference for reading and translating UML class diagrams into C++ across Labs 03–09.

---

## 1. Anatomy of a UML Class Box

A class box has three compartments: **Name**, **Attributes (member variables)**, and **Operations (member functions)**.

```text
+----------------------------------------------------+
|                     ClassName                      |  <- Italic = abstract class
+----------------------------------------------------+
| - privateVar : int                                 |
| # protectedVar : string                            |
| + publicVar : double                               |
| - staticCount : int   (underlined = static)        |
+----------------------------------------------------+
| + ClassName()                                      |
| + ClassName(a : int, b : string)                   |
| + {virtual} ~ClassName()                           |
| + getPrivateVar() : int                            |
| + setPrivateVar(v : int) : void                    |
| + doWork() : void {virtual}                        |
| + calcArea() : void {abstract}  (or italic = pure) |
| + getCount() : int    (underlined = static)        |
+----------------------------------------------------+
```

---

## 2. Visibility & Modifier Symbols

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

## 3. Relationships (Arrows & Diamonds)

```mermaid
classDiagram
    Animal <|-- Dog : Inheritance (is-a)
    Shape <|.. Circle : Realization (abstract)
    Employee o-- Birthday : Aggregation (has-a, external)
    Car *-- Engine : Composition (has-a, owned)
    AccountList --> Account : Association
    Main ..> Book : Dependency (uses)
```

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

## 4. Multiplicity (Cardinality)

Numbers placed at the ends of an association/aggregation/composition line show how many objects participate:

| Multiplicity | Meaning | Typical C++ Representation |
| :--- | :--- | :--- |
| `1` | Exactly one | Single member (`Engine engine;`) |
| `0..1` | Zero or one (optional) | Nullable pointer (`Account* ptr = nullptr;`) |
| `n` (e.g. `3`) | Fixed exact count | Fixed-size array (`Box storage[3];`) |
| `*` or `0..*` | Zero or many | Dynamic array / pointer array (`Account** accounts;`, `Transaction* transactions;`) |
| `1..*` | One or many | Non-empty dynamic array / collection |

---

## 5. Inheritance Patterns in UML

### Multilevel Chain ([Lab06](./Lab06/SectionB/Problem02))
```mermaid
classDiagram
    Vehicle <|-- Car
    Car <|-- ElectricCar
```
- Constructors run top-down: `Vehicle` → `Car` → `ElectricCar`.
- Destructors run bottom-up: `~ElectricCar` → `~Car` → `~Vehicle`.

### Diamond Hierarchy with Virtual Base ([Lab07](./Lab07/Problem02))
```mermaid
classDiagram
    Employee <|-- Chef : virtual public
    Employee <|-- Waiter : virtual public
    Chef <|-- ChefWaiter
    Waiter <|-- ChefWaiter
```
- Mark both middle arrows `virtual public` so `ChefWaiter` keeps **one** copy of `Employee`.
- The most derived class (`ChefWaiter`) calls `Employee(...)` in its initializer list.

---

## 6. UML → C++ Translation Checklist (Exam Recipe)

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
