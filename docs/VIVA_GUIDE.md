# ParseX - Viva Voce Preparation Guide

## Overview

This guide helps you prepare to explain your ParseX compiler project during your final viva. It covers key concepts, potential questions, demonstration scripts, and talking points.

---

## Section 1: Project Understanding

### 1.1 What is ParseX?

**Answer to have ready:**
> "ParseX is an educational programming language designed to teach compiler construction. It's a simple, statically-typed language that compiles to C code, clearly demonstrating all major compiler phases: lexical analysis, parsing, semantic analysis, and code generation."

**Key points to emphasize:**
- Educational focus (not production-ready)
- Complete compiler pipeline (tokenization â†’ parsing â†’ semantic analysis â†’ code generation)
- Output is readable C code (not assembly or bytecode)
- Suitable for beginners to learn programming concepts

### 1.2 Why C as target language?

**Answer:**
> "We chose C as the target language because:
> 1. C is universally available and well-established
> 2. GCC is a mature, reliable compiler (no need to build backend)
> 3. We can focus on high-level compiler design rather than low-level code generation
> 4. The generated C code is human-readable and verifiable
> 5. Students can understand the entire pipeline easily"

### 1.3 What makes this an educational project?

**Answer:**
> "This project is educational because it:
> 1. Demonstrates each compiler phase separately
> 2. Uses clear, understandable algorithms (recursive descent parsing, visitor pattern)
> 3. Produces readable intermediate code (C)
> 4. Has manageable complexity (not millions of lines)
> 5. Can be extended with new features easily
> 6. Teaches real compiler design principles"

---

## Section 2: Technical Explanation by Phase

### Phase 1: Lexical Analysis (Lexer)

**What does it do?**
> "The lexer reads source code character-by-character and produces a stream of tokens. Each token has a type (keyword, identifier, operator, etc.), the actual text, and line/column information for error reporting."

**Key files:**
- `token.h` - Token class and TokenType enum
- `lexer.h / lexer.cpp` - Tokenization logic

**How it works (explain with example):**

Input: `int x = 5`

1. Read 'i' - part of identifier/keyword
2. Continue reading: "int"
3. Check keyword map - it's a keyword (KEYWORD_INT)
4. Create Token(KEYWORD_INT, "int", 1, 1)
5. Skip space
6. Read 'x' - identifier
7. Create Token(IDENTIFIER, "x", 1, 5)
8. Read '=' - operator
9. Create Token(ASSIGN, "=", 1, 7)
10. Read '5' - number
11. Create Token(INTEGER, "5", 1, 9, literal="5")

Output tokens:
```
[INT, x, =, 5]
```

**Algorithm explanation:**
- **Keyword recognition:** Use hash map for O(1) lookup
- **Number parsing:** Handle both integers and floats
- **String handling:** Process escape sequences (\" â†’ ", \n â†’ newline)
- **Operator matching:** Single-char and two-char operators (== vs =)
- **Error handling:** Report invalid characters with line/column

**Common questions:**
- Q: "Why track line and column numbers?"
  - A: "For error reporting. When semantic analysis finds an error, we can tell the user exactly where in the source code the problem is."

- Q: "How do you distinguish 'int' from variable 'int'?"
  - A: "We check against a keyword map. If it's in the map, it's a keyword; otherwise it's an identifier."

- Q: "What about comments?"
  - A: "The lexer skips them (// to end of line). They don't produce tokens."

### Phase 2: Parsing (Parser)

**What does it do?**
> "The parser takes the token stream and builds an Abstract Syntax Tree (AST). It verifies that tokens follow the grammar rules and structures them hierarchically."

**Key files:**
- `parser.h / parser.cpp` - Recursive descent parser
- `ast.h / ast.cpp` - AST node definitions

**Algorithm: Recursive Descent Parsing**

```
Each grammar rule â†’ One function
Each function â†’ Recursively call other functions

Grammar:
  expression = term ( "+" term )*
  term = factor ( "*" factor )*
  factor = number | "(" expression ")"

Code:
  parseExpression() { parseTerm(); while(+) parseTerm(); }
  parseTerm() { parseFactor(); while(*) parseFactor(); }
  parseFactor() { NUMBER or ( parseExpression() ) }
```

