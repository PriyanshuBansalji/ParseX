# ParseX - An Educational Programming Language & Compiler

Welcome to ParseX! This project demonstrates how to design and build a complete compiler for an educational programming language that compiles to C code.

## Quick Start

### Building the Compiler

**Using Make (Recommended for Linux/macOS):**
```bash
cd d:/ParseX
make all
./build/ParseX examples/hello_world.px -o generated.c
```

**Using CMake:**
```bash
cd d:/ParseX
mkdir build
cd build
cmake ..
cmake --build .
./bin/ParseX ../examples/hello_world.px -o generated.c
```

**Using Compiler Directly (Windows/Visual Studio):**
```bash
cd d:\ParseX\src
g++ -std=c++17 *.cpp -o ..\ParseX.exe
..\ParseX.exe ..\examples\hello_world.px -o hello.c
```

### Running Your First Program

```bash
# Compile ParseX source to C
ParseX hello_world.px -o hello.c -v

# Compile C code to executable
gcc -o hello hello.c

# Run the executable
./hello
# Output: Hello, World!
```

## Language Overview

ParseX is a simple, educational programming language designed to clearly demonstrate compiler phases.

### Key Features
- **Strongly Typed:** int, float, bool, string
- **Functions:** With parameters and return types
- **Control Flow:** if-then-else, while loops
- **Arrays:** Fixed-size arrays with indexing
- **I/O:** write (output), read (input)
- **Clean Syntax:** Designed for beginners

### Example Programs

**Hello World:**
```ParseX
program HelloWorld
  write "Hello, World!"
endprogram
```

**Variables and Arithmetic:**
```ParseX
program Calculator
  int x = 5
  int y = 10
  int sum = x + y
  write sum
endprogram
```

**Functions:**
```ParseX
program FunctionExample
  
  function add(int a, int b) returns int
    return a + b
  endfunction
  
  int result = add(3, 4)
  write result
  
endprogram
```

**Loops:**
```ParseX
program CountToTen
  int i = 1
  while i <= 10 do
    write i
    i = i + 1
  endwhile
endprogram
```

**Arrays:**
```ParseX
program ArrayExample
  array int numbers[5]
  numbers[0] = 10
  numbers[1] = 20
  write numbers[0]
endprogram
```

## Compiler Architecture

The ParseX compiler consists of 5 phases:

```
Source Code (.px)
        â†“
   [LEXER] â†’ Tokens
        â†“
   [PARSER] â†’ AST
        â†“
[SEMANTIC ANALYZER] â†’ Annotated AST
        â†“
 [CODE GENERATOR] â†’ C Code
        â†“
    [GCC] â†’ Executable
```

### Phase 1: Lexical Analysis (Lexer)
- **File:** `src/lexer.h`, `src/lexer.cpp`
- **Purpose:** Tokenizes source code into a stream of tokens
- **Handles:** Keywords, identifiers, numbers, strings, operators
- **Output:** Vector of Token objects

### Phase 2: Parsing (Parser)
- **File:** `src/parser.h`, `src/parser.cpp`
- **Purpose:** Builds Abstract Syntax Tree (AST) from tokens
- **Algorithm:** Recursive Descent Parsing
- **Output:** ProgramNode (root of AST)

### Phase 3: Semantic Analysis
- **File:** `src/semantic_analyzer.h`, `src/semantic_analyzer.cpp`
- **Purpose:** Performs type checking and scope validation
- **Checks:** Variable declarations, type compatibility, function signatures
- **Uses:** Symbol Table for scope management
- **Output:** Annotated AST with type information

### Phase 4: Code Generation
- **File:** `src/code_generator.h`, `src/code_generator.cpp`
- **Purpose:** Converts AST to C source code
- **Algorithm:** Visitor pattern tree traversal
- **Generates:** Standard C code with stdio, stdlib includes
- **Output:** C source file (.c)

## Project Structure

