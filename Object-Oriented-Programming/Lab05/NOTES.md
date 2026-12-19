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

| UML Symbol / Notation | C++ Meaning |
|---|---|
| `-` | `private` |
| `#` | `protected` |
| `+` | `public` |
| <u>underlined member</u> | `static` member |
| `name : type` | `type name` (return type comes after `:` for methods) |

### 2. Operator Overloading

**General Syntax:**
```cpp
// In ClassName.h
ReturnType operator<op>(ClassName& other);

// In ClassName.cpp
ReturnType ClassName::operator<op>(ClassName& other)
{
    return /* comparison or operation with other */;
}

// Usage: obj1 <op> obj2  -->  calls obj1.operator<op>(obj2)
```

**Example ([Book.cpp](./SectionB/Problem01/Book.cpp) & [Box.cpp](./SectionB/Problem02/Box.cpp)):**
```cpp
bool Book::operator==(Book& other)
{
    return (title == other.title) && (author == other.author);
}

bool Box::operator>(Box& other)
{
    return getVolume() > other.getVolume();
}
```

### 3. Passing & Returning Objects by Value

**General Syntax:**
```cpp
ClassName funcName(ClassName obj1, ClassName obj2)
{
    if (/* condition */)
        return obj1;
    else
        return obj2;
}
```

**Example ([Lab05/SectionB/Problem01/main.cpp](./SectionB/Problem01/main.cpp)):**
```cpp
Book getCheaperBook(Book b1, Book b2)
{
    if (b1.getPrice() <= b2.getPrice())
        return b1;
    else
        return b2;
}
```

> Passing by value copies arguments into local parameters, which are destroyed when the function returns — that is why destructor messages print right after `getCheaperBook()` or `compareBoxes()`.

### 4. Arrays of Objects

**General Syntax:**
```cpp
// Initialized array using parameterized constructor
ClassName arr[N] = {
    ClassName(args1),
    ClassName(args2)
};

// Uninitialized array (requires default constructor ClassName())
ClassName arr[N];
```

**Example ([Lab05/SectionB/Problem01/main.cpp](./SectionB/Problem01/main.cpp)):**
```cpp
Book library[3] = {
    Book("1984", "George Orwell", 200.0),
    Book("Brave New World", "Aldous Huxley", 180.0),
    Book("The Alchemist", "Paulo Coelho", 250.5)
};
```

### 5. Pointers to Objects (`new`, `delete`, `->`)

**General Syntax:**
```cpp
ClassName* ptr = new ClassName(args);
ptr->method();      // access member via pointer
*ptr;               // dereference to get the object itself
delete ptr;         // invoke destructor and free heap memory
```

**Example ([Lab05/SectionB/Problem01/main.cpp](./SectionB/Problem01/main.cpp)):**
```cpp
Book* ptr = new Book("1984", "George Orwell", 200.0);
cout << ptr->getTitle() << endl;
if (*ptr == library[0])
    cout << "Already exists in library" << endl;
delete ptr;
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