**Operator Precedence (via function nesting):**
1. `parsePrimary()` - highest (literals, variables, parentheses)
2. `parseUnary()` - unary operators (-, not)
3. `parseFactor()` - *, /, %
4. `parseTerm()` - +, -
5. `parseComparison()` - <, >, <=, >=
6. `parseEquality()` - ==, !=
7. `parseLogicalAnd()` - and
8. `parseLogicalOr()` - lowest

**How it works (show with example):**

Input tokens: `5 + 3 * 2`

Parsing:
```
parseExpression()
  â†’ parseLogicalOr()
    â†’ parseLogicalAnd()
      â†’ parseEquality()
        â†’ parseComparison()
          â†’ parseTerm()
            â†’ parseFactor() â†’ parsePrimary() â†’ Literal(5)
            â†’ PLUS token found
            â†’ parseFactor()
              â†’ parseTerm()
                â†’ parseFactor() â†’ parsePrimary() â†’ Literal(3)
                â†’ MULTIPLY token found
                â†’ parseFactor() â†’ parsePrimary() â†’ Literal(2)
                â†’ BinaryExpr(*, 3, 2)
              â†’ BinaryExpr(+, 5, BinaryExpr(*, 3, 2))
```

AST structure:
```
        +
       / \
      5   *
         / \
        3   2
```

**Common questions:**
- Q: "Why is the parser called 'recursive descent'?"
  - A: "Because each grammar rule is implemented as a function that 'descends' into simpler rules recursively."

- Q: "How do you handle operator precedence?"
  - A: "Through function nesting. Multiplication is in a lower function than addition, so it binds tighter."

- Q: "What if parsing fails?"
  - A: "We report a parse error with line/column, try to recover, and continue. This allows finding multiple errors in one pass."

### Phase 3: Semantic Analysis

**What does it do?**
> "Semantic analysis checks if the program makes sense according to language rules. It verifies that variables are declared before use, types are compatible in operations, and function calls are valid."

**Key files:**
- `semantic_analyzer.h / semantic_analyzer.cpp`
- `symbol_table.h / symbol_table.cpp`

**Symbol Table (how it works):**

```
Global Scope
â”œâ”€ Variable: x (type=int)
â”œâ”€ Variable: y (type=int)
â”œâ”€ Function: add (params=int,int, returns=int)
â”‚
â””â”€ Function add() Scope
   â”œâ”€ Parameter: a (type=int)
   â”œâ”€ Parameter: b (type=int)
   â””â”€ Local Variable: result (type=int)
```

**Checks performed:**

1. **Declaration Check:**
   ```
   Variable 'x' used on line 5
   â†’ Look up 'x' in symbol table
   â†’ Found? âœ“ Continue
   â†’ Not found? âœ— Error: "Variable 'x' not declared"
   ```

2. **Type Compatibility:**
   ```
   int x = 3.14  // Error: cannot assign float to int
   float y = 5   // OK: int promoted to float
   ```

3. **Scope Checking:**
   ```
   Search from innermost to outermost scope
   Inner scope can shadow outer scope
   ```

**Common questions:**
- Q: "What's the difference between parsing and semantic analysis?"
  - A: "Parsing checks if the code is grammatically correct (syntax). Semantic analysis checks if it makes sense (types, variables, etc.). A program can be syntactically correct but semantically wrong."

- Q: "How do you handle variable scoping?"
  - A: "We use a stack of scopes. When entering a function, we push a new scope. Variables in that scope shadow outer variables. When exiting, we pop the scope."

- Q: "Why type check at all? Can't we just use C's type system?"
  - A: "ParseX is simpler than C. By type-checking ourselves, we catch errors early and give better error messages. Also, we can enforce stricter rules."

### Phase 4: Code Generation

**What does it do?**
> "Code generation converts the AST into C source code. We traverse the AST and emit C code for each node type."

**Key files:**
- `code_generator.h / code_generator.cpp`

**Algorithm: Tree Traversal with Visitor Pattern**

```cpp
class CodeGenerator : ASTVisitor {
  visit(VariableNode) { output += node->name; }
  visit(LiteralNode) { output += node->value; }
  visit(BinaryExprNode) {
    visit(left);
    output += " " + op + " ";
    visit(right);
  }
}

// Usage:
codegen.generate(ast);  // Traverses entire tree
```

