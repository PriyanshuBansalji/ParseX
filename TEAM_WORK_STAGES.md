# ParseX Compiler - Stage-by-Stage Development Plan

## Team: ParseX
**Team Members:**
1. Morya Pakhi (23022454) - **Stage 1: Lexer**
2. Bansal Priyanshi (23021126) - **Stage 2: Parser & AST**
3. Jain Shreya (23021340) - **Stage 3: Semantic Analysis**
4. Singh Sanjay (23021692) - **Stage 4: Code Generation & Integration**

---

## ðŸ”„ WORKFLOW SUMMARY (1-2 Word Per Stage)

```
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¬â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¬â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¬â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚   INPUT     â”‚   STAGE 1   â”‚   STAGE 2    â”‚   STAGE 3        â”‚
â”‚             â”‚ TOKENIZE    â”‚   PARSE      â”‚   VALIDATE       â”‚
â”‚ .px file   â”‚ (Morya)     â”‚  (Bansal)    â”‚  (Shreya)        â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”´â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”´â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”´â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
                                                      â†“
                                            â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
                                            â”‚   STAGE 4        â”‚
                                            â”‚   GENERATE       â”‚
                                            â”‚   (Sanjay)       â”‚
                                            â”‚ â†’ C code â†’ .exe  â”‚
                                            â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
```

---

## ðŸ”„ COMPILER PIPELINE: STAGE-BY-STAGE WORKFLOW

```
INPUT (.px file)
     â†“
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚ STAGE 1: LEXICAL ANALYSIS - TOKENIZE (Morya Pakhi)       â”‚
â”‚ â€¢ lexer.cpp/h                                              â”‚
â”‚ â€¢ token.h                                                   â”‚
â”‚ Output: Token Stream                                        â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
     â†“
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚ STAGE 2: PARSING & AST - PARSE (Bansal Priyanshi)         â”‚
â”‚ â€¢ parser.cpp/h                                             â”‚
â”‚ â€¢ ast.cpp/h                                                â”‚
â”‚ Output: Abstract Syntax Tree                               â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
     â†“
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚ STAGE 3: SEMANTIC ANALYSIS - VALIDATE (Jain Shreya)       â”‚
â”‚ â€¢ semantic_analyzer.cpp/h                                  â”‚
â”‚ â€¢ symbol_table.cpp/h                                       â”‚
â”‚ Output: Validated AST + Symbol Table                       â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
     â†“
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚ STAGE 4: CODE GENERATION - GENERATE (Singh Sanjay)        â”‚
â”‚ â€¢ code_generator.cpp/h                                     â”‚
â”‚ â€¢ main.cpp                                                 â”‚
â”‚ Output: C Code (.c file)                                   â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
     â†“
OUTPUT (.c file) â†’ gcc â†’ Executable
```

---

## ðŸ“‹ DETAILED STAGE BREAKDOWN

### **STAGE 1: LEXICAL ANALYSIS** 
**Duration:** Week 1 | **Lead:** Morya Pakhi

#### Responsibilities:
- [ ] Define token types in `token.h`
  - Keywords (if, else, for, while, etc.)
  - Identifiers
  - Literals (numbers, strings)
  - Operators (+, -, *, /, etc.)
  - Delimiters ({, }, (, ), etc.)
  
- [ ] Implement `lexer.cpp` functions:
  - `tokenize()` - main lexical analyzer
  - `nextToken()` - get next token
  - `getTokenType()` - classify token
  
- [ ] Handle edge cases:
  - Comments
  - Whitespace
  - Multi-character operators
  
- [ ] Test with sample `.px` files

#### Deliverables:
- Token stream for sample program
- Token list for parser input

---

### **STAGE 2: PARSING & AST**
**Duration:** Week 2-3 | **Lead:** Bansal Priyanshi | **Depends on:** Stage 1

#### Responsibilities:
- [ ] Study GRAMMAR.ebnf for language syntax
  
- [ ] Implement `parser.cpp` functions:
  - `parse()` - main parser
  - `parseProgram()` - top-level
  - `parseStatement()` - statements
  - `parseExpression()` - expressions
  
- [ ] Implement `ast.cpp` classes:
  - Node base class
  - Expression nodes
  - Statement nodes
  - Declaration nodes
  
- [ ] Build parse tree structure
- [ ] Error recovery

#### Deliverables:
- AST representation of sample programs
- Parser test cases

---

### **STAGE 3: SEMANTIC ANALYSIS**
**Duration:** Week 4 | **Lead:** Jain Shreya | **Depends on:** Stage 2

