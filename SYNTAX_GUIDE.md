# EDULANG - Complete Syntax Guide

## Overview
EDULANG is a beginner-friendly compiled programming language designed for educational purposes. This guide covers all syntax and language features.

---

## 1. Program Structure

Every EDULANG program must have this basic structure:

```edulang
program ProgramName
    // declarations and statements here
endprogram
```

**Example:**
```edulang
program HelloWorld
    write "Hello, World!"
endprogram
```

---

## 2. Data Types

EDULANG supports 4 basic data types:

| Type | Description | Example |
|------|-------------|---------|
| `int` | Integer numbers | `5`, `-42`, `0` |
| `float` | Decimal numbers | `3.14`, `-2.5`, `0.0` |
| `bool` | Boolean (true/false) | `true`, `false` |
| `string` | Text | `"Hello"`, `"World"` |

---

## 3. Variable Declaration

### Declare without initialization:
```edulang
int x
float price
bool isActive
string name
```

### Declare with initialization:
```edulang
int age = 25
float pi = 3.14
bool isValid = true
string greeting = "Hello"
```

**Rules:**
- Variable names: start with letter or `_`, contain letters, numbers, underscore
- Names are case-sensitive
- Cannot use keywords as names

---

## 4. Arrays

### Declare an array:
```edulang
array int numbers[5]      // Array of 5 integers
array float scores[10]    // Array of 10 floats
array string names[3]     // Array of 3 strings
```

### Access array elements:
```edulang
numbers[0] = 10      // Set first element
numbers[1] = 20      // Set second element
write numbers[0]     // Print first element
```

**Rules:**
- Array index starts at 0
- Size must be a positive integer
- Cannot change array size after declaration

---

## 5. Operators

### Arithmetic Operators:
```edulang
+     // Addition:      5 + 3 = 8
-     // Subtraction:   5 - 3 = 2
*     // Multiplication: 5 * 3 = 15
/     // Division:      15 / 3 = 5
%     // Modulo:        15 % 4 = 3
```

### Comparison Operators:
```edulang
==    // Equal to:         5 == 5 (true)
!=    // Not equal:        5 != 3 (true)
<     // Less than:        3 < 5 (true)
>     // Greater than:     5 > 3 (true)
<=    // Less or equal:    5 <= 5 (true)
>=    // Greater or equal: 5 >= 3 (true)
```

### Logical Operators:
```edulang
and   // Logical AND:   true and true (true)
or    // Logical OR:    true or false (true)
not   // Logical NOT:   not false (true)
```

### Assignment Operator:
```edulang
=     // Assignment:    x = 10
```

---

## 6. Control Flow

### If-Then-Else Statement:

```edulang
if condition then
    // statements if condition is true
else
    // statements if condition is false
endif
```

**Example:**
```edulang
int age = 18
if age >= 18 then
    write "You are an adult"
else
    write "You are a minor"
endif
```

**Rules:**
- `then` keyword is required
- `else` is optional
- Must end with `endif`

### While Loop:

```edulang
while condition do
    // statements to repeat
endwhile
```

**Example:**
```edulang
int i = 1
while i <= 5 do
    write i
    i = i + 1
endwhile
```

**Output:**
```
1
2
3
4
5
```

**Rules:**
- `do` keyword is required after condition
- Loop continues while condition is true
- Must end with `endwhile`

---

## 7. Functions

### Function Declaration:

```edulang
function functionName(type param1, type param2) returns returnType
    // function body
    return value
endfunction
```

**Example - Simple Function:**
```edulang
function add(int a, int b) returns int
    int result = a + b
    return result
endfunction
```

**Example - Function with no parameters:**
```edulang
function greet() returns string
    return "Hello"
endfunction
```

**Example - Function with void return:**
```edulang
function printNumber(int x) returns void
    write x
endfunction
```

### Calling a Function:

```edulang
int sum = add(5, 3)         // sum = 8
string msg = greet()        // msg = "Hello"
printNumber(42)             // prints 42
```

**Rules:**
- Function must be declared before program statements use it
- Parameters are optional
- `returns` keyword specifies return type
- Must end with `endfunction`
- `return` statement sends value back to caller

---

## 8. Input/Output

### Write Statement (Print):

```edulang
write expression
```

**Examples:**
```edulang
write 42                    // Prints: 42
write "Hello, World!"       // Prints: Hello, World!
int x = 10
write x                     // Prints: 10
write x + 5                 // Prints: 15
```

**Prints:**
- Integers: as numbers (`42`)
- Floats: as decimals (`3.14`)
- Strings: without quotes (`Hello`)
- Boolean: as `true` or `false`