**Conversion rules:**

| ParseX | Generated C |
|---------|-------------|
| `int x` | `int x;` |
| `write x` | `printf("%d\n", x);` |
| `x + y` | `(x + y)` |
| `if cond then ... else ... endif` | `if (cond) { ... } else { ... }` |
| `function foo(...) returns int` | `int foo(...) { ... }` |

**Example conversion:**

ParseX:
```ParseX
int x = 5
write x + 10
```

Generated C:
```c
int x = 5;
printf("%d\n", (x + 10));
```

**Common questions:**
- Q: "Why wrap expressions in parentheses?"
  - A: "To ensure correct evaluation order regardless of operator precedence. It's safe even if redundant."

- Q: "How do you handle I/O?"
  - A: "Write â†’ printf, Read â†’ scanf. We include stdio.h and use standard C functions."

- Q: "Why use a visitor pattern?"
  - A: "It separates AST structure from code generation logic. We could have multiple visitors (debugger, optimizer, etc.) all working on the same AST."

---

## Section 3: Data Structures

### AST Node Hierarchy

Show the inheritance structure:

```
Node (abstract base)
â”œâ”€ ProgramNode
â”œâ”€ VarDeclNode
â”œâ”€ FunctionNode
â”œâ”€ StatementNode
â”‚  â”œâ”€ AssignmentNode
â”‚  â”œâ”€ IfNode
â”‚  â”œâ”€ WhileNode
â”‚  â”œâ”€ ReturnNode
â”‚  â”œâ”€ WriteNode
â”‚  â””â”€ ReadNode
â””â”€ ExprNode
   â”œâ”€ LiteralNode
   â”œâ”€ VariableNode
   â”œâ”€ BinaryExprNode
   â”œâ”€ UnaryExprNode
   â””â”€ FunctionCallNode
```

**Visitor Pattern:**
- Each node has `accept(ASTVisitor*)`
- Each visitor has `visit(NodeType*)`
- Enables separation of tree from algorithms

### Symbol Table Structure

```cpp
SymbolTable {
  scopes: Stack[
    Scope {
      symbols: HashMap[name â†’ Symbol]
    }
  ]
  
  lookup(name) {
    for scope in scopes (innermost to outermost):
      if name in scope.symbols:
        return scope.symbols[name]
    return NOT_FOUND
  }
}
```

---

## Section 4: Live Demonstration

### Setup
```bash
# Build the compiler
make all

# Verify it works
./build/ParseX examples/hello_world.px -o hello.c -v
```

### Demo Script

**Demo 1: Simple Program (5 minutes)**

```bash
$ cat examples/hello_world.px
program HelloWorld
  write "Hello, World!"
endprogram

$ ./build/ParseX examples/hello_world.px -o hello.c -v
[1/5] Reading source file...
[2/5] Lexical analysis...
  Generated X tokens
Token(KEYWORD_PROGRAM, "program", 1:1)
Token(IDENTIFIER, "HelloWorld", 1:9)
Token(KEYWORD_WRITE, "write", 2:3)
... (show a few tokens)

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
    printf("Hello, World!\n");
    return 0;
}
------- END C CODE -------

$ gcc -o hello hello.c
$ ./hello
Hello, World!
```

**Talking Points:**
- "Notice how the compiler reports each phase"
- "The generated C code is readable - not machine code"
- "The program actually runs and produces correct output"

**Demo 2: Type Checking (3 minutes)**

Modify a program to have a type error:

```bash
$ cat > type_error.px << 'EOF'
program TypeTest
  int x = "hello"  // Type mismatch!
endprogram
EOF

$ ./build/ParseX type_error.px
Semantic error: Type mismatch in initialization of 'x': 
  cannot assign string to int
Semantic errors encountered. Compilation failed.
```

**Talking Points:**
- "The semantic analyzer caught the type error"
- "We prevented the error before C compilation"
- "Error message is clear and helpful"

**Demo 3: Function (3 minutes)**

```bash
$ ./build/ParseX examples/fibonacci.px -o fib.c
Compilation successful!

$ cat fib.c  # Show part of generated code
int fibonacci(int n) {
    if ((n <= 1)) {
        return n;
    } else {
        int f1 = fibonacci((n - 1));
        int f2 = fibonacci((n - 2));
        return (f1 + f2);
    }
}

$ gcc -o fib fib.c -lm
$ ./fib
55
```

