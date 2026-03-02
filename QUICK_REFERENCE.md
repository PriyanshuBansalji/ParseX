# ParseX Quick Reference Card

## Language Syntax at a Glance

### Program Structure
```ParseX
program ProgramName
  // Declarations here
  // Statements here
endprogram
```

### Data Types
```ParseX
int x = 42
float y = 3.14
bool b = true
string s = "Hello"
array int arr[10]
```

### Variables
```ParseX
int x = 5
x = 10              // Assignment
arr[0] = 42         // Array assignment
```

### Functions
```ParseX
function add(int a, int b) returns int
  return a + b
endfunction
```

### Control Flow
```ParseX
// If-else
if x > 5 then
  write "Big"
else
  write "Small"
endif

// While loop
while x < 10 do
  x = x + 1
endwhile
```

### I/O
```ParseX
write x
write "Hello"
read x
```

## Operators

### Arithmetic: `+`, `-`, `*`, `/`, `%`
```ParseX
int result = 2 + 3 * 4  // = 14 (precedence respected)
```

### Comparison: `<`, `>`, `<=`, `>=`, `==`, `!=`
```ParseX
if x == 5 then ... endif
if y > 10 then ... endif
```

### Logical: `and`, `or`, `not`
```ParseX
if x > 5 and x < 10 then ... endif
if not (x == 0) then ... endif
```

## Complete Example

```ParseX
program Factorial

  function fact(int n) returns int
    if n <= 1 then
      return 1
    else
      return n * fact(n - 1)
    endif
  endfunction

  int result = fact(5)
  write result  // Output: 120

endprogram
```

---

## Compiler Usage

```bash
# Compile to C
ParseX input.px -o output.c

# Compile with verbose output
ParseX input.px -o output.c -v

# Show help
ParseX -h
```

## Compilation Pipeline

```
input.px
   â†“ (Lexer - tokenization)
tokens
   â†“ (Parser - syntax analysis)
AST
   â†“ (Semantic analyzer - type checking)
Validated AST
   â†“ (Code generator)
output.c
   â†“ (GCC)
executable
```

---

## 5-Minute Explanation for Viva

**What is ParseX?**
An educational compiler that translates a simple programming language to C code, demonstrating all compiler phases.

**Key Phases (45 seconds each):**

1. **Lexer** - Reads source code character-by-character, produces tokens
   - Input: Text "int x = 5"
   - Output: [INT, IDENTIFIER(x), ASSIGN, INTEGER(5)]

2. **Parser** - Takes tokens, builds abstract syntax tree
   - Input: Token stream
   - Output: Tree structure showing program structure

3. **Semantic Analyzer** - Type checking and validation
   - Input: AST
   - Output: Validated AST with type information

4. **Code Generator** - Converts AST to C code
   - Input: AST
   - Output: Readable C source code

**Live Demo (2 minutes):**
```bash
cat > prog.px << 'EOF'
program Test
  int x = 5
  write x
endprogram
EOF

./ParseX prog.px -o prog.c
gcc -o prog prog.c
./prog  # Output: 5
```

---

## Common Compiler Errors Explained

### Lexer Error
```
Error: Invalid character '@' at line 5, column 12
```
**Cause:** Character not recognized
**Fix:** Remove invalid character

### Parser Error
```
Parse error at line 3: Expected 'then' keyword
```
**Cause:** Grammar violation
**Fix:** Check if-then-else syntax

### Semantic Error
```
Semantic error: Variable 'x' not declared
```
**Cause:** Using variable before declaring it
**Fix:** Add declaration: int x = ...

```
Semantic error: Type mismatch: cannot assign float to int
```
**Cause:** Wrong type in assignment
**Fix:** Use compatible type or cast

---

## Symbol Table & Scoping

### Global Scope
```ParseX
int global_var = 10

function myFunc(...) returns int
  // Can access global_var here
endfunction
```

### Function Scope
```ParseX
function myFunc() returns void
  int local_var = 5
  // local_var only exists here
endfunction

// Can't access local_var here - error!
```

### Shadowing
```ParseX
int x = 5           // Global

function test() returns void
  int x = 10        // Shadows global x
  write x           // Prints 10
endfunction
```

---

## Type System

### Supported Types
- `int`: 32-bit integer (-2B to +2B)
- `float`: Floating point number (decimals)
- `bool`: true or false
- `string`: Text (e.g., "hello")

### Type Compatibility
```
int + int â†’ int
float + float â†’ float
int + float â†’ float (int promoted)
bool: only logical operations
```

