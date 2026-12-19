# Lab 05 Notes — UML Diagrams, Operator Overloading, Objects with Functions, Arrays & Pointers

## Topics Covered

- Reading and implementing UML class diagrams
- Static members in UML (underlined attributes and operations)
- Operator overloading (`==` and `>`)
- Passing and returning objects by value in external functions
- Arrays of objects
- Pointers to objects and dynamic memory allocation (`new` / `delete`, `->` operator)

---

## Core Concepts

### 1. Reading UML Class Diagrams
Each UML class box has three compartments: **Class Name**, **Attributes**, and **Operations**.

| UML Symbol / Notation | C++ Meaning |
|---|---|
| `-` | `private` |
| `#` | `protected` |
| `+` | `public` |
| <u>underlined member</u> | `static` member |
| `name : type` | `type name` (return type comes after `:` for methods) |

### 2. Operator Overloading
Operator overloading lets standard operators (`==`, `>`, `+`, etc.) work on user-defined classes:

```cpp
// Member function syntax: lhs.operator==(rhs)
bool Book::operator==(Book& other)
{
    return (title == other.title) && (author == other.author);
}

bool Box::operator>(Box& other)
{
    return getVolume() > other.getVolume();
}
```

- When you write `b1 == b2`, C++ calls `b1.operator==(b2)`.
- You cannot invent new operators or change precedence/arity of existing ones.

### 3. Passing & Returning Objects by Value
External (non-member) functions can accept and return objects just like primitive types:

```cpp
Book getCheaperBook(Book b1, Book b2)
{
    if (b1.getPrice() <= b2.getPrice())
        return b1;
    else
        return b2;
}
```

> Passing by value copies the arguments into local parameter objects, which are destroyed when the function returns — that is why destructor messages print right after `getCheaperBook()` or `compareBoxes()` runs!

### 4. Arrays of Objects
You can declare an array of objects and initialize each element with a parameterized constructor:

```cpp
Book library[3] = {
    Book("1984", "George Orwell", 200.0),
    Book("Brave New World", "Aldous Huxley", 180.0),
    Book("The Alchemist", "Paulo Coelho", 250.5)
};
```

If you declare an uninitialized array (`Book library[3];`), the class **must** have a default constructor.

### 5. Pointers to Objects (`new`, `delete`, `->`)
Dynamic objects live on the heap and stay alive until you explicitly call `delete`:

```cpp
Book* ptr = new Book("1984", "George Orwell", 200.0);
cout << ptr->getTitle() << endl; // arrow operator accesses members via pointer
if (*ptr == library[0]) { ... }  // dereference with *ptr to compare objects
delete ptr;                      // triggers destructor and frees heap memory
```

---

## Problems Breakdown

```mermaid
classDiagram
    class BankAccount {
        -int accountNumber
        -string ownerName
        -double balance
        -string bankName$
        +deposit(amount) void
        +withdraw(amount) void
        +setBankName(name)$ void
        +getBankName()$ string
    }
    class VideoGame {
        -string title
        -string genre
        -double price
        -double rating
        -int gameCount$
        +displayDetails() void
        +getGameCount()$ int
    }
    class Book {
        -string title
        -string author
        -double price
        -int BookCount$
        +operator==(other) bool
        +getBookCount()$ int
    }
    class Box {
        -double length
        -double width
        -double height
        -int boxCount$
        +getVolume() double
        +operator>(other) bool
        +getBoxCount()$ int
    }
```

### Section A — UML & Static Members
- **[Problem 01 — BankAccount](./SectionA/Problem01):** Shared `static bankName` with `setBankName()` / `getBankName()`; validated `deposit()` (`amount > 0`) and `withdraw()` (`0 < amount <= balance`).
- **[Problem 02 — VideoGame](./SectionA/Problem02):** Tracks live objects using `static gameCount` incremented in constructors and decremented in `~VideoGame()`.

### Section B — Operator Overloading, Arrays & Pointers
- **[Problem 01 — Book](./SectionB/Problem01):** Overloads `==` to compare title and author (ignoring price); external `getCheaperBook()`; `Book library[3]` duplicate scan; dynamic `Book* ptr` compared against array elements and freed with `delete`.
- **[Problem 02 — Box](./SectionB/Problem02):** Overloads `>` to compare boxes by volume (`length * width * height`); external `compareBoxes()`; `Box storage[3]` loop to display all boxes and find the largest volume.

---

## Common Pitfalls & Gotchas

- **Case-sensitive `#include` on Linux/macOS:** `#include "BOX.h"` fails if the file is named `Box.h` (Windows hides this bug). Always match exact filename casing.
- **Forgetting `delete ptr;`:** Leaks heap memory and skips the destructor.
- **Calling `delete` on a stack object's address:** Never `delete` a pointer that was not allocated with `new`.
- **Static counter drift with pass-by-value:** Like Lab 04, passing objects by value uses the default copy constructor, so destructors of parameter copies still decrement `BookCount` / `boxCount`.
