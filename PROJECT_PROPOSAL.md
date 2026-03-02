# ParseX - Project Proposal

---


## 2. State of the Art

### Related Educational Languages & Tools
| Project | Scope | Language | Approach |
|---------|-------|----------|----------|
| **TinyC** | Minimal C compiler | C | Hand-written lexer/parser, generates x86 |
| **MiniJava** | Subset of Java | Java/OCaml | Educational, generates bytecode |
| **Crafting Interpreters (Lox)** | Tree-walk interpreter | Java/C | Excellent documentation, interpreter-based |
| **Let's Build a Compiler** | 6502 assembly target | Tutorial | Incremental, assembly focus |
| **ANTLR + LLVM examples** | Industry tools | Multiple | Powerful but complex for learners |
| **Flex/Bison tutorials** | Traditional tools | C | Grammar-driven, dated documentation |

### Technical Landscape
- **Lexer frameworks:** Hand-written vs. Flexâ€”hand-written chosen for transparency and control
- **Parser strategies:** Recursive descent (clear, educational) vs. LR parsers (efficient but complex)
- **Semantic analysis:** Symbol table management, scope resolution, type inference
- **Code generation targets:** C code (readable, portable), bytecode (portable but opaque), native (complex)

### Gaps Addressed by ParseX
âœ“ **Readable output:** Generates C code students can inspect and debug  
âœ“ **Complete pipeline:** All phases in ~1500 lines of C++  
âœ“ **Pedagogical focus:** Code prioritizes clarity over performance  
âœ“ **Self-contained:** No external parser generators or heavy dependencies  
âœ“ **Practical examples:** Real runnable programs, not toy snippets

---

## 3. Project Goals and Milestones

### Primary Objectives
1. **Language Design:** Specify ParseX with clear, simple syntax and semantics
2. **Complete Compiler:** Implement all pipeline phases (lexer â†’ parser â†’ semantic analyzer â†’ code generator)
3. **Code Generation:** Produce readable, compilable C code from ParseX programs
4. **Learning Materials:** Comprehensive documentation, examples, and exercises
5. **Testing & Validation:** Full test suite and working example programs

### Milestones
| Milestone | Duration | Deliverables |
|-----------|----------|--------------|
| **M1: Specification** | Week 1â€“2 | Language grammar, syntax guide, design document |
| **M2: Lexer & Parser** | Week 3â€“4 | Working lexer, parser, AST representation, unit tests |
| **M3: Semantic Analysis** | Week 5â€“6 | Symbol table, type checking, error reporting |
| **M4: Code Generator** | Week 7â€“8 | C code generation, compilation to executable |
| **M5: Examples & Testing** | Week 9â€“10 | 5+ example programs, comprehensive test suite |
| **M6: Documentation & Delivery** | Week 11â€“12 | Final report, viva guide, recorded demo, GitHub release |

---

## 4. Project Approach

### Development Strategy
1. **Iterative, phase-based development**
   - Build pipeline incrementally: lexer â†’ parser â†’ semantic â†’ backend
   - Test each phase independently before integration
   - Commit working code frequently

2. **Test-driven implementation**
   - For each language feature, write a test program first
   - Verify parser produces correct AST
   - Check type system enforcement
   - Validate generated C code compiles and runs

3. **Modular architecture**
   - Separate concerns (lexer, parser, AST, semantic, codegen)
   - Allow easy extension (new features, new backends)
   - Minimize coupling between phases

4. **Documentation-first for critical components**
   - Grammar specification before parsing implementation
   - Symbol table design before semantic analysis
   - Code generation strategy before implementation

5. **Pedagogical validation**
   - Ensure error messages are clear and helpful
   - Include examples at each complexity level
   - Create classroom-ready exercises

---

## 5. System Architecture (High Level Diagram)

