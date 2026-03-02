# How to Fill the Workflow Document

## ðŸ“‹ STEP-BY-STEP GUIDE

### **STEP 1: Each Team Member Updates Their Stage**

---

## **MORYA (Stage 1: TOKENIZE)**

### In TEAM_WORK_STAGES.md, update:

**Section: STAGE 1: LEXICAL ANALYSIS**

#### 1. Check off completed responsibilities:
```markdown
- [x] Define token types in `token.h`
  - Keywords (if, else, for, while, etc.)
  - Identifiers
  - Literals (numbers, strings)
  - Operators (+, -, *, /, etc.)
  - Delimiters ({, }, (, ), etc.)

- [x] Implement `lexer.cpp` functions:
  - `tokenize()` - main lexical analyzer
  - `nextToken()` - get next token
  - `getTokenType()` - classify token
```

#### 2. Add completion percentage:
```markdown
**Progress: 80% Complete**
```

#### 3. Note what you've completed:
```markdown
**Completed:**
- Token.h with all token types
- Basic tokenizer working
- Handles single-line comments

**In Progress:**
- Multi-line comment handling
- Escape sequences

**Blockers:**
- Need to define operator precedence
```

---

## **BANSAL (Stage 2: PARSE)**

### In TEAM_WORK_STAGES.md, update:

**Section: STAGE 2: PARSING & AST**

#### 1. Start after Morya completes Stage 1

#### 2. Check off completed items:
```markdown
- [x] Study GRAMMAR.ebnf for language syntax
- [ ] Implement `parser.cpp` functions:
  - [x] `parse()` - main parser
  - [x] `parseProgram()` - top-level
  - [ ] `parseStatement()` - statements
  - [ ] `parseExpression()` - expressions
```

#### 3. Update progress:
```markdown
**Progress: 45% Complete**
```

#### 4. Add dependencies status:
```markdown
**Waiting on:**
- Token stream from Morya (âœ“ Received)
- Token definitions (âœ“ Received)

**Status:**
- Basic parser structure done
- Working on expression parsing
```

---

## **SHREYA (Stage 3: VALIDATE)**

### In TEAM_WORK_STAGES.md, update:

**Section: STAGE 3: SEMANTIC ANALYSIS**

#### Similar format:
```markdown
**Progress: 20% Complete**

**Waiting on:**
- AST structure from Bansal

**Completed:**
- Symbol table basic structure
- Scope management framework

**Next:**
- Type checking logic
- Error messaging
```

---

## **SANJAY (Stage 4: GENERATE)**

### In TEAM_WORK_STAGES.md, update:

**Section: STAGE 4: CODE GENERATION & INTEGRATION**

#### Similar format:
```markdown
**Progress: 10% Complete**

**Waiting on:**
- Validated AST from Shreya

**Plan:**
- Start designing C code templates
- Prepare main.cpp structure
```

---

## ðŸ CHECKPOINT UPDATES

### Update this section weekly:

```markdown
### Checkpoint 1: Token Generation
- Lexer produces correct tokens for all test files
- Status: âœ… COMPLETE (Feb 18)

### Checkpoint 2: AST Construction
- Parser builds correct AST structure
- Status: ðŸŸ¡ IN PROGRESS - 60% done (Est. Feb 22)

### Checkpoint 3: Semantic Validation
- Type checking and scope analysis working
- Status: â³ WAITING - Will start Feb 24

### Checkpoint 4: C Code Generation
- Generated C code compiles and runs correctly
- Status: â³ WAITING - Will start Feb 28
```

---

## ðŸ“Š TEMPLATE FOR DAILY/WEEKLY UPDATES

Add this to end of document:

```markdown
## ðŸ“ˆ PROGRESS TRACKING

### Week of Feb 18-22

**Morya (Stage 1):**
- âœ… Feb 18: Token types defined
- âœ… Feb 19: Basic lexer working
- ðŸŸ¡ Feb 20: Testing edge cases
- â³ Feb 21-22: Finalize and optimize

**Bansal (Stage 2):**
- â³ Waiting for Morya's token stream
- ðŸ“… Start Feb 21

**Shreya (Stage 3):**
- ðŸ“… Start Feb 25

**Sanjay (Stage 4):**
- ðŸ“… Start Mar 3
```

---

## ðŸŽ¯ QUICK CHECKLIST

**Each team member should:**

- [ ] Update progress % after each coding session
- [ ] Check off completed tasks
- [ ] Note blockers/issues
- [ ] Update checkpoint status
- [ ] Share completed deliverables link
- [ ] Communicate dependencies early

---

## ðŸ’¬ EXAMPLE REAL UPDATE

### Before:
```markdown
### Checkpoint 1: Token Generation
- Lexer produces correct tokens for all test files
- Status: ___________
```

### After:
```markdown
### Checkpoint 1: Token Generation
- Lexer produces correct tokens for all test files
- Status: âœ… COMPLETE - Tested on all 8 example files
- Date Completed: Feb 19, 2026
- Deliverable: token_stream_output.txt
- Issues: None
```

---

## ðŸ“ WHERE TO SAVE DELIVERABLES

```
d:\ParseX\
â”œâ”€â”€ Stage1_Morya/
â”‚   â”œâ”€â”€ token_types.txt
â”‚   â””â”€â”€ lexer_test_output/
â”œâ”€â”€ Stage2_Bansal/
â”‚   â”œâ”€â”€ ast_structure.txt
â”‚   â””â”€â”€ parser_test_output/
â”œâ”€â”€ Stage3_Shreya/
â”‚   â”œâ”€â”€ symbol_table_samples.txt
â”‚   â””â”€â”€ semantic_errors/
â””â”€â”€ Stage4_Sanjay/
    â”œâ”€â”€ generated_c_code/
    â””â”€â”€ final_executables/
```

---

## âœ‰ï¸ COMMUNICATION TEMPLATE

When you complete a stage, post:

```
âœ… STAGE [X] COMPLETE

Team Member: [Name]
Date: Feb XX, 2026
Status: DONE

Deliverables:
- [File/Link 1]
- [File/Link 2]

Issues/Blockers:
- [Any issues for next person]

Next Person Can Start:
- [Date recommendation]
```
