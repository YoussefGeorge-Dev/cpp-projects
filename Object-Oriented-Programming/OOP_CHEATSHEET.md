# OOP Exam Cheat Sheet (C++17)

Complete reference for Labs 03–09 — every concept structured as **General Syntax** followed by a **Concrete Example**.

---

## 1. The Four Pillars of OOP

| Pillar | What It Means | C++ Tool |
| :--- | :--- | :--- |
| **Encapsulation** | Hide internal state; control access through methods | `private` fields + `public` getters/setters |
| **Abstraction** | Expose essential contract, hide implementation details | Abstract classes + pure virtual functions (`= 0`) |
| **Inheritance** | Reuse and extend existing classes (`is-a`) | `class Derived : public Base` |
| **Polymorphism** | One interface, different runtime behavior per type | `virtual` functions + `Base*` / `Base&` |

---

## 2. Class Declaration & Multi-File Separation

### General Syntax
```cpp
// ClassName.h
#pragma once
#include <iostream>
using namespace std;

class ClassName
{
private:
    Type memberVar;

public:
    ClassName();
    void setMemberVar(Type val);
    Type getMemberVar();
};

// ClassName.cpp
#include "ClassName.h"

ClassName::ClassName()
{
    memberVar = defaultValue;
}

void ClassName::setMemberVar(Type val)
{
    memberVar = val;
}

Type ClassName::getMemberVar()
{
    return memberVar;
}
```

### Example
```cpp
// Circle.h
#pragma once
#include <iostream>
using namespace std;

class Circle
{
private:
    double radius;
    double pi;

public:
    Circle();
    void setRadius(double r);
    double getArea();
};

// Circle.cpp
#include "Circle.h"

Circle::Circle()
{
    radius = 0.0;
    pi = 3.141592654;
}

void Circle::setRadius(double r)
{
    radius = r;
}

double Circle::getArea()
{
    return pi * radius * radius;
}
```

---

## 3. Constructors, Overloading & Destructors

### General Syntax
```cpp
class ClassName
{
public:
    ClassName();                     // Default constructor
    ClassName(Type1 a);              // Partial parameterized constructor
    ClassName(Type1 a, Type2 b);     // Full parameterized constructor
    ~ClassName();                    // Destructor (no params, no return type)
};
```

### Example
```cpp
Car::Car()
{
    yearModel = 0;
    make = "";
    speed = 0;
    ++carCount;
}

Car::Car(int ym, string m)
{
    yearModel = ym;
    make = m;
    speed = 0;
    ++carCount;
}

Car::~Car()
{
    cout << "The object has been destroyed" << endl;
    --carCount;
}
```

- **Default Constructor Rule:** Defining *any* parameterized constructor disables the compiler's auto-generated default constructor.
- **Default Copy Constructor Trap:** `Car c2 = c1;` or pass-by-value copies fields without running your default/parameterized constructor, so `++carCount` does not run, yet `~Car()` still runs `--carCount`.

---

## 4. `static` Members & Static Functions

### General Syntax
```cpp
// In ClassName.h
class ClassName
{
private:
    static Type sharedVar;

public:
    static Type getSharedVar();
    static void setSharedVar(Type val);
};

// In ClassName.cpp (NO 'static' keyword here!)
Type ClassName::sharedVar = initialValue;

Type ClassName::getSharedVar()
{
    return sharedVar;
}

// Calling from main()
ClassName::setSharedVar(value);
ClassName::getSharedVar();
```

### Example
```cpp
// BankAccount.cpp
string BankAccount::bankName = "Default Bank";

void BankAccount::setBankName(string name)
{
    bankName = name;
}

string BankAccount::getBankName()
{
    return bankName;
}

// main.cpp
BankAccount::setBankName("OpenAI Bank");
cout << BankAccount::getBankName() << endl;
```

---

## 5. Operator Overloading

### General Syntax
```cpp
// In ClassName.h
ReturnType operator<op>(ClassName& other);

// In ClassName.cpp
ReturnType ClassName::operator<op>(ClassName& other)
{
    return /* compare or combine this->fields with other.fields */;
}

// Usage: obj1 <op> obj2  -->  calls obj1.operator<op>(obj2)
```

### Example
```cpp
bool Book::operator==(Book& other)
{
    return (title == other.title) && (author == other.author);
}

bool Box::operator>(Box& other)
{
    return getVolume() > other.getVolume();
}

// Usage
if (b1 == b2)
    cout << "Same book" << endl;

if (box1 > box2)
    cout << "box1 is larger" << endl;
```

---

## 6. Access Specifiers & Single / Multilevel Inheritance

### Access Specifiers Matrix
| Base Member | Same Class | `public` Inheritance | `protected` Inheritance | `private` Inheritance |
| :--- | :---: | :--- | :--- | :--- |
| `public` | Yes | `public` | `protected` | `private` |
| `protected` | Yes | `protected` | `protected` | `private` |
| `private` | Yes | Inaccessible | Inaccessible | Inaccessible |

### General Syntax
```cpp
class Base
{
protected:
    Type baseField;

public:
    Base(Type b);
    ~Base();
};

class Derived : public Base
{
private:
    Type derivedField;

public:
    Derived(Type b, Type d);
    ~Derived();
};

// Constructor delegation in Derived.cpp
Derived::Derived(Type b, Type d) : Base(b)
{
    derivedField = d;
}
```