**Talking Points:**
- "Recursive function compiled correctly"
- "Function calls properly translated"
- "Correct result (fibonacci(10) = 55)"

### Total Demo Time: ~12 minutes
Leave 3-5 minutes for questions during/after

---

## Section 5: Common Viva Questions & Answers

### Q1: "What is a compiler?"
**Answer:**
> "A compiler is a program that translates source code from one language to another. It typically goes through phases: lexical analysis (tokenization), syntax analysis (parsing), semantic analysis (type checking), intermediate representation, optimization, and code generation."

### Q2: "How is a compiler different from an interpreter?"
**Answer:**
> "A compiler translates the entire program to another form (like executable code or C) before running. An interpreter reads and executes code line-by-line. ParseX is compiled to C, which is then compiled to machine code."

### Q3: "Why do you use recursive descent parsing instead of LL(1) or LR parsing?"
**Answer:**
> "Recursive descent is intuitive and easy to understand. Each grammar rule directly corresponds to a function. While LL(1) or LR might be more efficient, they're more complex. For an educational project, clarity is more important than efficiency."

### Q4: "How do you handle errors?"
**Answer:**
> "At each phase:
> - **Lexer:** Reports invalid characters with line/column
> - **Parser:** Reports syntax errors and tries to recover
> - **Semantic Analyzer:** Reports type errors, undeclared variables, etc.
> - **Code Generator:** Usually succeeds if semantic analysis passed"

### Q5: "Can you extend ParseX? What features would you add?"
**Answer:**
> "Yes, possible extensions:
> - Structs for basic data structures
> - Enums
> - String operations (concatenation, substring)
> - File I/O
> - Better error messages with suggestions
> - Optimization passes
> - Debugging symbols"

### Q6: "How does type checking work?"
**Answer:**
> "During semantic analysis, each expression is assigned a type. When an operation combines two values, we check if the operation is valid for those types:
> - int + int â†’ int
> - float + float â†’ float
> - int + float â†’ float (promotion)
> - string + string â†’ concatenation
> - bool: only for logical operations
> 
> If types don't match, we report an error."

### Q7: "What's the difference between syntax and semantic errors?"
**Answer:**
> "**Syntax error:** Code doesn't follow grammar rules
> - Example: `int x = ;` (missing value)
> - Caught by parser
> 
> **Semantic error:** Code is grammatically correct but doesn't make sense
> - Example: `int x = "hello";` (type mismatch)
> - Caught by semantic analyzer"

### Q8: "How do you handle variable scoping?"
**Answer:**
> "We use a symbol table with a stack of scopes. When entering a function:
> 1. Push a new scope
> 2. Add function parameters to it
> 3. Add local variables as they're declared
> 4. Look up variables from innermost scope outward
> 5. When exiting function, pop the scope
> 
> This allows shadowing (inner variable can hide outer variable)."

### Q9: "Why is the generated C code indented nicely?"
**Answer:**
> "Readability and debugging. If there's an issue, the programmer can look at the generated C code. Nice formatting makes it easy to understand and debug."

### Q10: "What about performance? Isn't interpreted code faster?"
**Answer:**
> "Actually, compiled code is usually faster because it's compiled to machine code. ParseXâ†’Câ†’machine code is faster than interpreting. Also, our focus is on education and clarity, not maximum performance."

### Q11: "How would you handle more complex features like classes?"
**Answer:**
> "To add classes, we'd:
> 1. Extend the grammar to support class syntax
> 2. Add class symbols to the symbol table
> 3. Implement method resolution and inheritance checking
> 4. Generate C++ code (or C with structs + function pointers)
> 
> This is what C++ compilers do internally."

### Q12: "Can you compile ParseX to something other than C?"
**Answer:**
> "Yes! We could generate:
> - LLVM IR (intermediate representation)
> - JVM bytecode
> - WebAssembly
> - Machine code directly
> - Other languages
> 
> The compiler architecture supports this - we'd just replace the code generator."

### Q13: "What's the most complex part of the compiler?"
**Answer:**
> "Probably semantic analysis. It requires:
> - Symbol table management with scoping
> - Type inference and compatibility checking
> - Function signature validation
> - Complex error recovery
> 
> The parser is straightforward (recursive descent), and code generation is mechanical."