#### Responsibilities:
- [ ] Implement `symbol_table.cpp`:
  - `addSymbol()` - register variables/functions
  - `lookup()` - find symbols
  - Scope management (enter/exit scope)
  
- [ ] Implement `semantic_analyzer.cpp`:
  - `analyze()` - main analyzer
  - Type checking
  - Variable declaration validation
  - Function call validation
  - Scope checking
  
- [ ] Error detection:
  - Undefined variables
  - Type mismatches
  - Duplicate declarations

#### Deliverables:
- Validated AST
- Symbol table for programs
- Error reports

---

### **STAGE 4: CODE GENERATION & INTEGRATION**
**Duration:** Week 5-6 | **Lead:** Singh Sanjay | **Depends on:** Stage 3

#### Responsibilities:
- [ ] Implement `main.cpp`:
  - Command-line argument parsing
  - File I/O
  - Pipeline orchestration
  
- [ ] Implement `code_generator.cpp`:
  - `generate()` - main generator
  - Generate C code from AST
  - Memory management
  - Function generation
  - Variable allocation
  
- [ ] Integration testing:
  - Test complete pipeline
  - End-to-end compilation
  - Compare output with expected C code
  
- [ ] Build system:
  - CMakeLists.txt configuration
  - Makefile setup

#### Deliverables:
- Compiled binary executable
- Generated C code files
- Test results

---

## ðŸŽ¯ DEPENDENCIES & TIMELINE

```
Week 1:  [â–ˆâ–ˆâ–ˆâ–ˆ] Stage 1 (Morya)
Week 2:  [     â””â”€â”€â”€â”€â”€â–ˆâ–ˆâ–ˆâ–ˆ] Stage 2 (Bansal) starts after Stage 1
Week 3:  [               â””â”€â”€â”€â”€â”€â–ˆâ–ˆâ–ˆâ–ˆ] Stage 3 (Shreya) starts after Stage 2
Week 4:  [                     â””â”€â”€â”€â”€â”€â–ˆâ–ˆâ–ˆâ–ˆ] Stage 4 (Sanjay) starts after Stage 3
Week 5:  [                          â””â”€â”€â”€â”€â”€â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆ] Final Integration & Testing
Week 6:  [                                    â””â”€â”€â”€â”€â”€â–ˆâ–ˆâ–ˆâ–ˆ] Optimization & Docs
```

---

## ðŸ“‚ FILE OWNERSHIP

| File | Owner | Stage |
|------|-------|-------|
| `token.h` | Morya | 1 |
| `lexer.cpp/h` | Morya | 1 |
| `parser.cpp/h` | Bansal | 2 |
| `ast.cpp/h` | Bansal | 2 |
| `symbol_table.cpp/h` | Shreya | 3 |
| `semantic_analyzer.cpp/h` | Shreya | 3 |
| `code_generator.cpp/h` | Sanjay | 4 |
| `main.cpp` | Sanjay | 4 |

---

## âœ… MILESTONES & CHECKPOINTS

### Checkpoint 1: Token Generation
- Lexer produces correct tokens for all test files
- Status: ___________

### Checkpoint 2: AST Construction
- Parser builds correct AST structure
- Status: ___________

### Checkpoint 3: Semantic Validation
- Type checking and scope analysis working
- Status: ___________

### Checkpoint 4: C Code Generation
- Generated C code compiles and runs correctly
- Status: ___________

### Final: End-to-End Testing
- Complete pipeline from `.px` to executable
- Status: ___________

---

## ðŸ§ª TEST EXAMPLES

Use these test files in sequence:

**Stage 1 Tests:** `examples/hello_world.px`
**Stage 2 Tests:** `examples/variables.px`, `examples/loops.px`
**Stage 3 Tests:** All examples with type checking
**Stage 4 Tests:** `examples/array_sum.px`, `examples/fibonacci.px`

---

## ðŸ“ COMMUNICATION PROTOCOL

- **Daily Standup:** Brief status updates each day
- **Interface Agreement:** Agree on data structures between stages
- **Testing:** Each stage must pass internal tests before next stage
- **Documentation:** Document assumptions and interfaces clearly

---

## ðŸš€ SUCCESS CRITERIA

âœ“ All 4 stages implemented  
âœ“ Complete `.px` file compilation to working C code  
âœ“ Error handling for syntax/semantic errors  
âœ“ Documentation for each component  
âœ“ Test coverage for each stage  

---

**Last Updated:** February 18, 2026