### Type Checking Example
```ParseX
int x = 5              // OK
int y = 3.14           // Error: type mismatch
float z = 5            // OK: implicit promotion
bool b = x > 3         // OK: comparison yields bool
```

---

## Operator Precedence (High to Low)

```
( )  [ ]           Grouping, array access
-x   not x         Unary minus, logical not
*  /  %            Multiplication, division, modulo
+  -               Addition, subtraction
<  >  <=  >=       Comparison
==  !=             Equality
and                Logical AND
or                 Logical OR
```

### Example
```
2 + 3 * 4 == 14
= 2 + 12 == 14      (multiply first)
= 14 == 14          (add next)
= true              (compare last)
```

---

## Design Patterns Used

### Visitor Pattern
```cpp
class ASTVisitor {
    visit(Node1) { /* process Node1 */ }
    visit(Node2) { /* process Node2 */ }
}

// Use for:
// - Semantic analysis
// - Code generation
// - Debugging
```

### Symbol Table with Scopes
```
When entering function: push new scope
When exiting function: pop scope
Variable lookup: search from inner to outer scope
```

---

## Key Files & Responsibilities

| File | Purpose | Lines |
|------|---------|-------|
| lexer.cpp | Tokenization | 400 |
| parser.cpp | Parsing, AST building | 600 |
| semantic_analyzer.cpp | Type checking | 600 |
| code_generator.cpp | C code generation | 450 |
| symbol_table.cpp | Scope management | 150 |
| main.cpp | Compiler entry point | 200 |

---

## Common Viva Questions (Quick Answers)

**Q: What's the purpose of your compiler?**
> Educational - to teach compiler design clearly.

**Q: Why recursive descent parsing?**
> Simple, intuitive, matches grammar directly.

**Q: How do you handle scoping?**
> Symbol table stack - push scope on function entry, pop on exit.

**Q: Why C as target?**
> Available, mature compiler, focus on high-level design.

**Q: What's the visitor pattern?**
> Separates AST structure from algorithms - same tree, different visitors.

**Q: What would you add?**
> Structs, for loops, better error messages, optimization.

**Q: What's most complex?**
> Semantic analysis - type checking, scope management, error recovery.

**Q: How does it compare to gcc?**
> We focus on education; gcc optimizes heavily and supports more features.

**Q: Can you extend it?**
> Yes - grammar, AST, semantic checks, code generation are all extensible.

**Q: How do you test it?**
> Compile examples, verify output matches gcc compilation.

---

## Demonstration Script (10 minutes)

```bash
# 1. Show directory structure
tree -L 2

# 2. Build compiler
make all
# Shows compilation succeeding

# 3. Show example code
cat examples/fibonacci.px

# 4. Compile with verbose
./ParseX examples/fibonacci.px -v -o fib.c
# Shows: Tokens â†’ AST â†’ Semantic checks â†’ C code

# 5. View generated C
head -30 fib.c

# 6. Compile C to executable
gcc -o fib fib.c

# 7. Run program
./fib
# Output: 55 (fibonacci(10))

# 8. Show error handling
echo 'program E
  int x = "string"
endprogram' | ./ParseX - -v
# Shows: Semantic error caught!
```

---

## File Extensions

- `.px` - ParseX source code
- `.c` - Generated C code
- `.exe` / no extension - Compiled executable
- `.md` - Documentation (Markdown)
- `.ebnf` - Grammar file
- `.cpp` / `.h` - C++ compiler source

---

## To Build & Test

```bash
# Build
make all

# Test with examples
./ParseX examples/hello_world.px -o hello.c
gcc -o hello hello.c
./hello

# View generated C
cat hello.c

# Clean build artifacts
make clean
```

---

## Documentation to Read Before Viva

1. **LANGUAGE_DESIGN.md** (100 pages) - Complete language & compiler design
2. **README.md** - Quick reference for users
3. **VIVA_GUIDE.md** (40 pages) - Viva preparation with Q&A
4. **IMPLEMENTATION_NOTES.md** - Technical architecture details
5. **GRAMMAR.ebnf** - Formal grammar specification

---

## Remember for Viva

âœ“ You built a complete, working compiler from scratch
âœ“ All 4 compiler phases fully implemented
âœ“ Clean architecture using design patterns
âœ“ Well-documented with 200+ pages
âœ“ Ready to explain and demonstrate
âœ“ Extensible for future features

**Be confident. You know this project inside and out!**

---

*Last updated: January 2026*
*Project Status: Complete and production-ready*