### Q14: "How many lines of code is this project?"
**Answer:**
> "About 3000-4000 lines of C++ code (including comments and whitespace). This demonstrates that compilers don't need to be huge projects - focusing on clarity over features keeps it manageable."

### Q15: "What would a production compiler do differently?"
**Answer:**
> "Production compilers like GCC or LLVM:
> - Support more language features
> - Have multiple optimization passes
> - Generate highly optimized code
> - Support multiple target architectures
> - Have extensive error recovery
> - Are thousands of times larger
> 
> But the fundamental phases are the same as ours."

---

## Section 6: Preparation Tips

### What to Practice
1. **Build and run the compiler** - Make sure you can do it from scratch
2. **Understand each phase** - Be ready to explain lexer, parser, semantic analyzer, codegen
3. **Know the AST structure** - Understand node hierarchy and relationships
4. **Walk through an example** - Practice the hello_world â†’ tokens â†’ AST â†’ C code flow
5. **Handle questions gracefully** - Don't memorize, explain concepts

### What to Bring
- **Laptop with code** - To show live compilation
- **Printouts of key diagrams** - AST structure, phase diagram, token examples
- **Example programs** - Have 2-3 examples ready to compile
- **Generated C code** - Show what the compiler produces
- **Documentation** - Have LANGUAGE_DESIGN.md handy for reference

### How to Present

**Opening Statement:**
> "I built ParseX, an educational compiler that translates a simple programming language to C. The project demonstrates all compiler phases and produces readable, compilable C code. It's written in C++ and uses standard design patterns like the visitor pattern for AST traversal."

**Flow:**
1. Explain what ParseX is (1 min)
2. Show compilation pipeline diagram (1 min)
3. Explain each phase briefly (5 mins)
4. Live demo (10 mins)
5. Q&A (remaining time)

**Tips:**
- Be confident - you built this!
- Use examples, not abstract theory
- Show code but don't read it verbatim
- Admit unknowns - "That's a good question, I didn't implement that"
- Keep enthusiasm high

---

## Section 7: Quick Reference

### Phase Summary
| Phase | Input | Output | Time | Checks |
|-------|-------|--------|------|--------|
| Lexer | Text | Tokens | 1 | Valid chars, keywords |
| Parser | Tokens | AST | 2 | Grammar compliance |
| Semantic | AST | AST+types | 3 | Declarations, types, scope |
| Codegen | AST | C code | 4 | - |

### Data Types
```
int    â†’ int
float  â†’ float
bool   â†’ int (0/1)
string â†’ char*
```

### Key Visitor Methods
```cpp
visit(BinaryExprNode)   // Expressions
visit(IfNode)           // Control flow
visit(VarDeclNode)      // Declarations
visit(FunctionNode)     // Functions
visit(WriteNode)        // I/O
```

### Grammar Summary
```
program = "program" ID statements "endprogram"
function = "function" ID "(" params ")" "returns" type statements "endfunction"
statement = if | while | return | write | assignment | declaration
expression = term ((+|-) term)*
term = factor ((*|/|%) factor)*
```

---

## Final Checklist Before Viva

- [ ] Compiler builds without errors
- [ ] Can run examples successfully
- [ ] Can explain each compiler phase (lexer â†’ parser â†’ semantic â†’ codegen)
- [ ] Understand AST structure and visitor pattern
- [ ] Can answer basic compiler questions
- [ ] Have laptop ready for live demo
- [ ] Know how to generate C code and compile it with gcc
- [ ] Practiced explaining in 2-3 minutes
- [ ] Can handle follow-up questions about extensions
- [ ] Know difference between syntax and semantic errors

---

## Good Luck! ðŸŽ“

Remember: You built a working compiler from scratch. That's impressive. Be confident, explain clearly, and enjoy discussing your project!

If asked something you don't know, it's perfectly fine to say: "That's interesting, I didn't explore that area. Here's how I might approach it..."

The examiners want to see:
- âœ“ Understanding of compiler phases
- âœ“ Clean code architecture
- âœ“ Ability to explain technical concepts
- âœ“ Working implementation
- âœ“ Enthusiasm for the project
