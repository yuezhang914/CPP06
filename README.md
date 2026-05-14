# CPP Module 06 — C++ Casts

This repository contains my implementation of **CPP Module 06** from the 42 C++ curriculum.

The module focuses on C++ casts and runtime type handling through three exercises:

- **ex00** — Conversion of scalar types
- **ex01** — Serialization
- **ex02** — Identify real type

All exercises are written in **C++98** and compiled with:

```bash
c++ -Wall -Wextra -Werror -std=c++98
```

---

## General Rules

The project follows the main module constraints:

- No `using namespace`
- No `friend`
- No forbidden C allocation functions such as `malloc`, `calloc`, `realloc`, or `free`
- No `printf` family functions
- No STL containers or algorithms
- No C++11 or later features
- Headers use include guards
- Functions are implemented in `.cpp` files, not in headers

---

## Exercise 00 — Conversion of Scalar Types

### Goal

Implement a non-instantiable `ScalarConverter` class with one static method:

```cpp
static void convert(const std::string &literal);
```

The program receives one string argument and converts it to:

```text
char
int
float
double
```

### Main Concepts

This exercise focuses on `static_cast`.

`static_cast` is used for normal type conversions whose rules are known at compile time, such as:

```text
double -> int
int    -> char
double -> float
float  -> double
```

### Supported Inputs

The converter handles:

```text
char literals:    a, *, 'a'
int literals:     0, -42, 42
float literals:   0.0f, -4.2f, 42.0f
double literals:  0.0, -4.2, 42.0
pseudo-literals:  nan, nanf, +inf, +inff, -inf, -inff
```

### Behavior

If a conversion is not meaningful or overflows, the program prints:

```text
impossible
```

If a character conversion is possible but the character is not displayable, it prints:

```text
Non displayable
```

### Example

```bash
./convert 42.0f
```

Output:

```text
char: '*'
int: 42
float: 42.0f
double: 42.0
```

### Build and Run

```bash
cd ex00
make
./convert 42.0f
```

### Useful Tests

```bash
./convert 0
./convert nan
./convert nanf
./convert +inf
./convert -inff
./convert a
./convert "'a'"
./convert 2147483647
./convert 2147483648
./convert 4.2f
./convert 42.0
```

---

## Exercise 01 — Serialization

### Goal

Implement a non-instantiable `Serializer` class with two static methods:

```cpp
static uintptr_t serialize(Data *ptr);
static Data *deserialize(uintptr_t raw);
```

A non-empty `Data` structure is also provided.

### Main Concepts

This exercise focuses on `reinterpret_cast`.

`reinterpret_cast` is used because the exercise converts a pointer address into an integer representation, then converts that integer back into a pointer.

This is not a normal numeric conversion. It is a low-level reinterpretation of the same address.

```text
Data*     -> uintptr_t
uintptr_t -> Data*
```

### Expected Behavior

The program:

1. Creates a `Data` object.
2. Serializes its address into a `uintptr_t`.
3. Deserializes the integer back into a `Data*`.
4. Checks that the restored pointer is equal to the original address.
5. Verifies that the restored pointer can still access and modify the original object.

### Example Output

```text
original: 0x7ffe8a7717fc
raw: 140731221481468
restored: 0x7ffe8a7717fc
equal: true
value before: 42
value after: 100
```

### Build and Run

```bash
cd ex01
make
./serialize
```

### Useful Tests

```bash
grep -RnwE 'reinterpret_cast|uintptr_t' src includes
for i in $(seq 1 10); do ./serialize; done
valgrind --leak-check=full --show-leak-kinds=all ./serialize
```

---

## Exercise 02 — Identify Real Type

### Goal

Implement a polymorphic base class and three derived classes:

```cpp
class Base;
class A;
class B;
class C;
```

The project provides:

```cpp
Base *generate(void);
void identify(Base *p);
void identify(Base &p);
```

### Main Concepts

This exercise focuses on `dynamic_cast`.

`dynamic_cast` is used to safely identify the real derived type behind a base pointer or reference at runtime.

### Static Type vs Dynamic Type

Example:

```cpp
Base *p = new A;
```

Here:

```text
Static type:  Base*
Dynamic type: A
```

The static type is what appears in the code.  
The dynamic type is the real type of the object at runtime.

### Why Base Has a Virtual Destructor

`dynamic_cast` requires the base class to be polymorphic.

A polymorphic class must have at least one virtual function. In this exercise, `Base` has only one public virtual destructor:

```cpp
class Base
{
public:
    virtual ~Base(void);
};
```

This also makes deleting derived objects through a `Base*` safe.

### Pointer Version

```cpp
dynamic_cast<A *>(p)
```

If the cast succeeds, it returns a valid pointer.  
If it fails, it returns `NULL`.

This is used in:

```cpp
void identify(Base *p);
```

### Reference Version

```cpp
dynamic_cast<A &>(p)
```

A reference cannot be `NULL`.

If the cast fails, it throws an exception, so the reference version uses `try` / `catch`.

This is used in:

```cpp
void identify(Base &p);
```

The reference version does not use pointers inside the function, as required.

### Build and Run

```bash
cd ex02
make
./base
```

### Useful Tests

```bash
grep -RnwE 'dynamic_cast|try|catch|#include[[:space:]]*<typeinfo>|typeid[[:space:]]*\(' src includes
for i in $(seq 1 50); do ./base; done | sort | uniq -c
valgrind --leak-check=full --show-leak-kinds=all ./base
```

If the project is correct, `A`, `B`, and `C` should all appear after several runs, and Valgrind should report no leaks.

---

## Quick Full Test

From the project root:

```bash
for d in ex00 ex01 ex02; do
    echo "===== $d ====="
    (cd "$d" && make fclean && make re)
done
```

Check forbidden keywords and required casts:

```bash
grep -RnwE 'using[[:space:]]+namespace|friend|#include[[:space:]]*<typeinfo>|typeid[[:space:]]*\(' ex00 ex01 ex02
grep -RnwE 'malloc[[:space:]]*\(|calloc[[:space:]]*\(|realloc[[:space:]]*\(|free[[:space:]]*\(|printf[[:space:]]*\(' ex00 ex01 ex02
grep -Rnw 'static_cast' ex00
grep -Rnw 'reinterpret_cast' ex01
grep -Rnw 'dynamic_cast' ex02
```

Run examples:

```bash
(cd ex00 && ./convert 0 && ./convert nan && ./convert 42.0f)
(cd ex01 && ./serialize)
(cd ex02 && ./base)
```

---

## Notes

This module is mainly about understanding which cast matches which situation:

```text
ex00: value conversion             -> static_cast
ex01: pointer/address conversion   -> reinterpret_cast
ex02: runtime type identification  -> dynamic_cast
```

ex00 uses `static_cast` because it converts between normal scalar types, such as `double` to `int` or `int` to `char`, where the conversion rules are clear.

ex01 uses `reinterpret_cast` because it converts between a pointer address and its integer representation. This is not normal numeric conversion; it reinterprets the same address.

ex02 uses `dynamic_cast` because it needs to identify at runtime the real derived type behind a `Base*` or `Base&` in an inheritance hierarchy.
