# ParseX - Complete Syntax Guide

## Overview
ParseX is a beginner-friendly compiled programming language designed for educational purposes. This guide covers all syntax and language features.

---

## 1. Program Structure

Every ParseX program must have this basic structure:

```ParseX
program ProgramName
    // declarations and statements here
endprogram
```

**Example:**
```ParseX
program HelloWorld
    write "Hello, World!"
endprogram
```

---

## 2. Data Types

ParseX supports 4 basic data types:

| Type | Description | Example |
|------|-------------|---------|
| `int` | Integer numbers | `5`, `-42`, `0` |
| `float` | Decimal numbers | `3.14`, `-2.5`, `0.0` |
| `bool` | Boolean (true/false) | `true`, `false` |
| `string` | Text | `"Hello"`, `"World"` |

---

## 3. Variable Declaration

### Declare without initialization:
```ParseX
int x
float price
bool isActive
string name
```

### Declare with initialization:
```ParseX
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
```ParseX
array int numbers[5]      // Array of 5 integers
array float scores[10]    // Array of 10 floats
array string names[3]     // Array of 3 strings
```

### Initialize array elements:
```ParseX
array int numbers[3]
numbers[0] = 10      // Set first element
numbers[1] = 20      // Set second element
numbers[2] = 30      // Set third element
```

### Access array elements:
```ParseX
write numbers[0]     // Print first element
int sum = numbers[0] + numbers[1]
```

**Rules:**
- Array must be declared before use
- Array index starts at 0
- Size must be a positive integer constant (not a variable)
- Cannot change array size after declaration
- Array access: `arrayName[index]`
- All elements initialized to 0 (int), 0.0 (float), "" (string), false (bool)
- **Arrays cannot be passed as function parameters** - pass individual elements or use global arrays instead
- Arrays can be used in loops to process multiple values

---

## 5. Operators

### Arithmetic Operators:
```ParseX
+     // Addition:      5 + 3 = 8
-     // Subtraction:   5 - 3 = 2
*     // Multiplication: 5 * 3 = 15
/     // Division:      15 / 3 = 5
%     // Modulo:        15 % 4 = 3
```

### Comparison Operators:
```ParseX
==    // Equal to:         5 == 5 (true)
!=    // Not equal:        5 != 3 (true)
<     // Less than:        3 < 5 (true)
>     // Greater than:     5 > 3 (true)
<=    // Less or equal:    5 <= 5 (true)
>=    // Greater or equal: 5 >= 3 (true)
```

### Logical Operators:
```ParseX
and   // Logical AND:   true and true (true)
or    // Logical OR:    true or false (true)
not   // Logical NOT:   not false (true)
```

### Assignment Operator:
```ParseX
=     // Assignment:    x = 10
```

---

## 6. Control Flow

### If-Then-Else Statement:

```ParseX
if condition then
    // statements if condition is true
else
    // statements if condition is false
endif
```

**Example:**
```ParseX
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

```ParseX
while condition do
    // statements to repeat
endwhile
```

**Example:**
```ParseX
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

```ParseX
function functionName(type param1, type param2) returns returnType
    // function body
    return value
endfunction
```

**Example - Simple Function:**
```ParseX
function add(int a, int b) returns int
    int result = a + b
    return result
endfunction
```

**Example - Function with no parameters:**
```ParseX
function greet() returns string
    return "Hello"
endfunction
```

**Example - Function with void return:**
```ParseX
function printNumber(int x) returns void
    write x
endfunction
```

**Supported Parameter Types:**
```ParseX
function process(int x) returns int          // int parameter
    return x * 2
endfunction

function calculate(float a, float b) returns float  // float parameters
    return a + b
endfunction

function check(bool flag) returns string     // bool parameter
    if flag then
        return "true"
    else
        return "false"
    endif
endfunction
```

### Calling a Function:

```ParseX
int sum = add(5, 3)         // sum = 8
string msg = greet()        // msg = "Hello"
printNumber(42)             // prints 42
```

**Rules:**
- Function must be declared before program statements use it
- Parameters are optional
- Supported parameter types: `int`, `float`, `bool`, `string`
- **Arrays cannot be passed as function parameters**
- `returns` keyword specifies return type
- Supported return types: `int`, `float`, `bool`, `string`, `void`
- Must end with `endfunction`
- `return` statement sends value back to caller
- Functions declared at top level before main program code

---

## 8. Input/Output

### Write Statement (Print):

```ParseX
write expression
```

**Examples:**
```ParseX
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

```ParseX
read variableName
```

**Example:**
```ParseX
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

```ParseX
// This is a comment
int x = 5  // This is also a comment
```

**Rules:**
- Start with `//`
- Everything after `//` on that line is ignored
- Useful for explaining code

---

