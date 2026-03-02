# ParseX DFD Diagrams

This file contains ready-to-paste Mermaid diagrams for the ParseX compiler DFDs.

## Context Diagram

```mermaid
graph LR
    User((User/Programmer)) -->|Source Code (.px)| Compiler["0. ParseX Compiler"]
    Compiler -->|C Code (.c)| FileSystem((File System))
    Compiler -->|Errors / Status| User
```

## Level-1 Diagram (System Overview)

```mermaid
graph TD
    Source["Source Code (.px)"] --> Lexer["1.0 Lexical Analysis (Lexer)"]
    Lexer -->|Tokens| Parser["2.0 Syntax Analysis (Parser)"]
    Parser -->|AST| Semantic["3.0 Semantic Analysis"]
    Semantic <-->|Read/Write| SymbolTable[("D1 Symbol Table")]
    Semantic -->|Validated AST| CodeGen["4.0 Code Generation"]
    CodeGen -->|C Code (.c)| Output["Output File / File System"]
    User((User)) -->|Runs compiler / Views errors| Compiler
    FileSystem((File System)) -->|Provides .px files| Compiler
    Compiler["0. ParseX Compiler"] ---|contains| Lexer
```

## Notes
- Save/preview these diagrams in a Markdown viewer that supports Mermaid (VS Code + "Markdown Preview Mermaid Support" or the built-in Mermaid preview).
- For Level-2 (Lexer/Parser/Semantic) expand the processes into subgraphs if you want more granularity.

---

Generated from docs/DFD_GUIDE.md and project structure.