```
d:/ParseX/
â”œâ”€â”€ LANGUAGE_DESIGN.md         # Comprehensive language design doc
â”œâ”€â”€ README.md                   # This file
â”œâ”€â”€ CMakeLists.txt             # CMake build configuration
â”œâ”€â”€ Makefile                   # Make build system
â”‚
â”œâ”€â”€ src/
â”‚   â”œâ”€â”€ main.cpp              # Entry point
â”‚   â”œâ”€â”€ token.h               # Token definitions
â”‚   â”œâ”€â”€ lexer.h/cpp           # Tokenization
â”‚   â”œâ”€â”€ parser.h/cpp          # Parsing (recursive descent)
â”‚   â”œâ”€â”€ ast.h/cpp             # AST node definitions
â”‚   â”œâ”€â”€ symbol_table.h/cpp    # Symbol table & scoping
â”‚   â”œâ”€â”€ semantic_analyzer.h/cpp # Type checking & validation
â”‚   â””â”€â”€ code_generator.h/cpp  # C code generation
â”‚
â”œâ”€â”€ examples/
â”‚   â”œâ”€â”€ hello_world.px       # Hello world
â”‚   â”œâ”€â”€ fibonacci.px         # Recursive function
â”‚   â”œâ”€â”€ variables.px         # Variable declarations
â”‚   â”œâ”€â”€ array_sum.px         # Array operations
â”‚   â”œâ”€â”€ loops.px             # Loop examples
â”‚   â””â”€â”€ generated/            # Generated C files
â”‚
â”œâ”€â”€ tests/                    # Unit tests (ready for testing)
â””â”€â”€ docs/
    â””â”€â”€ VIVA_GUIDE.md         # How to explain in viva
```

## Command Line Usage

```bash
ParseX <input.px> [-o output.c] [-v]

Arguments:
  input.px    Input source file
  -o FILE      Output C file (default: a.c)
  -v           Verbose output (shows tokens, AST info)
  -h           Show help
```

### Examples

```bash
# Compile to default output (a.c)
ParseX program.px

# Compile with custom output
ParseX program.px -o myprogram.c

# Compile with verbose output
ParseX program.px -o myprogram.c -v

# Show help
ParseX -h
```

## How It Works: Complete Example

### 1. Source Code (input.px)
```ParseX
program Add
  int x = 5
  int y = 3
  int sum = x + y
  write sum
endprogram
```

### 2. Tokens (Lexer Output)
```
Token(KEYWORD_PROGRAM, "program", 1:1)
Token(IDENTIFIER, "Add", 1:9)
Token(KEYWORD_INT, "int", 2:3)
Token(IDENTIFIER, "x", 2:7)
Token(ASSIGN, "=", 2:9)
Token(INTEGER, "5", 2:11, literal="5")
... (more tokens)
Token(EOF_TOKEN, "", EOF)
```

### 3. AST (Parser Output)
```
ProgramNode("Add")
â”œâ”€ VarDeclNode("int", "x")
â”‚  â””â”€ LiteralNode("5")
â”œâ”€ VarDeclNode("int", "y")
â”‚  â””â”€ LiteralNode("3")
â”œâ”€ VarDeclNode("int", "sum")
â”‚  â””â”€ BinaryExprNode("+")
â”‚     â”œâ”€ VariableNode("x")
â”‚     â””â”€ VariableNode("y")
â””â”€ WriteNode
   â””â”€ VariableNode("sum")
```

### 4. Generated C Code
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

int main() {
    int x = 5;
    int y = 3;
    int sum = (x + y);
    printf("%d\n", sum);
    return 0;
}
```

### 5. Executable
```bash
$ gcc -o program generated.c
$ ./program
8
```

## Data Types

| Type | Description | C Equivalent | Example |
|------|-------------|--------------|---------|
| int | 32-bit integer | int | 42, -10 |
| float | Floating point | float | 3.14, -2.5 |
| bool | Boolean value | int (0/1) | true, false |
| string | Text string | char* | "Hello" |
| array | Fixed-size collection | Type[] | array int nums[10] |

## Operators

### Arithmetic
- `+` Addition
- `-` Subtraction
- `*` Multiplication
- `/` Division
- `%` Modulo

### Comparison
- `==` Equal
- `!=` Not equal
- `<` Less than
- `>` Greater than
- `<=` Less or equal
- `>=` Greater or equal

### Logical
- `and` Logical AND
- `or` Logical OR
- `not` Logical NOT

## Keywords

### Program Structure
- `program` Start program
- `endprogram` End program
- `function` Declare function
- `endfunction` End function

### Control Flow
- `if` Conditional
- `then` Then branch
- `else` Else branch
- `endif` End if
- `while` Loop
- `do` Loop body
- `endwhile` End loop

### Statements
- `return` Return from function
- `write` Output
- `read` Input

### Types
- `int`, `float`, `bool`, `string`
- `array` Array type
- `returns` Function return type

## Error Handling

The compiler provides clear error messages for different phases:

### Lexical Errors
```
Error: Invalid character '@' at line 5, column 12
Error: Unterminated string at line 8
```

### Parse Errors
```
Parse error at line 3, column 5: Expected ';'
Parse error at line 10: Unexpected token 'while'
```

### Semantic Errors
```
Semantic error: Variable 'x' not declared
Semantic error: Type mismatch: int expected, got float
Semantic error: Function 'foo' not defined
```

## Type System

### Type Compatibility
- `int` can be promoted to `float`
- Arithmetic operations: result matches widest type
- Comparisons: any numeric types comparable
- Boolean: separate type, only for logic operations

### Type Checking Examples
```ParseX
int x = 5          // OK
int y = 3.14       // Error: cannot assign float to int
float z = x        // OK: implicit promotion
bool b = true      // OK
bool result = x > 5  // OK: comparison yields bool
```

## Scoping Rules

- **Global Scope:** Variables declared at program level
- **Function Scope:** Variables declared inside functions are local
- **Shadowing:** Inner scope can shadow outer scope variables
- **Parameter Scope:** Function parameters are in function scope

## Example: Full Compilation Session

```bash
$ cat > fib.px << 'EOF'
program Fibonacci
  function fib(int n) returns int
    if n <= 1 then
      return n
    else
      int a = fib(n - 1)
      int b = fib(n - 2)
      return a + b
    endif
  endfunction
  
  int result = fib(10)
  write result