### Example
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

- **Call Order (`A → B → C`):** Constructors run **top-down** (`A` → `B` → `C`); destructors run **bottom-up** (`~C` → `~B` → `~A`). Local stack objects die in **LIFO** order.

---

## 7. Aggregation vs. Composition (`has-a`)

### General Syntax
```cpp
// Aggregation (hollow diamond): part created outside and passed in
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

// Composition (filled diamond): container creates and owns part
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

### Example
```cpp
// Aggregation (Lab06 — Employee & Birthday)
Birthday bd(25, 5, 2002);
Employee emp1("Hesham", 1256, bd);

// Composition (Lab06 — Car & Engine)
Car::Car(string mo, string ma, int hp, string t) : engine(hp, t)
{
    model = mo;
    make = ma;
}
```

- In composition, member constructors (`Engine`) always run **before** the container constructor body (`Car`).

---

## 8. Multiple Inheritance, Ambiguity & Diamond Problem

### General Syntax
```cpp
// Multiple inheritance
class Derived : public Base1, public Base2
{
public:
    Derived(Type1 a, Type2 b) : Base1(a), Base2(b) {}
    void sharedName()
    {
        Base1::sharedName();   // resolve ambiguity with ::
        Base2::sharedName();
    }
};

// Diamond problem fix (virtual base class)
class Middle1 : virtual public Top { ... };
class Middle2 : virtual public Top { ... };

class Bottom : public Middle1, public Middle2
{
public:
    // Most derived class constructs Top directly
    Bottom(Type t, Type m1, Type m2)
        : Top(t), Middle1(t, m1), Middle2(t, m2) {}
};
```

### Example
```cpp
// Lab07 — ChefWaiter diamond
class Chef : virtual public Employee { ... };
class Waiter : virtual public Employee { ... };

class ChefWaiter : public Chef, public Waiter
{
public:
    ChefWaiter(string n, int i, int d, double r, int h, double t)
        : Employee(n, i), Chef(n, i, d, r), Waiter(n, i, h, t)
    {
    }

    double calcPay()
    {
        return Chef::calcPay() + Waiter::calcPay();
    }
};
```

- Base constructors run in **class declaration order** (`Base1` then `Base2`), **not** initializer list order.
- With `virtual public`, `Middle1`/`Middle2`'s calls to `Top(...)` are ignored when constructing `Bottom`.

---

## 9. Polymorphism, `virtual` Functions & Virtual Destructors

### General Syntax
```cpp
// Base.h
class Base
{
public:
    virtual ReturnType method(Type arg);
    virtual ~Base();   // ALWAYS virtual in polymorphic bases!
};

// Derived.h (no need to repeat 'virtual' in .cpp)
class Derived : public Base
{
public:
    ReturnType method(Type arg);
    ~Derived();
};

// Polymorphic dispatch via Base pointer
Base* ptr = new Derived();
ptr->method(val);   // calls Derived::method at runtime
delete ptr;         // calls ~Derived() then ~Base()
```

### Example
```cpp
Ship* ships[2] = {
    new CruiseShip("Ocean King", "2018", 30000),
    new CargoShip("Ever Given", "2005", 1000000)
};

for (int i = 0; i < 2; i++)
{
    ships[i]->print();   // calls CruiseShip::print / CargoShip::print
    delete ships[i];     // calls derived destructor then ~Ship()
}
```

- **Object slicing:** `Base b = derived;` slices off `Derived`. Always use `Base*` or `Base&`.

---

## 10. Abstract Base Classes & Pure Virtual Functions (`= 0`)

### General Syntax
```cpp
class AbstractBase
{
public:
    virtual ~AbstractBase() {}
    virtual ReturnType mustImplement() = 0;   // pure virtual
};

class Concrete : public AbstractBase
{
public:
    ReturnType mustImplement()
    {
        // required implementation
    }
};
```

### Example
```cpp
// Shape.h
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

// Circle.cpp
void Circle::calcArea()
{
    setArea(3.14159 * radius * radius);
}
```

- `Shape s;` is a **compile error**, but `Shape* p = new Circle(5.0);` is valid.

---

## 11. Dynamic Memory (`new` / `delete`)

### General Syntax
```cpp
// Single heap object
Type* ptr = new Type(args);
ptr->method();
delete ptr;

// Dynamic array of objects
Type* arr = new Type[size];
arr[i].method();
delete[] arr;

// Dynamic array of polymorphic pointers
Base** list = new Base*[size];
list[i] = new Derived(args);
// Cleanup: delete each object, then the pointer array
for (int i = 0; i < count; i++)
    delete list[i];
delete[] list;
```

### Example
```cpp
// Lab05 — Single dynamic object
Book* ptr = new Book("1984", "George Orwell", 200.0);
cout << ptr->getTitle() << endl;
delete ptr;

// Lab09 — Polymorphic container cleanup
AccountList::~AccountList()
{
    for (int i = 0; i < count; i++)
    {
        delete accounts[i];
    }
    delete[] accounts;
}
```

- **Never** `delete` a stack address (`Client* p = &gc;`).
- Always use floating-point literals for fractions (`1.0 / 12.0`, not `1 / 12`).
