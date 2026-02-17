# EDULANG - Project Proposal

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
- **Lexer frameworks:** Hand-written vs. Flex—hand-written chosen for transparency and control
- **Parser strategies:** Recursive descent (clear, educational) vs. LR parsers (efficient but complex)
- **Semantic analysis:** Symbol table management, scope resolution, type inference
- **Code generation targets:** C code (readable, portable), bytecode (portable but opaque), native (complex)

### Gaps Addressed by EDULANG
✓ **Readable output:** Generates C code students can inspect and debug  
✓ **Complete pipeline:** All phases in ~1500 lines of C++  
✓ **Pedagogical focus:** Code prioritizes clarity over performance  
✓ **Self-contained:** No external parser generators or heavy dependencies  
✓ **Practical examples:** Real runnable programs, not toy snippets

---

## 3. Project Goals and Milestones

### Primary Objectives
1. **Language Design:** Specify EDULANG with clear, simple syntax and semantics
2. **Complete Compiler:** Implement all pipeline phases (lexer → parser → semantic analyzer → code generator)
3. **Code Generation:** Produce readable, compilable C code from EDULANG programs
4. **Learning Materials:** Comprehensive documentation, examples, and exercises
5. **Testing & Validation:** Full test suite and working example programs

### Milestones
| Milestone | Duration | Deliverables |
|-----------|----------|--------------|
| **M1: Specification** | Week 1–2 | Language grammar, syntax guide, design document |
| **M2: Lexer & Parser** | Week 3–4 | Working lexer, parser, AST representation, unit tests |
| **M3: Semantic Analysis** | Week 5–6 | Symbol table, type checking, error reporting |
| **M4: Code Generator** | Week 7–8 | C code generation, compilation to executable |
| **M5: Examples & Testing** | Week 9–10 | 5+ example programs, comprehensive test suite |
| **M6: Documentation & Delivery** | Week 11–12 | Final report, viva guide, recorded demo, GitHub release |

---

## 4. Project Approach

### Development Strategy
1. **Iterative, phase-based development**
   - Build pipeline incrementally: lexer → parser → semantic → backend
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
  ┌─────────────────────────────────────────────────────────────┐
  │                    EDULANG Compiler Chain                    │
  └─────────────────────────────────────────────────────────────┘

 Input: EDULANG Source (.edu)
    │
    ├──> [LEXER]        → Token Stream
    │     ├─ Regex/Char scanning
    │     ├─ Keyword/identifier recognition
    │     └─ Token validation
    │
    ├──> [PARSER]       → Abstract Syntax Tree (AST)
    │     ├─ Recursive descent parsing
    │     ├─ Grammar: statements, expressions, declarations
    │     └─ Error recovery & reporting
    │
    ├──> [SEMANTIC]     → Annotated AST + Symbol Table
    │     ├─ Scope resolution
    │     ├─ Type checking
    │     ├─ Function signature validation
    │     └─ Error reporting (undeclared var, type mismatch)
    │
    ├──> [CODE GEN]     → C Source Code
    │     ├─ AST traversal
    │     ├─ C statement/expression emission
    │     ├─ Runtime library calls (write, read, array ops)
    │     └─ Executable structure
    │
    └──> [GCC/CLANG]    → Final Executable
         ├─ Compile .c to .o
         └─ Link → executable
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
    ↓
Lexer: character stream → token stream
    ↓
Parser: token stream → AST tree
    ↓
Semantic Analyzer: AST + symbol table → validated AST
    ↓
Code Generator: validated AST → C code string
    ↓
GCC: C code → binary executable
```

### File Hierarchy
```
src/
  ├── main.cpp              [Entry point, CLI handling]
  ├── token.h               [Token definitions]
  ├── lexer.h/.cpp          [Tokenization]
  ├── ast.h/.cpp            [AST node definitions]
  ├── parser.h/.cpp         [Grammar & parsing]
  ├── semantic_analyzer.h/.cpp [Type checking]
  ├── symbol_table.h/.cpp   [Identifier/scope management]
  └── code_generator.h/.cpp [C code emission]

examples/
  ├── hello_world.edu
  ├── variables.edu
  ├── loops.edu
  ├── functions.edu
  └── fibonacci.edu

docs/
  ├── GRAMMAR.ebnf
  ├── IMPLEMENTATION_NOTES.md
  └── VIVA_GUIDE.md
```

---

## 6. Project Outcome / Deliverables

### Code Deliverables
✅ **Compiler Source Code**
- 7 C++ implementation files (~1500 lines total)
- 7 header files with clear interfaces
- Well-commented, pedagogically organized code
- Makefile + CMakeLists.txt for builds

✅ **Working Examples**
- `hello_world.edu` — basic output
- `variables.edu` — variable declaration and assignment
- `loops.edu` — while and for loops
- `fibonacci.edu` — recursive functions
- `arrayji.edu` — array operations
- `array_sum.edu` — complex array manipulation

### Documentation Deliverables
✅ **Language Specification**
- Formal EBNF grammar
- Syntax guide with examples
- Type system explanation
- Semantic rules and constraints

✅ **Implementation Guide**
- Step-by-step compiler design explanation
- Architecture overview with diagrams
- Key algorithms (recursive descent parsing, scope resolution)
- Error handling strategy

✅ **Learning Materials**
- README.md with quick-start instructions
- VIVA_GUIDE.md for examination preparation
- Classroom exercises (20+ problems)
- Debugging tips for students extending the compiler

### Testing & Verification
✅ **Test Suite**
- Unit tests for each phase
- Integration tests (end-to-end compilation)
- Automated test runner (make test)
- Example programs pre-built and validated

✅ **Validation Artifacts**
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
- **Team:** Single developer or small team (2–3 people)
- **Schedule:** 10–12 weeks for full implementation and documentation
- **Effort:** ~200–250 person-hours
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

### EDULANG Source (`fibonacci.edu`)
```edulang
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
$ edulang fibonacci.edu -o fibonacci.c
$ gcc fibonacci.c -o fibonacci
$ ./fibonacci
55
```

---

## 9. Success Criteria

The project will be considered successful when:
- ✅ All 7 compiler components are implemented and functional
- ✅ All example programs compile and run correctly
- ✅ All test cases pass automatically
- ✅ Documentation is clear, complete, and reviewed
- ✅ Project report and viva materials are delivered
- ✅ Code is well-structured, readable, and maintainable

---

## 10. Conclusion

EDULANG is a focused, pedagogically-driven compiler project that demystifies compiler design through hands-on experience. By implementing all phases—from lexing through code generation—students gain deep understanding of language implementation. The emphasis on readable C code generation (rather than bytecode or complex IR) makes it ideal for learning and verification. With comprehensive documentation, working examples, and a modular architecture, EDULANG serves as both a learning tool and a reference implementation for educational institutions.

---

**Project Status:** ✅ Completed  
**Last Updated:** February 2026  
**Repository:** Edulang (GitHub)