endprogram
EOF

$ ParseX fib.px -o fib.c -v
[1/5] Reading source file...
[2/5] Lexical analysis...
  Generated 87 tokens
Token(KEYWORD_PROGRAM, "program", ...)
... (token listing)
[3/5] Parsing...
  AST generated successfully
[4/5] Semantic analysis...
  Semantic analysis successful
[5/5] Code generation...
  Generated C code:
------- BEGIN C CODE -------
#include <stdio.h>
...
int main() {
    int result = fibonacci(10);
    printf("%d\n", result);
    return 0;
}
------- END C CODE -------
Writing output file...
Compilation successful!
Generated C code: fib.c

To compile the generated C code:
  gcc -o fib fib.c -lm

$ gcc -o fib fib.c -lm
$ ./fib
55
```

## Testing

Example files are in `examples/`:
- `hello_world.px` - Simple output
- `fibonacci.px` - Recursive function
- `variables.px` - Variable declarations
- `array_sum.px` - Array operations
- `loops.px` - Loop examples

Test with:
```bash
make example-hello
make example-fibonacci
```

## For Your Viva/Presentation

See [VIVA_GUIDE.md](docs/VIVA_GUIDE.md) for:
- Key concepts to explain
- How to demonstrate the compiler
- Common questions and answers
- Live demonstration script

## Further Learning

To understand this project better, read [LANGUAGE_DESIGN.md](LANGUAGE_DESIGN.md) which covers:

1. Language Philosophy & Design
2. Formal Grammar (EBNF)
3. Detailed Lexer Design
4. Parser Architecture
5. Abstract Syntax Tree Structure
6. Semantic Analysis Rules
7. Code Generation Strategy
8. Complete Compilation Examples
9. Implementation Roadmap
10. Viva Preparation Guide

## Common Issues & Solutions

### Build Issues

**Error: "g++ not found"**
- Install MinGW (Windows) or GCC (Linux/Mac)
- Or use Visual Studio

**CMake configuration fails**
- Ensure CMake version >= 3.10
- Run: `cmake --version`

### Compilation Issues

**Error: "Cannot open file"**
- Check file path and filename
- Use correct extension (.px)

**Type mismatch errors**
- ParseX is strictly typed
- Explicit casts not supported (implicit promotion only: int â†’ float)

**Function not defined**
- Functions must be declared before use
- Check function name spelling

## License

This project is provided for educational purposes.

## Author Notes

ParseX demonstrates that building a compiler doesn't require thousands of lines of code. By focusing on clarity and sound design, we've created a tool that:

- Clearly teaches all compiler phases
- Is simple enough for students to understand
- Produces readable, compilable C code
- Can compile interesting programs

Perfect for a final-year Computer Science project!

---

**Built with:** C++17, Standard Library
**Target:** C Code (compiled with GCC)
**Platform:** Windows, Linux, macOS
**Difficulty:** Intermediate
**Learning Time:** 1-2 weeks to understand fully
