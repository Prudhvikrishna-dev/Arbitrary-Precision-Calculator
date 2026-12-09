
# Arbitrary Precision Calculator (APC)

## Description
The Arbitrary Precision Calculator is a C-based application that performs arithmetic operations on large integers beyond the limits of standard built-in data types.

The project uses a **Doubly Linked List** to store individual digits of numbers and perform arithmetic operations without relying on fixed-size integer data types.

## Features
- Addition (`+`)
- Subtraction (`-`)
- Multiplication (`*` or `x`)
- Division (`/`)
- Modulus (`%`)
- Supports positive and negative integers.
- Handles numbers of arbitrary length, subject to available memory.
- Uses dynamic memory allocation for storing digits.

## Data Structure Used
**Doubly Linked List**

Each node stores a single digit of the number along with pointers to the previous and next nodes.

This allows traversal in both directions, making digit-wise arithmetic operations easier.

## Project Structure
- `main.c` – Handles command-line arguments, input validation, and operation selection.
- `apc.h` – Contains structure definitions, macros, and function declarations.
- `create_list.c` – Creates the doubly linked lists from input numbers.
- `addition.c` – Implements addition with carry handling.
- `subtraction.c` – Implements subtraction with borrow handling.
- `multiplication.c` – Implements multiplication using partial products.
- `division.c` – Implements division and modulus using repeated subtraction.
- `apc_utils.c` – Contains utility functions such as insertion, comparison, and displaying the result.
- `makefile` – Automates the compilation process.

## Compilation
Compile the project using:

```bash
make
```

## Execution
Run the executable with two operands and an arithmetic operator:

```bash
./APC.out <operand1> <operator> <operand2>
```

### Examples

**Addition**
```bash
./APC.out 123456789 + 987654321
```

Output:
```text
1111111110
```

**Subtraction**
```bash
./APC.out 100000 - 45678
```

Output:
```text
54322
```

**Multiplication**
```bash
./APC.out 12345 x 6789
```

Output:
```text
83810205
```

**Division**
```bash
./APC.out 1000 / 25
```

Output:
```text
40
```

**Modulus**
```bash
./APC.out 1000 % 30
```

Output:
```text
10
```

## Limitations
- Division uses repeated subtraction, so execution time increases significantly for large quotients.
- Performance depends on the size of the operands and available system memory.

## Author
**Damaraju Prudhvikrishna**