### Read Statement (Input):

```edulang
read variableName
```

**Example:**
```edulang
int age
read age               // Waits for user input
write age              // Prints what user entered
```

**Rules:**
- Reads a value from keyboard
- Variable must be declared first
- Works with int, float, bool, string

---

## 9. Comments

### Single-line Comments:

```edulang
// This is a comment
int x = 5  // This is also a comment
```

**Rules:**
- Start with `//`
- Everything after `//` on that line is ignored
- Useful for explaining code

---

## 10. Type Conversion

EDULANG supports automatic type promotion:

```edulang
int a = 5
float b = 2.5
float result = a + b      // int automatically converts to float
                          // result = 7.5
```

---

## 11. Complete Examples

### Example 1: Simple Program
```edulang
program SimpleProgram
    int x = 10
    int y = 20
    int sum = x + y
    write sum
endprogram
```

**Output:** `30`

---

### Example 2: Using Loops
```edulang
program CountUp
    int i = 1
    while i <= 5 do
        write i
        i = i + 1
    endwhile
endprogram
```

**Output:**
```
1
2
3
4
5
```

---

### Example 3: Using Arrays
```edulang
program ArrayExample
    array int numbers[3]
    numbers[0] = 10
    numbers[1] = 20
    numbers[2] = 30
    
    int sum = 0
    int i = 0
    while i < 3 do
        sum = sum + numbers[i]
        i = i + 1
    endwhile
    
    write sum
endprogram
```

**Output:** `60`

---

### Example 4: Using Conditionals
```edulang
program ConditionalExample
    int score = 85
    
    if score >= 90 then
        write "A"
    else
        if score >= 80 then
            write "B"
        else
            write "C"
        endif
    endif
endprogram
```

**Output:** `B`

---

### Example 5: Using Functions
```edulang
program FunctionExample
    
    function square(int x) returns int
        return x * x
    endfunction
    
    int num = 5
    int result = square(num)
    write result
    
endprogram
```

**Output:** `25`

---

## 12. Keywords Reference

| Keyword | Purpose |
|---------|---------|
| `program` | Start program |
| `endprogram` | End program |
| `int` | Integer type |
| `float` | Float type |
| `bool` | Boolean type |
| `string` | String type |
| `array` | Declare array |
| `function` | Declare function |
| `endfunction` | End function |
| `returns` | Function return type |
| `return` | Return from function |
| `if` | Conditional statement |
| `then` | Part of if statement |
| `else` | Alternative condition |
| `endif` | End if statement |
| `while` | Loop statement |
| `do` | Part of while loop |
| `endwhile` | End while loop |
| `write` | Print output |
| `read` | Read input |
| `true` | Boolean true |
| `false` | Boolean false |
| `and` | Logical AND |
| `or` | Logical OR |
| `not` | Logical NOT |

---

## 13. Error Messages

### Common Errors and Solutions:

| Error | Cause | Solution |
|-------|-------|----------|
| `Expected 'endprogram'` | Missing endprogram | Add `endprogram` at end |
| `Undeclared variable` | Using variable before declaring | Declare variable first: `int x` |
| `Type mismatch` | Assigning wrong type | Use correct type or convert |
| `Unexpected token` | Syntax error | Check spelling and structure |
| `Expected 'do'` | While missing `do` | Write: `while condition do` |
| `Expected 'then'` | If missing `then` | Write: `if condition then` |

---

## 14. Quick Tips

✅ **DO:**
- Use meaningful variable names: `studentAge` instead of `a`
- Comment complex logic
- Declare variables before using them
- Close all blocks: `endif`, `endwhile`, `endfunction`, `endprogram`

❌ **DON'T:**
- Forget `endprogram` at the end
- Use spaces in variable names
- Mix up `=` (assignment) with `==` (comparison)
- Access array index out of bounds

---

## 15. Compilation & Running

### Step 1: Create `.edu` file
```edulang
program MyProgram
    write "Hello"
endprogram
```

### Step 2: Compile to C
```bash
.\build\edulang myprogram.edu -o myprogram.c
```

### Step 3: Compile C to executable
```bash
gcc -o myprogram myprogram.c -lm
```

### Step 4: Run
```bash
.\myprogram.exe
```

---

## Summary

EDULANG provides a simple, clean syntax for learning programming fundamentals:
- 4 data types (int, float, bool, string)
- Variables and arrays
- Operators (arithmetic, comparison, logical)
- Control flow (if-else, while loops)
- Functions with parameters and return types
- Input/output operations
- Comments for documentation

This guide covers all EDULANG syntax. Happy coding! 🎉