### Pipeline Overview
```
  â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
  â”‚                    ParseX Compiler Chain                    â”‚
  â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜

 Input: ParseX Source (.px)
    â”‚
    â”œâ”€â”€> [LEXER]        â†’ Token Stream
    â”‚     â”œâ”€ Regex/Char scanning
    â”‚     â”œâ”€ Keyword/identifier recognition
    â”‚     â””â”€ Token validation
    â”‚
    â”œâ”€â”€> [PARSER]       â†’ Abstract Syntax Tree (AST)
    â”‚     â”œâ”€ Recursive descent parsing
    â”‚     â”œâ”€ Grammar: statements, expressions, declarations
    â”‚     â””â”€ Error recovery & reporting
    â”‚
    â”œâ”€â”€> [SEMANTIC]     â†’ Annotated AST + Symbol Table
    â”‚     â”œâ”€ Scope resolution
    â”‚     â”œâ”€ Type checking
    â”‚     â”œâ”€ Function signature validation
    â”‚     â””â”€ Error reporting (undeclared var, type mismatch)
    â”‚
    â”œâ”€â”€> [CODE GEN]     â†’ C Source Code
    â”‚     â”œâ”€ AST traversal
    â”‚     â”œâ”€ C statement/expression emission
    â”‚     â”œâ”€ Runtime library calls (write, read, array ops)
    â”‚     â””â”€ Executable structure
    â”‚
    â””â”€â”€> [GCC/CLANG]    â†’ Final Executable
         â”œâ”€ Compile .c to .o
         â””â”€ Link â†’ executable
```

### Component Details

| Component | Responsibility | Key Classes/Functions |
|-----------|-----------------|----------------------|
| **Lexer** | Tokenize input, recognize keywords/operators | `Lexer`, `Token`, `TokenType` |
| **Parser** | Build AST from tokens, follow grammar rules | `Parser`, `ASTNode`, `Expr`, `Stmt` |
| **Semantic Analyzer** | Type checking, symbol resolution, validation | `SemanticAnalyzer`, `SymbolTable`, `Scope` |
| **Code Generator** | Emit C code from AST | `CodeGenerator`, `CodeContext` |
| **AST** | Represents program structure | Base: `ASTNode`; subtypes: `VarDecl`, `FuncDecl`, `IfStmt`, etc. |
| **Symbol Table** | Track declared identifiers, types, scopes | `Symbol`, `Scope`, `SymbolTable` |

### Data Flow
```
Raw Source
    â†“
Lexer: character stream â†’ token stream
    â†“
Parser: token stream â†’ AST tree
    â†“
Semantic Analyzer: AST + symbol table â†’ validated AST
    â†“
Code Generator: validated AST â†’ C code string
    â†“
GCC: C code â†’ binary executable
```

### File Hierarchy
```
src/
  â”œâ”€â”€ main.cpp              [Entry point, CLI handling]
  â”œâ”€â”€ token.h               [Token definitions]
  â”œâ”€â”€ lexer.h/.cpp          [Tokenization]
  â”œâ”€â”€ ast.h/.cpp            [AST node definitions]
  â”œâ”€â”€ parser.h/.cpp         [Grammar & parsing]
  â”œâ”€â”€ semantic_analyzer.h/.cpp [Type checking]
  â”œâ”€â”€ symbol_table.h/.cpp   [Identifier/scope management]
  â””â”€â”€ code_generator.h/.cpp [C code emission]

examples/
  â”œâ”€â”€ hello_world.px
  â”œâ”€â”€ variables.px
  â”œâ”€â”€ loops.px
  â”œâ”€â”€ functions.px
  â””â”€â”€ fibonacci.px

docs/
  â”œâ”€â”€ GRAMMAR.ebnf
  â”œâ”€â”€ IMPLEMENTATION_NOTES.md
  â””â”€â”€ VIVA_GUIDE.md
```

---

## 6. Project Outcome / Deliverables

### Code Deliverables
âœ… **Compiler Source Code**
- 7 C++ implementation files (~1500 lines total)
- 7 header files with clear interfaces
- Well-commented, pedagogically organized code
- Makefile + CMakeLists.txt for builds

âœ… **Working Examples**
- `hello_world.px` â€” basic output
- `variables.px` â€” variable declaration and assignment
- `loops.px` â€” while and for loops
- `fibonacci.px` â€” recursive functions
- `arrayji.px` â€” array operations
- `array_sum.px` â€” complex array manipulation

