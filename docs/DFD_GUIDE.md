# ParseX Compiler - Data Flow Diagram (DFD) Guide

This document provides a structured guide to creating Data Flow Diagrams (DFD) for the ParseX compiler project. Use this guide to visualize how data moves through the system, from source code input to generated C code output.

---

## 1. DFD Symbols

Before drawing, familiarize yourself with standard DFD symbols (Gane & Sarson or Yourdon notation):

- **External Entity (Square/Rectangle):** Sources or destinations of data outside the system (e.g., User, File System).
- **Process (Rounded Rectangle/Circle):** A function or component that transforms data (e.g., Lexer, Parser).
- **Data Store (Open-ended Rectangle):** Where data is stored for later use (e.g., Symbol Table). *Note: In ParseX, some stores are transient/in-memory.*
- **Data Flow (Arrow):** The path data takes between entities, processes, and stores.

---

## 2. Level 0 DFD: Context Diagram

The Context Diagram shows the ParseX compiler as a single black box interacting with the outside world.

### Components
1.  **System Process:** `0. ParseX Compiler`
2.  **External Entities:**
    *   `User / Programmer`
    *   `File System` (Stores .px and .c files)
    *   `C Compiler (GCC)` (Optional, subsequent step)

### Data Flows
*   **Input:**
    *   `Source Code (.px)` from `File System` -> `ParseX Compiler`
*   **Output:**
    *   `ParseX Compiler` -> `C Source Code (.c)` -> `File System`
    *   `ParseX Compiler` -> `Error Messages / Status` -> `User`

** textual representation:**
```
[User] <--(Error Messages)-- [0. ParseX Compiler] --(C Source Code)--> [File System]
                                     ^
                                     |
                              (Source Code .px)
                                     |
                              [File System]
```

### Diagram (Mermaid)
```mermaid
graph LR
    User((User)) -->|Source Code .px| Compiler[ParseX Compiler]
    Compiler -->|C Code .c| FileSystem((File System))
    Compiler -->|Errors| User
```

---

## 3. Level 1 DFD: System Overview

This level breaks down the confusing "black box" into the four main phases of the compiler.

### Processes
1.  **1.0 Lexical Analysis (Lexer)**
    *   *Input:* Source Code String
    *   *Output:* Stream of Tokens
2.  **2.0 Syntax Analysis (Parser)**
    *   *Input:* Stream of Tokens
    *   *Output:* Abstract Syntax Tree (AST)
3.  **3.0 Semantic Analysis**
    *   *Input:* AST
    *   *Output:* Validated / Decorated AST
4.  **4.0 Code Generation**
    *   *Input:* Validated AST
    *   *Output:* C Source Code String

### Data Stores
*   **D1 Symbol Table:** Stores variable types, scopes, and function signatures. Used primarily by Semantic Analysis but initiated/referenced during parsing.

### Data Flows
1.  `Source Code` -> **[1.0 Lexical Analysis]** -> `Tokens`
2.  `Tokens` -> **[2.0 Syntax Analysis]** -> `Raw AST`
3.  `Raw AST` -> **[3.0 Semantic Analysis]**
    *   **[3.0]** <-> `Symbol Lookups/Updates` <-> **D1 Symbol Table**
    *   **[3.0]** -> `Validated AST`
4.  `Validated AST` -> **[4.0 Code Generation]** -> `C Code`

### Diagram (Mermaid)
```mermaid
graph TD
    Source[Source Code] --> Lexer[Lexer]
    Lexer -->|Tokens| Parser[Parser]
    Parser -->|AST| Semantic[Semantic Analyzer]
    Semantic <-->|Read/Write| SymbolTable[(Symbol Table)]
    Semantic -->|Validated AST| CodeGen[Code Generator]
    CodeGen -->|C Code| Output[Output File]
```

---

## 4. Level 2 DFDs: Detailed Component Breakdown

This level details the internal logic of specific processes.

### Level 2: Process 1.0 (Lexer)
*   **1.1 Read Character:** Reads char from source CLI/File.
*   **1.2 Identify Token Type:** Checks if char is digit, letter, or symbol.
*   **1.3 Create Token:** Bundles type, lexeme, and line number.
*   **Flow:** `Char Stream` -> [1.1] -> [1.2] -> `Token Type` -> [1.3] -> `Token Object`

### Level 2: Process 2.0 (Parser)
*   **2.1 Parse Declarations:** Handles `var`, `function`, `array`.
*   **2.2 Parse Statements:** Handles `if`, `while`, `return`, assignment.
*   **2.3 Build AST Nodes:** Constructs `ProgramNode`, `IfNode`, etc.
*   **Flow:** `Tokens` -> [2.1 / 2.2] -> `Node Data` -> [2.3] -> `AST Subtree`

### Level 2: Process 3.0 (Semantic Analysis)
*   **3.1 Scope Management:** Enter/Exit scopes for functions.
*   **3.2 Type Checking:** Verify compatible types in expressions (e.g., `int + float`).
*   **3.3 Declaration Check:** Ensure variables are declared before use.
*   **Flow:** `AST Node` -> [3.1] -> [3.3] -> [3.2] -> `Analyzed Node`
*   **Interaction:** All sub-processes interact heavily with **D1 Symbol Table**.

---

## 5. Summary Table for Diagramming

| Process | Inputs | Outputs | Related Data Store |
| :--- | :--- | :--- | :--- |
| **Lexer** | Source Code (String) | Tokens (List) | N/A |
| **Parser** | Tokens (List) | Abstract Syntax Tree (Root Node) | N/A |
| **Semantic Analyzer** | AST | Validated AST, Error List | Symbol Table |
| **Code Generator** | Validated AST | C Code (String) | N/A |

---

## 6. Visualizing the Flow

When drawing your DFD, arrange the processes sequentially from left to right or top to bottom:

**[Source]** -> (Lexer) -> (Parser) -> (Semantic) -> (CodeGen) -> **[Output]**

This linear flow is characteristic of a simple compiler architecture like ParseX.
