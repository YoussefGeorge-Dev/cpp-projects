# OOP Exam Cheat Sheet (C++17)

One-page reference covering every concept tested across Labs 03–09.

---

## 1. The Four Pillars of OOP

| Pillar | What It Means | C++ Tool |
| :--- | :--- | :--- |
| **Encapsulation** | Hide internal state; control access through methods | `private` fields + `public` getters/setters |
| **Abstraction** | Expose essential contract, hide implementation details | Abstract classes + pure virtual functions (`= 0`) |
| **Inheritance** | Reuse and extend existing classes (`is-a`) | `class Derived : public Base` |
| **Polymorphism** | One interface, different runtime behavior per type | `virtual` functions + `Base*` / `Base&` |

---

## 2. Access Specifiers Matrix

### Inside a Class (Member Access)
| Specifier | Same Class | Derived Class | Outside (`main`) |
| :--- | :---: | :---: | :---: |
| `public` | Yes | Yes | Yes |
| `protected` | Yes | Yes | No |
| `private` | Yes | No | No |

### Class Inheritance Access (`class D : <mode> B`)
| Base Member | `public B` | `protected B` | `private B` |
| :--- | :--- | :--- | :--- |
| `public` | `public` | `protected` | `private` |
| `protected` | `protected` | `protected` | `private` |
| `private` | Inaccessible | Inaccessible | Inaccessible |

---

## 3. Constructors, Destructors & Call Order

- **Single/Multilevel Inheritance (`A → B → C`):**
  - Constructors: `A()` → `B()` → `C()` (top-down)
  - Destructors: `~C()` → `~B()` → `~A()` (bottom-up)
- **Multiple Inheritance (`class X : public A, public B`):**
  - Order follows the **class declaration list** (`A` then `B`), **NOT** the constructor's initializer list!
  - Destructors: `~X()` → `~B()` → `~A()`.
- **Composition (`Car` has member `Engine`):**
  - Member constructors run **before** the container constructor body (`Engine()` → `Car()`).
  - Container destructor runs **before** member destructors (`~Car()` → `~Engine()`).
- **Local Stack Objects:**
  - Destroyed in **LIFO** (reverse creation) order when their `{ }` scope exits.
- **Default Constructor Rule:**
  - Defining *any* parameterized constructor disables the compiler's auto-generated default constructor. Write `ClassName();` explicitly if you need arrays (`ClassName arr[5];`) or no-arg creation.
- **Default Copy Constructor Trap:**
  - `Car c2 = c1;` or passing/returning by value uses the compiler's copy constructor — it does **not** run your default/parameterized constructor, so `++staticCount` won't run, yet `~Car()` still runs `--staticCount`.

---

## 4. `static` Members

- **Static variable:** One shared copy across all objects of the class.
  - Declared in `.h`: `static int count;`
  - Defined once in `.cpp` (without `static`): `int Car::count = 0;`
- **Static function:** Callable via `ClassName::func()` with no object. Can only access other `static` members (no `this`).

---

## 5. Operator Overloading

```cpp
// Member operator: a == b calls a.operator==(b)
bool Book::operator==(Book& other)
{
    return (title == other.title) && (author == other.author);
}

// Member operator: a > b calls a.operator>(b)
bool Box::operator>(Box& other)
{
    return getVolume() > other.getVolume();
}
```

- Cannot create new operator symbols or change precedence/operand count.

---

## 6. Multiple Inheritance, Ambiguity & Diamond Problem

- **Name collision (`Base1::show()` and `Base2::show()`):**
  - Calling `d.show()` is a compile error (ambiguous).
  - Fix 1: qualify with `::` → `d.Base1::show();`
  - Fix 2: redefine `show()` in `Derived`.
- **Diamond Problem (`Employee → Chef, Waiter → ChefWaiter`):**
  - Without `virtual`: `ChefWaiter` contains **two** copies of `Employee` → `cw.getName()` is ambiguous.
  - With `virtual public Employee` on both `Chef` and `Waiter`: **one** shared copy of `Employee`.
  - **Most derived class builds the virtual base:** `ChefWaiter` must call `Employee(n, i)` directly in its initializer list; `Chef`/`Waiter`'s calls to `Employee(...)` are ignored. If `ChefWaiter` omits it, `Employee()` default constructor runs.
  - Note: `virtual` inheritance only merges the shared base — sibling collisions (like `Chef::calcPay()` and `Waiter::calcPay()`) still need redefinition or `::`.

---

## 7. Polymorphism, `virtual` & Abstract Classes

- **Static vs. Dynamic Binding:**
  - Non-virtual method via `Base*`: calls `Base`'s version (compile-time pointer type).
  - `virtual` method via `Base*`: calls actual derived object's override (runtime vtable lookup).
- **Virtual Destructor Rule:**
  - Always declare `virtual ~Base();` whenever a class has any `virtual` methods. Without it, `delete basePtr;` skips `~Derived()` (undefined behavior / memory leak).
- **Pure Virtual & Abstract Class:**
  - `virtual void calcArea() = 0;` makes the class abstract.
  - Cannot instantiate (`Shape s;` ❌), **can** hold pointers/references (`Shape* p = new Circle(5);` ✅).
  - Derived classes must override all pure virtual functions to be concrete.
- **Object Slicing:**
  - `Base b = derived;` slices off the derived part. Use `Base*` or `Base&` for polymorphism.

---

## 8. Dynamic Memory (`new` / `delete`)

| Allocation | Deallocation | Notes |
| :--- | :--- | :--- |
| `T* p = new T(args);` | `delete p;` | Single heap object; runs `~T()` |
| `T* arr = new T[n];` | `delete[] arr;` | Heap array; runs `~T()` on each element |
| `T** list = new T*[n];` | Loop `delete list[i];` then `delete[] list;` | Array of polymorphic pointers (e.g. `AccountList`) |

- **Never** `delete` a pointer to a stack variable (`Client* p = &gc;` → do NOT `delete p;`).
- **Always** pair `new` with `delete` and `new[]` with `delete[]`.
- Watch for integer division in formulas: use `1.0 / 12.0`, not `1 / 12` (which equals `0`).