## 10. Type Conversion

ParseX supports automatic type promotion (implicit conversion):

```ParseX
int a = 5
float b = 2.5
float result = a + b      // int automatically converts to float
                          // result = 7.5
```

**Promotion Rules:**
- `int` → `float` (automatic)
- `int` → `bool` (0 = false, non-zero = true)
- No automatic string conversions

**Type Compatibility:**
- Variable assignment must match declared type or be promotable
- Function parameters must match declared types
- Function return type must match the returned expression type

---

## 11. Complete Examples

### Example 1: Simple Program
```ParseX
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
```ParseX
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
```ParseX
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
```ParseX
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
```ParseX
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
| `Array type in parameters` | Passing array to function | Use only scalar types (int, float, bool, string) |
| `Undeclared function` | Calling function before declaration | Declare function before calling it |

---

## 13a. Known Limitations

ParseX currently has the following limitations:

| Feature | Status | Notes |
|---------|--------|-------|
| Array parameters | ❌ Not supported | Cannot pass arrays to functions |
| Multidimensional arrays | ❌ Not supported | Only 1D arrays are supported |
| Array initialization | ❌ Not directly supported | Set element values individually |
| For loops | ❌ Not supported | Use while loops instead |
| Do-while loops | ❌ Not supported | Use while loops instead |
| Switch statements | ❌ Not supported | Use if-else instead |
| User-defined types | ❌ Not supported | Use basic types only |
| Global variables | ⚠️ Limited | Declare at program level |
| String operations | ⚠️ Basic only | Concatenation not directly supported |
| Multiple return values | ❌ Not supported | Functions return single value |
| Recursive functions | ⚠️ Possible but limited | Test carefully |

---

## 14. Quick Tips

✅ **DO:**
- Use meaningful variable names: `studentAge` instead of `a`
- Comment complex logic
- Declare variables before using them
- Close all blocks: `endif`, `endwhile`, `endfunction`, `endprogram`
- Declare functions before calling them
- Use while loops for iteration
- Test with the `-v` flag to see detailed compilation output

❌ **DON'T:**
- Forget `endprogram` at the end
- Use spaces in variable names (use camelCase or snake_case)
- Mix up `=` (assignment) with `==` (comparison)
- Access array index out of bounds
- Pass arrays as function parameters
- Try to modify array sizes at runtime
- Declare variables after they're used
- Mix data types without understanding promotion rules

---

## 15. Compilation & Running

### Step 1: Create `.px` file
```ParseX
program MyProgram
    write "Hello"
endprogram
```

### Step 2: Compile ParseX to C
```bash
.\build\ParseX myprogram.px -o myprogram.c -v
```

**Compilation flags:**
- No flags: Basic compilation
- `-v`: Verbose output (shows tokens, AST, semantic analysis)
- `-o filename`: Specify output C file name

### Step 3: Check for compilation errors
If the compiler fails:
- Check syntax against SYNTAX_GUIDE.md
- Verify all blocks are properly closed (endif, endwhile, endfunction, endprogram)
- Ensure variables are declared before use
- Check function declarations are before use

### Step 4: Compile generated C code
```bash
gcc -o myprogram myprogram.c -lm
```

The `-lm` flag links the math library (required by ParseX).

### Step 5: Run the executable
Windows:
```bash
.\myprogram.exe
```

Linux/Mac:
```bash
./myprogram
```

### Example Complete Workflow:
```bash
# Create a program
echo 'program test' > test.px
echo 'write "Hello"' >> test.px
echo 'endprogram' >> test.px

# Compile to C
.\build\ParseX test.px -o test.c

# Compile C to executable
gcc -o test test.c -lm

# Run it
.\test.exe
```

---

## 16. Summary

ParseX is a beginner-friendly, educational programming language with the following features:

**Supported:**
- ✅ 4 data types: int, float, bool, string
- ✅ Variables with optional initialization
- ✅ 1D arrays with static sizes
- ✅ Arithmetic, comparison, and logical operators
- ✅ If-then-else conditional statements
- ✅ While loops
- ✅ Functions with parameters and return types
- ✅ Input/output (read/write statements)
- ✅ Single-line comments
- ✅ Automatic type promotion (int → float)

**Not Supported:**
- ❌ Multi-dimensional arrays
- ❌ Arrays as function parameters
- ❌ For loops, do-while loops, switch statements
- ❌ User-defined types/structures
- ❌ Direct string concatenation
- ❌ Recursive functions (use with caution)

**To Get Started:**
1. Write a `.px` file with proper syntax
2. Compile to C: `ParseX program.px -o program.c`
3. Compile C: `gcc -o program program.c -lm`
4. Run: `./program`

See examples in the `examples/` directory for working programs.

Happy coding! 🎉
