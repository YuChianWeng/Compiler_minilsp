# Mini Lisp Interpreter (C++)

A lightweight Lisp-style interpreter implemented in C++ using **Flex** (Lexical Analyzer) and **Bison** (Parser Generator). This project supports basic arithmetic, boolean logic, variable definitions, conditional statements, and recursive functions.

## Prerequisites (macOS)

To build this project on macOS, you need the Xcode Command Line Tools installed, which provide `g++`, `flex`, and `bison`.

1. **Open Terminal**.
2. **Install Command Line Tools** (if not already installed):
```bash
xcode-select --install

```


3. **Verify installations**:
```bash
g++ --version
bison --version
flex --version

```



*(Note: macOS comes with pre-installed versions of Flex and Bison. If you need newer versions, you can install them via Homebrew: `brew install flex bison`)*

## Compilation

You can compile the interpreter using the provided script or manually via the terminal.

### Option 1: Automated Build Script (Recommended)

1. Create a file named `compile.sh`:
```bash
touch compile.sh

```


2. Open the file and paste the following code:
```bash
#!/bin/bash

echo "Compiling..."

# Generate parser C source and header
bison -d -o parser.tab.c parser.y

# Generate scanner C source
flex -o scanner.lex.c scanner.l

# Compile the parser object file
g++ -c parser.tab.c -o parser.tab.o

# Compile the scanner object file
g++ -c scanner.lex.c -o scanner.lex.o

# Link object files to create the executable
g++ parser.tab.o scanner.lex.o -o final_project

echo "Build complete! Run ./final_project to start."

```


3. Make the script executable and run it:
```bash
chmod +x compile.sh
./compile.sh

```



### Option 2: Manual Compilation

Run the following commands one by one in your Terminal:

```bash
bison -d -o parser.tab.c parser.y
flex -o scanner.lex.c scanner.l
g++ -c parser.tab.c -o parser.tab.o
g++ -c scanner.lex.c -o scanner.lex.o
g++ parser.tab.o scanner.lex.o -o final_project 

```

## Usage

After compiling, an executable named `final_project` will be created.

### Interactive Mode

Run the program and type commands directly:

```bash
./final_project

```

*(Use `Ctrl+C` or `Ctrl+D` to exit)*

### File Mode

To run a Lisp source file (e.g., `test.lsp`):

```bash
./final_project < test.lsp

```

## Syntax & Examples

### 1. Basic Operations

* **Arithmetic**: `+`, `-`, `*`, `/`, `mod`
* **Comparison**: `>`, `<`, `=`
* **Logic**: `and`, `or`, `not`

```lisp
(print-num (+ 1 2 3 4))
(print-bool (> 10 5))
(print-bool (and #t #t))

```

### 2. Variables

Use `define` to bind values to names.

```lisp
(define x 10)
(define y 5)
(print-num (* x y))

```

### 3. Functions

Use `fun` to create functions. Supports recursion.

```lisp
(define square (fun (x) (* x x)))
(print-num (square 12))

```

### 4. Control Flow

Use `if` for conditional logic.

```lisp
(print-num (if (> 10 20) 1 0))

```

### 5. Recursion Example

Factorial implementation:

```lisp
(define fact (fun (n)
  (if (= n 1)
      1
      (* n (fact (- n 1))))))

(print-num (fact 5)) 

```

## Cleaning Up

To remove the generated object files and C source files, you can run:

```bash
rm parser.tab.c parser.tab.h parser.tab.o scanner.lex.c scanner.lex.o final_project

```