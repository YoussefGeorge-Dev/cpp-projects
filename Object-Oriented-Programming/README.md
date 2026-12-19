# 💻 Object-Oriented Programming Labs

<div align="center">

![C++](https://img.shields.io/badge/C++-17-black?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-000000?style=for-the-badge)

**C++ OOP lab solutions and coursework from The British University in Egypt (BUE)**

</div>

---

## 🚀 How to Run

### Visual Studio Code

1. Install the [C/C++ Extension Pack](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools-extension-pack)
2. Open a problem folder (each problem splits its classes across `.h`, `.cpp`, and `main.cpp`)
3. Compile and run all `.cpp` files together in the integrated terminal

### Command Line

Navigate to a problem directory and compile all `.cpp` files together:

```bash
cd Lab03/Problem01
g++ *.cpp -o output && ./output
```

---

## 📚 Labs

Each lab is split into individual problem directories following multi-file class organization: header files (`.h`) for class declarations, source files (`.cpp`) for member function definitions, and `main.cpp` as the driver program.

| Lab       | Topics                                                                                     | Problem 1                                      | Problem 2                                 | Problem 3                                          | Problem 4                                   | Notes                        |
| :-------- | :----------------------------------------------------------------------------------------- | :--------------------------------------------- | :---------------------------------------- | :------------------------------------------------- | :------------------------------------------ | :--------------------------- |
| **Lab03** | Classes & Objects · Constructors · Encapsulation · Validation · Multi-File                 | [Circle](./Lab03/Problem01)                    | [Inventory](./Lab03/Problem02)            | —                                                  | —                                           | [NOTES.md](./Lab03/NOTES.md) |
| **Lab04** | Overloaded Constructors · Destructors · Static Members · Method Overloading                | [Car](./Lab04/Problem01)                       | [Employee](./Lab04/Problem02)             | —                                                  | —                                           | [NOTES.md](./Lab04/NOTES.md) |
| **Lab05** | UML Implementation · Static Members · Operator Overloading (`==`, `>`)                     | [BankAccount](./Lab05/SectionA/Problem01)      | [VideoGame](./Lab05/SectionA/Problem02)   | [Book](./Lab05/SectionB/Problem01)                 | [Box](./Lab05/SectionB/Problem02)           | [NOTES.md](./Lab05/NOTES.md) |
| **Lab06** | Inheritance · Constructor/Destructor Order · Aggregation · Composition                     | [ProductionWorker](./Lab06/SectionB/Problem01) | [ElectricCar](./Lab06/SectionB/Problem02) | [Employee & Birthday](./Lab06/SectionC/Problem03A) | [Car & Engine](./Lab06/SectionC/Problem03B) | [NOTES.md](./Lab06/NOTES.md) |
| **Lab07** | Multiple Inheritance · Scope Resolution (`::`) · Diamond Problem · Virtual Base Classes    | [Bat](./Lab07/Problem01)                       | [ChefWaiter](./Lab07/Problem02)           | [EBook](./Lab07/Problem03)                         | —                                           | [NOTES.md](./Lab07/NOTES.md) |
| **Lab08** | Polymorphism · Virtual Functions · Virtual Destructors · Abstract Base Classes             | [Client & GoldClient](./Lab08/Problem01)       | [Ship Hierarchy](./Lab08/Problem02)       | [Shape Hierarchy](./Lab08/Problem03)               | —                                           | [NOTES.md](./Lab08/NOTES.md) |
| **Lab09** | Case Study: Inheritance · Composition · Polymorphism · Dynamic Memory                      | [BankAccount Case Study](./Lab09)              | —                                         | —                                                  | —                                           | [NOTES.md](./Lab09/NOTES.md) |

---

## 📝 Notes

* All applications are terminal-based C++ programs.
* Because each problem separates class declarations (`.h`) from definitions (`.cpp`), compile all `.cpp` files in the problem folder together rather than compiling `main.cpp` alone.
* `Lab05` and `Lab06` are further grouped by lab sheet sections (`SectionA`, `SectionB`, `SectionC`).
* Quick references: [UML_CHEATSHEET.md](./UML_CHEATSHEET.md) · [OOP_CHEATSHEET.md](./OOP_CHEATSHEET.md).

---

## 📚 References

Resources and references used throughout the labs:

* [cppreference](https://en.cppreference.com/)
* [learncpp](https://www.learncpp.com/)
* [cplusplus](https://cplusplus.com/)
* BUE course slides and lab sheets

---

> *"You wanted a banana but what you got was a gorilla holding the banana and the entire jungle."* — Joe Armstrong