### Documentation Deliverables
âœ… **Language Specification**
- Formal EBNF grammar
- Syntax guide with examples
- Type system explanation
- Semantic rules and constraints

âœ… **Implementation Guide**
- Step-by-step compiler design explanation
- Architecture overview with diagrams
- Key algorithms (recursive descent parsing, scope resolution)
- Error handling strategy

âœ… **Learning Materials**
- README.md with quick-start instructions
- VIVA_GUIDE.md for examination preparation
- Classroom exercises (20+ problems)
- Debugging tips for students extending the compiler

### Testing & Verification
âœ… **Test Suite**
- Unit tests for each phase
- Integration tests (end-to-end compilation)
- Automated test runner (make test)
- Example programs pre-built and validated

âœ… **Validation Artifacts**
- Generated C files for all examples
- Compiled binaries
- Output verification logs

### Final Deliverable Package
- GitHub repository with tagged release
- Project report (this document + detailed implementation notes)
- (Optional) Recorded demonstration video
- (Optional) Presentation slides for viva

---

## 7. Assumptions

### Technical Assumptions
- **Target environment:** Development and testing on Linux/Windows/macOS (x86-64)
- **Compiler:** GCC/Clang available for C code compilation
- **Language scope:** Intentionally limited (no classes, exceptions, generics)
- **Standard libraries:** Only C standard library required; no external dependencies mandatory
- **Performance:** Optimization is **not** a priority; correctness and clarity are

### Resource Assumptions
- **Team:** Single developer or small team (2â€“3 people)
- **Schedule:** 10â€“12 weeks for full implementation and documentation
- **Effort:** ~200â€“250 person-hours
- **Tools:** VS Code, GCC, Git (all freely available)

### Design Assumptions
- **Backend target:** C language (readable, portable, easy to verify)
- **Parsing strategy:** Recursive descent (clearer than parser generators for learning)
- **Symbol table:** Single-pass semantic analysis with scope stack
- **Error reporting:** Compile-time errors only (no runtime type checking)
- **Language features:** Functions, arrays, control flow, basic I/O (sufficient for teaching)

### Project Scope Boundaries
- **In scope:** Variables, functions, arrays, loops, conditionals, type system, code generation
- **Out of scope:** Classes/OOP, exception handling, generics, optimization, parallel compilation
- **Optional:** LLVM backend, AST visualization, IDE integration, package management

---

## 8. Example Program: Fibonacci

### ParseX Source (`fibonacci.px`)
```ParseX
program Fibonacci
  function fib(int n) returns int
    if n <= 1 then
      return n
    else
      return fib(n-1) + fib(n-2)
    endif
  endfunction
  
  int result = fib(10)
  write result
endprogram
```

### Generated C Code (excerpt)
```c
#include <stdio.h>

int fib(int n) {
    if (n <= 1) {
        return n;
    } else {
        return fib(n - 1) + fib(n - 2);
    }
}

int main() {
    int result = fib(10);
    printf("%d\n", result);
    return 0;
}
```

### Compilation & Execution
```bash
$ ParseX fibonacci.px -o fibonacci.c
$ gcc fibonacci.c -o fibonacci
$ ./fibonacci
55
```

---

## 9. Success Criteria

The project will be considered successful when:
- âœ… All 7 compiler components are implemented and functional
- âœ… All example programs compile and run correctly
- âœ… All test cases pass automatically
- âœ… Documentation is clear, complete, and reviewed
- âœ… Project report and viva materials are delivered
- âœ… Code is well-structured, readable, and maintainable

---

## 10. Conclusion

ParseX is a focused, pedagogically-driven compiler project that demystifies compiler design through hands-on experience. By implementing all phasesâ€”from lexing through code generationâ€”students gain deep understanding of language implementation. The emphasis on readable C code generation (rather than bytecode or complex IR) makes it ideal for learning and verification. With comprehensive documentation, working examples, and a modular architecture, ParseX serves as both a learning tool and a reference implementation for educational institutions.

---

**Project Status:** âœ… Completed  
**Last Updated:** February 2026  
**Repository:** ParseX (GitHub)
