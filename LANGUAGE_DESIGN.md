# ParseX - Educational Programming Language

## Language Design & Compiler Architecture Document

---

## 1. Language Overview & Philosophy

### Name: **ParseX**
- **Tagline:** "Your First Step to Understanding Compilers"
- **Purpose:** Educational language designed to teach compiler construction while being usable for simple programs
- **Target Users:** Final-year Computer Science students, beginners learning compiler design
- **Paradigm:** Procedural (imperative)

### Philosophy
- **Simplicity First:** Minimal syntax, no complex features (no OOP, no pointers, no templates)
- **Clarity Over Performance:** Code generation prioritizes readability, not optimization
- **Every Phase Visible:** Clear demonstration of lexical analysis â†’ parsing â†’ semantic analysis â†’ code generation
- **Self-Explanatory:** Generated C code should be easy to understand

---

## 2. Syntax Examples

### 2.1 Hello World
```ParseX
program HelloWorld
  write "Hello, World!"
endprogram
```

**Generated C:**
```c
#include <stdio.h>

int main() {
    printf("Hello, World!\n");
    return 0;
}
```

### 2.2 Variables & Arithmetic
```ParseX
program Calculator
  int x = 5
  int y = 10
  int sum = x + y
  write sum
endprogram
```

### 2.3 Conditional (if-else)
```ParseX
program CheckNumber
  int num = 7
  
  if num > 5 then
    write "Number is greater than 5"
  else
    write "Number is 5 or less"
  endif
  
endprogram
```

### 2.4 Loop (while)
```ParseX
program CountToTen
  int i = 1
  
  while i <= 10 do
    write i
    i = i + 1
  endwhile
  
endprogram
```

### 2.5 Functions
```ParseX
program FunctionExample
  
  function add(int a, int b) returns int
    return a + b
  endfunction
  
  int result = add(3, 4)
  write result
  
endprogram
```

### 2.6 Arrays
```ParseX
program ArrayExample
  
  array int numbers[5]
  numbers[0] = 10
  numbers[1] = 20
  numbers[2] = 30
  
  write numbers[0]
  write numbers[1]
  
endprogram
```

---

## 3. Token Definitions

### 3.1 Keywords (Reserved Words)
```
program    - Program start
endprogram - Program end
int        - Integer type
float      - Floating-point type
bool       - Boolean type
string     - String type
array      - Array declaration
function   - Function declaration
endfunction- Function end
return     - Return from function
if         - Conditional start
then       - Condition body
else       - Alternative branch
endif      - Conditional end
while      - Loop start
do         - Loop body
endwhile   - Loop end
true       - Boolean literal
false      - Boolean literal
write      - Output to console
read       - Input from console
```

### 3.2 Operators & Delimiters
```
Arithmetic:    +, -, *, /, %
Comparison:    ==, !=, <, >, <=, >=
Logical:       and, or, not
Assignment:    =
Delimiters:    (, ), [, ], {, }
Punctuation:   ,  (comma)
```

### 3.3 Token Types (Enum)
```cpp
enum TokenType {
    // Keywords
    KEYWORD_PROGRAM, KEYWORD_ENDPROGRAM,
    KEYWORD_INT, KEYWORD_FLOAT, KEYWORD_BOOL, KEYWORD_STRING,
    KEYWORD_ARRAY, KEYWORD_FUNCTION, KEYWORD_ENDFUNCTION,
    KEYWORD_RETURN, KEYWORD_IF, KEYWORD_THEN, KEYWORD_ELSE,
    KEYWORD_ENDIF, KEYWORD_WHILE, KEYWORD_DO, KEYWORD_ENDWHILE,
    KEYWORD_TRUE, KEYWORD_FALSE, KEYWORD_WRITE, KEYWORD_READ,
    KEYWORD_AND, KEYWORD_OR, KEYWORD_NOT,
    
    // Identifiers & Literals
    IDENTIFIER, INTEGER, FLOATING, STRING, BOOLEAN,
    
    // Operators
    PLUS, MINUS, MULTIPLY, DIVIDE, MODULO,
    EQUAL, NOT_EQUAL, LESS, GREATER, LESS_EQUAL, GREATER_EQUAL,
    ASSIGN,
    
    // Delimiters
    LPAREN, RPAREN, LBRACKET, RBRACKET, LBRACE, RBRACE,
    COMMA,
    
    // Special
    EOF_TOKEN, ERROR
};
```

### 3.4 Token Structure
```cpp
struct Token {
    TokenType type;
    std::string lexeme;      // Actual text
    int line;                // Line number
    int column;              // Column number
    std::string literal;     // For STRING, INTEGER, etc.
};
```

---

## 4. Grammar Rules (EBNF)

```ebnf
(* ParseX Grammar in EBNF *)

program              = "program" IDENTIFIER declarations statements "endprogram" ;

declarations         = declaration* ;
declaration          = type IDENTIFIER ( "=" expression )? ;
                     | "array" type IDENTIFIER "[" INTEGER "]" ;
                     | function_decl ;

function_decl        = "function" IDENTIFIER "(" param_list? ")" 
                       ( "returns" type )? statements "endfunction" ;

param_list           = parameter ( "," parameter )* ;
parameter            = type IDENTIFIER ;

type                 = "int" | "float" | "bool" | "string" ;

statements           = statement* ;
statement            = assignment
                     | function_call
                     | if_statement
                     | while_statement
                     | return_statement
                     | write_statement
                     | read_statement
                     | declaration ;

assignment           = IDENTIFIER ( "[" expression "]" )? "=" expression ;

function_call        = IDENTIFIER "(" argument_list? ")" ;
argument_list        = expression ( "," expression )* ;

if_statement         = "if" expression "then" statements 
                       ( "else" statements )? "endif" ;

while_statement      = "while" expression "do" statements "endwhile" ;

return_statement     = "return" expression? ;

write_statement      = "write" expression ;
read_statement       = "read" IDENTIFIER ;

expression           = logical_or ;

logical_or           = logical_and ( "or" logical_and )* ;
logical_and          = equality ( "and" equality )* ;
equality             = comparison ( ( "==" | "!=" ) comparison )* ;
comparison           = term ( ( "<" | ">" | "<=" | ">=" ) term )* ;
term                 = factor ( ( "+" | "-" ) factor )* ;
factor               = unary ( ( "*" | "/" | "%" ) unary )* ;
unary                = ( "not" )? power ;
power                = primary ;

primary              = INTEGER
                     | FLOATING
                     | STRING
                     | BOOLEAN
                     | IDENTIFIER ( "[" expression "]" )?
                     | function_call
                     | "(" expression ")" ;
```

---

## 5. Compiler Architecture (Textual)

```
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚                     SOURCE CODE (.px)                      â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¬â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
                         â”‚
                         â–¼
        â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
        â”‚    LEXICAL ANALYSIS (Lexer)    â”‚
        â”‚    Tokenization Logic          â”‚
        â”‚  - Scan character by character â”‚
        â”‚  - Create Token objects        â”‚
        â”‚  - Track line/column numbers   â”‚
        â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
                         â”‚
                         â–¼ [Token Stream]
        â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
        â”‚   PARSING (Syntax Analyzer)    â”‚
        â”‚   Recursive Descent Parser     â”‚
        â”‚  - Match tokens against grammarâ”‚
        â”‚  - Build AST                   â”‚
        â”‚  - Report syntax errors        â”‚
        â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
                         â”‚
                         â–¼ [Abstract Syntax Tree]
        â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
        â”‚ SEMANTIC ANALYSIS (Analyzer)   â”‚
        â”‚  - Build symbol table          â”‚
        â”‚  - Type checking               â”‚
        â”‚  - Check variable scope        â”‚
        â”‚  - Validate function calls     â”‚
        â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
                         â”‚
                         â–¼ [Annotated AST]
        â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
        â”‚   CODE GENERATION (Codegen)    â”‚
        â”‚  - Tree traversal              â”‚
        â”‚  - Generate C code strings     â”‚
        â”‚  - Handle variable allocation  â”‚
        â”‚  - Manage function translation â”‚
        â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
                         â”‚
                         â–¼ [C Source Code]
        â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
        â”‚   EXTERNAL C COMPILER (GCC)    â”‚
        â”‚  - gcc -o output generated.c   â”‚
        â”‚  - Link standard library       â”‚
        â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
                         â”‚
                         â–¼
        â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
        â”‚   EXECUTABLE PROGRAM (.exe)    â”‚
        â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
```

---

## 6. Lexer Design (Tokenization)

### 6.1 Lexer Architecture
```cpp
class Lexer {
private:
    std::string source;        // Source code
    size_t position;           // Current position
    int line, column;          // Line and column tracking
    
    std::map<std::string, TokenType> keywords;
    
public:
    Lexer(const std::string& src);
    std::vector<Token> tokenize();
    
private:
    Token nextToken();
    char peek(int offset = 0);
    void advance();
    void skipWhitespace();
    void skipComment();
    
    Token makeKeywordOrIdentifier();
    Token makeNumber();
    Token makeString();
    Token makeOperator();
};
```

### 6.2 Tokenization Algorithm
```
1. Initialize keywords map (program, int, if, etc.)
2. While not EOF:
   a. Skip whitespace and comments
   b. Check if current char starts a keyword/identifier
   c. Check if current char is a digit (number)
   d. Check if current char is a quote (string)
   e. Check if current char is an operator
   f. If none match, create ERROR token
3. Return token list
```

### 6.3 Sample Tokenization
**Input:**
```
int x = 5
```

**Output:**
```
Token(KEYWORD_INT, "int", line=1, col=1)
Token(IDENTIFIER, "x", line=1, col=5)
Token(ASSIGN, "=", line=1, col=7)
Token(INTEGER, "5", line=1, col=9, literal="5")
Token(EOF_TOKEN, "", line=1, col=10)
```

---

## 7. Parser Design (Recursive Descent)

### 7.1 Parser Architecture
```cpp
class Parser {
private:
    std::vector<Token> tokens;
    size_t current;              // Current token index
    
public:
    Parser(const std::vector<Token>& tkns);
    std::unique_ptr<ProgramNode> parse();
    
private:
    // Top-level
    std::unique_ptr<ProgramNode> parseProgram();
    std::vector<std::unique_ptr<Node>> parseDeclarations();
    std::vector<std::unique_ptr<Node>> parseStatements();
    
    // Statements
    std::unique_ptr<Node> parseStatement();
    std::unique_ptr<IfNode> parseIfStatement();
    std::unique_ptr<WhileNode> parseWhileStatement();
    std::unique_ptr<ReturnNode> parseReturnStatement();
    std::unique_ptr<FunctionNode> parseFunctionDecl();
    
    // Expressions
    std::unique_ptr<ExprNode> parseExpression();
    std::unique_ptr<ExprNode> parseLogicalOr();
    std::unique_ptr<ExprNode> parseLogicalAnd();
    std::unique_ptr<ExprNode> parseEquality();
    std::unique_ptr<ExprNode> parseComparison();
    std::unique_ptr<ExprNode> parseTerm();
    std::unique_ptr<ExprNode> parseFactor();
    std::unique_ptr<ExprNode> parseUnary();
    std::unique_ptr<ExprNode> parsePrimary();
    
    // Utilities
    Token peek();
    Token advance();
    bool check(TokenType type);
    bool match(TokenType type);
    void error(const std::string& msg);
};
```

### 7.2 Parsing Strategy
- **Top-Down:** Start from program, break into statements
- **Recursive Descent:** Each grammar rule = one function
- **Left-to-Right:** Read tokens sequentially
- **Precedence Handling:** Function nesting (unary > factor > term > comparison...)

### 7.3 Example Parse Tree
```
Program "Example"
â”œâ”€ VarDecl: int x = 5
â”‚  â””â”€ BinaryExpr: 5
â”œâ”€ VarDecl: int y = 10
â”‚  â””â”€ BinaryExpr: 10
â””â”€ WriteStmt
   â””â”€ BinaryExpr: x + y
      â”œâ”€ VarRef: x
      â””â”€ VarRef: y
```

---

## 8. Abstract Syntax Tree (AST) Structure

### 8.1 Node Hierarchy
```cpp
// Base class for all AST nodes
class Node {
public:
    virtual ~Node() = default;
    virtual void accept(ASTVisitor* visitor) = 0;
};

// Program node (root)
class ProgramNode : public Node {
public:
    std::string name;
    std::vector<std::unique_ptr<Node>> declarations;
    std::vector<std::unique_ptr<Node>> statements;
};

// Declaration nodes
class VarDeclNode : public Node {
public:
    std::string type;      // "int", "float", "bool", "string"
    std::string name;
    std::unique_ptr<ExprNode> initializer;
};

class ArrayDeclNode : public Node {
public:
    std::string type;
    std::string name;
    int size;
    std::vector<std::unique_ptr<ExprNode>> initializers;
};

class FunctionNode : public Node {
public:
    std::string name;
    std::vector<std::pair<std::string, std::string>> params;  // (type, name)
    std::string returnType;
    std::vector<std::unique_ptr<Node>> statements;
};

// Statement nodes
class IfNode : public Node {
public:
    std::unique_ptr<ExprNode> condition;
    std::vector<std::unique_ptr<Node>> thenBranch;
    std::vector<std::unique_ptr<Node>> elseBranch;
};

class WhileNode : public Node {
public:
    std::unique_ptr<ExprNode> condition;
    std::vector<std::unique_ptr<Node>> body;
};

class ReturnNode : public Node {
public:
    std::unique_ptr<ExprNode> value;
};

class WriteNode : public Node {
public:
    std::unique_ptr<ExprNode> expression;
};

class ReadNode : public Node {
public:
    std::string varName;
};

// Expression nodes
class ExprNode : public Node {
public:
    std::string type;  // Set during semantic analysis
};

class BinaryExprNode : public ExprNode {
public:
    std::unique_ptr<ExprNode> left;
    std::string op;        // "+", "-", "*", "/", "==", etc.
    std::unique_ptr<ExprNode> right;
};

class UnaryExprNode : public ExprNode {
public:
    std::string op;        // "-", "not"
    std::unique_ptr<ExprNode> operand;
};

class LiteralNode : public ExprNode {
public:
    std::string value;     // "5", "3.14", "true", "hello"
};

class VariableNode : public ExprNode {
public:
    std::string name;
};

class ArrayAccessNode : public ExprNode {
public:
    std::string name;
    std::unique_ptr<ExprNode> index;
};

class FunctionCallNode : public ExprNode {
public:
    std::string name;
    std::vector<std::unique_ptr<ExprNode>> arguments;
};

class AssignmentNode : public Node {
public:
    std::string target;    // Variable name
    std::unique_ptr<ExprNode> index;  // For array[idx] = ...
    std::unique_ptr<ExprNode> value;
};
```

### 8.2 Visitor Pattern for Tree Traversal
```cpp
class ASTVisitor {
public:
    virtual ~ASTVisitor() = default;
    virtual void visit(ProgramNode* node) = 0;
    virtual void visit(VarDeclNode* node) = 0;
    virtual void visit(FunctionNode* node) = 0;
    // ... more visit methods
};
```

---

## 9. Semantic Analysis Rules

### 9.1 Symbol Table
```cpp
struct Symbol {
    std::string name;
    std::string type;      // "int", "float", "bool", "string", "array"
    bool isArray;
    int arraySize;
    bool isInitialized;
    bool isFunction;
    std::vector<std::string> paramTypes;
    std::string returnType;
};

class SymbolTable {
private:
    std::map<std::string, Symbol> symbols;
    std::vector<std::map<std::string, Symbol>> scopes;  // For function scope
    
public:
    void addSymbol(const Symbol& sym);
    Symbol* lookup(const std::string& name);
    bool isDeclared(const std::string& name);
    void enterScope();
    void exitScope();
};
```

### 9.2 Type System
```
Supported Types:
  - int (32-bit integer)
  - float (floating-point)
  - bool (true/false)
  - string (text)
  - array (fixed-size collection)

Type Compatibility Rules:
  - int + int â†’ int
  - float + float â†’ float
  - int + float â†’ float (promotion)
  - bool: only logical operations
  - string: only concatenation (+)
  - array: type must match elements
```

### 9.3 Semantic Checks
```cpp
class SemanticAnalyzer : public ASTVisitor {
private:
    SymbolTable symbolTable;
    std::vector<std::string> errors;
    
public:
    bool analyze(ProgramNode* ast);
    
    // Checks performed:
    // 1. All variables declared before use
    // 2. No duplicate declarations
    // 3. Type compatibility in operations
    // 4. Function parameters match arguments
    // 5. Return types match function signature
    // 6. Array indices are integers
    // 7. No undefined function calls
};
```

### 9.4 Example Error Messages
```
Line 5: Variable 'x' used before declaration
Line 10: Type mismatch: int expected, got float
Line 15: Function 'foo' not defined
Line 20: Array index must be integer, got bool
Line 25: Cannot assign float to int variable 'count'
```

---

## 10. Intermediate Representation (IR)

### 10.1 Simple IR Format
While some compilers use intermediate representations, ParseX uses the AST directly with type annotations as the IR.

**IR Properties:**
- Each expression node has `.type` field set
- Each variable has scope information
- Function calls are fully validated
- Array bounds are known

### 10.2 Example IR (Annotated AST)
```
Program "Example"
â”œâ”€ VarDecl: int x (type="int", initialized=true)
â”‚  â””â”€ Literal: 5 (type="int")
â”œâ”€ VarDecl: float y (type="float", initialized=true)
â”‚  â””â”€ Literal: 3.14 (type="float")
â””â”€ WriteNode
   â””â”€ BinaryExpr: x + y (type="float")
      â”œâ”€ Variable: x (type="int")
      â””â”€ Variable: y (type="float")
```

---

## 11. Code Generation Strategy

### 11.1 C Code Generation Overview
```cpp
class CodeGenerator : public ASTVisitor {
private:
    std::string currentIndent;
    std::string headerCode;    // #include, type defs
    std::string globalVars;    // Global variables
    std::string functionDefs;  // Function definitions
    std::string mainCode;      // Main function body
    
public:
    std::string generate(ProgramNode* ast);
    
    // Utility methods
    std::string indent();
    std::string dedent();
    std::string getCType(const std::string& ParseXType);
};
```

### 11.2 Code Generation Rules

#### Literals
```
Int:     "5" â†’ "5"
Float:   "3.14" â†’ "3.14f"
String:  "hello" â†’ "\"hello\""
Bool:    "true" â†’ "1"
          "false" â†’ "0"
```

#### Variables
```
int x = 5  â†’  int x = 5;
```

#### Operations
```
x + y      â†’  (x + y)
x > 5      â†’  (x > 5)
not x      â†’  (!x)
```

#### Control Flow
```
if cond then          â†’  if (cond) {
  ...                        ...
else                   } else {
  ...                        ...
endif                  }

while cond do          â†’  while (cond) {
  ...                        ...
endwhile               }
```

#### Functions
```
function add(int a, int b) returns int
  return a + b
endfunction

â†’

int add(int a, int b) {
    return (a + b);
}
```

#### I/O Operations
```
write x          â†’  printf("%d\n", x);
write "text"     â†’  printf("text\n");
read x           â†’  scanf("%d", &x);
```

---

## 12. Example: Complete Compilation Pipeline

### 12.1 Source Code (.px)
```ParseX
program Fibonacci

  function fibonacci(int n) returns int
    if n <= 1 then
      return n
    else
      int f1 = fibonacci(n - 1)
      int f2 = fibonacci(n - 2)
      return f1 + f2
    endif
  endfunction

  int result = fibonacci(10)
  write result

endprogram
```

### 12.2 Tokens (After Lexer)
```
Token(KEYWORD_PROGRAM, "program", 1:1)
Token(IDENTIFIER, "Fibonacci", 1:9)
Token(KEYWORD_FUNCTION, "function", 3:3)
Token(IDENTIFIER, "fibonacci", 3:12)
Token(LPAREN, "(", 3:22)
Token(KEYWORD_INT, "int", 3:23)
Token(IDENTIFIER, "n", 3:27)
Token(RPAREN, ")", 3:28)
Token(KEYWORD_RETURNS, "returns", 3:30)
Token(KEYWORD_INT, "int", 3:38)
... (and so on)
```

### 12.3 AST (After Parser)
```
ProgramNode
â”œâ”€ name: "Fibonacci"
â”œâ”€ declarations:
â”‚  â””â”€ FunctionNode
â”‚     â”œâ”€ name: "fibonacci"
â”‚     â”œâ”€ params: [(int, n)]
â”‚     â”œâ”€ returnType: "int"
â”‚     â””â”€ statements:
â”‚        â””â”€ IfNode
â”‚           â”œâ”€ condition: BinaryExprNode(<=)
â”‚           â”œâ”€ thenBranch: [ReturnNode(VariableNode(n))]
â”‚           â””â”€ elseBranch:
â”‚              â”œâ”€ VarDeclNode(f1)
â”‚              â”œâ”€ VarDeclNode(f2)
â”‚              â””â”€ ReturnNode(BinaryExprNode(+))
â””â”€ statements:
   â”œâ”€ VarDeclNode(result)
   â””â”€ WriteNode(VariableNode(result))
```

### 12.4 Generated C Code
```c
#include <stdio.h>
#include <stdbool.h>

int fibonacci(int n) {
    if ((n <= 1)) {
        return n;
    } else {
        int f1 = fibonacci((n - 1));
        int f2 = fibonacci((n - 2));
        return (f1 + f2);
    }
}

int main() {
    int result = fibonacci(10);
    printf("%d\n", result);
    return 0;
}
```

### 12.5 Compilation & Execution
```bash
$ ParseX fibonacci.px -o fibonacci
[Compiling: fibonacci.px]
[Generating: fibonacci.c]
[Running: gcc -o fibonacci fibonacci.c -lm]
[Output saved to: fibonacci]

$ ./fibonacci
55
```

---

## 13. Project Folder Structure

```
d:/ParseX/
â”‚
â”œâ”€â”€ README.md                          # Project overview
â”œâ”€â”€ LANGUAGE_DESIGN.md                 # This document
â”œâ”€â”€ CMakeLists.txt                     # Build configuration
â”œâ”€â”€ Makefile                           # Simple build
â”‚
â”œâ”€â”€ src/
â”‚   â”œâ”€â”€ main.cpp                       # Entry point
â”‚   â”œâ”€â”€ lexer.h / lexer.cpp           # Tokenization
â”‚   â”œâ”€â”€ token.h                        # Token definitions
â”‚   â”œâ”€â”€ parser.h / parser.cpp         # Parsing
â”‚   â”œâ”€â”€ ast.h                          # AST node definitions
â”‚   â”œâ”€â”€ semantic_analyzer.h / semantic_analyzer.cpp
â”‚   â”œâ”€â”€ code_generator.h / code_generator.cpp
â”‚   â”œâ”€â”€ symbol_table.h / symbol_table.cpp
â”‚   â””â”€â”€ utils.h / utils.cpp           # Helper functions
â”‚
â”œâ”€â”€ tests/
â”‚   â”œâ”€â”€ test_lexer.cpp                # Lexer tests
â”‚   â”œâ”€â”€ test_parser.cpp               # Parser tests
â”‚   â”œâ”€â”€ test_semantic.cpp             # Semantic analyzer tests
â”‚   â”œâ”€â”€ test_codegen.cpp              # Code generator tests
â”‚   â””â”€â”€ test_integration.cpp          # End-to-end tests
â”‚
â”œâ”€â”€ examples/
â”‚   â”œâ”€â”€ hello_world.px               # Hello world program
â”‚   â”œâ”€â”€ variables.px                 # Variable declarations
â”‚   â”œâ”€â”€ functions.px                 # Function definitions
â”‚   â”œâ”€â”€ fibonacci.px                 # Fibonacci example
â”‚   â”œâ”€â”€ array_sum.px                 # Array operations
â”‚   â””â”€â”€ generated/
â”‚       â”œâ”€â”€ hello_world.c             # Generated C code
â”‚       â”œâ”€â”€ fibonacci.c               # Generated C code
â”‚       â””â”€â”€ ... (other generated files)
â”‚
â”œâ”€â”€ docs/
â”‚   â”œâ”€â”€ VIVA_GUIDE.md                 # How to explain in viva
â”‚   â”œâ”€â”€ IMPLEMENTATION_NOTES.md       # Technical notes
â”‚   â”œâ”€â”€ ERROR_HANDLING.md             # Error messages & recovery
â”‚   â””â”€â”€ GRAMMAR.ebnf                  # Formal grammar
â”‚
â””â”€â”€ build/
    â”œâ”€â”€ ParseX (executable)          # Compiled compiler
    â””â”€â”€ ... (object files, binaries)
```

---

## 14. Implementation Roadmap

### Phase 1: Foundation (Week 1)
- [ ] Set up project structure
- [ ] Create Token class and TokenType enum
- [ ] Implement basic Lexer skeleton
- [ ] Write simple tokenization tests

### Phase 2: Lexer (Week 1-2)
- [ ] Implement keyword recognition
- [ ] Implement identifier tokenization
- [ ] Implement number parsing (int, float)
- [ ] Implement string parsing
- [ ] Implement operator parsing
- [ ] Handle comments and whitespace
- [ ] Add error reporting for invalid tokens

### Phase 3: Parser (Week 2-3)
- [ ] Create AST node classes
- [ ] Implement recursive descent parser
- [ ] Implement expression parsing (with precedence)
- [ ] Implement statement parsing
- [ ] Implement function declaration parsing
- [ ] Test parser with sample programs

### Phase 4: Semantic Analysis (Week 3-4)
- [ ] Implement symbol table
- [ ] Add variable declaration tracking
- [ ] Add type checking
- [ ] Add scope management
- [ ] Add error reporting

### Phase 5: Code Generator (Week 4-5)
- [ ] Implement AST visitor for C code generation
- [ ] Generate declarations
- [ ] Generate expressions
- [ ] Generate statements
- [ ] Generate functions
- [ ] Add proper indentation and formatting

### Phase 6: Integration & Testing (Week 5-6)
- [ ] Write end-to-end tests
- [ ] Test with sample programs
- [ ] Fix bugs and edge cases
- [ ] Document all error messages

### Phase 7: Documentation & Viva (Week 6-7)
- [ ] Prepare viva explanation guide
- [ ] Create demonstration examples
- [ ] Document compiler phases
- [ ] Write comprehensive README

---

## 15. Error Handling & Recovery

### 15.1 Lexer Errors
```
Error: Invalid character '@' at line 5, column 12
  â†’ Skip character and continue
  
Error: Unterminated string at line 8
  â†’ Report error and recover at newline
```

### 15.2 Parser Errors
```
Error: Expected ';' but found 'int' at line 3
  â†’ Suggest missing token
  â†’ Try to recover and continue
  
Error: Unexpected token 'endprogram' in statement
  â†’ Recover to next statement or end block
```

### 15.3 Semantic Errors
```
Error: Variable 'count' used before declaration at line 5
  â†’ Continue analysis but mark as error
  
Error: Type mismatch in operation at line 7
  â†’ Infer type from context if possible
  â†’ Otherwise, use default type
```

### 15.4 Code Generation Errors
```
Error: Function 'foo' not found during generation
  â†’ Should have been caught in semantic phase
  â†’ Still check and emit helpful message
```

---

## 16. Viva Voce Preparation

### 16.1 Key Questions & Answers

**Q1: What is the purpose of your language?**
```
A: ParseX is an educational programming language designed to teach 
students about compiler construction. It demonstrates all major compiler 
phases: lexical analysis, parsing, semantic analysis, and code generation.
```

**Q2: Why did you choose C as the target language?**
```
A: C is widely available, has a mature compiler (GCC), and produces 
efficient code. Using C as intermediate allows us to leverage existing 
tools and focus on compiler design rather than machine code generation.
```

**Q3: Explain your lexer design.**
```
A: The lexer is a simple scanner that reads input character-by-character.
It maintains state for line/column tracking. It has special handlers for:
- Keywords: matched against a keyword map
- Identifiers: alphanumeric + underscore
- Numbers: both integers and floats
- Strings: character-by-character until closing quote
- Operators: matched as single or double-char sequences
```

**Q4: Why use recursive descent parsing?**
```
A: Recursive descent is intuitive and easy to understand. Each grammar 
rule corresponds directly to a function, making the code self-documenting. 
Though slower than LL(1) or LR parsing, clarity is more important than 
performance for an educational compiler.
```

**Q5: How do you handle type checking?**
```
A: During semantic analysis, each expression is assigned a type. When 
two values are combined, we check if the operation is valid for their types.
We support implicit type promotion (intâ†’float) and report type mismatches.
```

**Q6: Explain code generation approach.**
```
A: We use the Visitor pattern to traverse the AST. For each node type, 
we generate corresponding C code. Expressions generate expressions, 
statements generate statements, and functions generate functions.
String concatenation builds the final C program.
```

**Q7: How do you handle scoping?**
```
A: The symbol table maintains a stack of scopes. When entering a function,
we push a new scope. Variables declared in that scope are added to the 
current scope. When exiting, we pop the scope. Name lookup searches from 
innermost to outermost scope.
```

**Q8: What compiler design patterns do you use?**
```
A: We use several:
- Visitor Pattern: for AST traversal (semantic analysis, code generation)
- Builder Pattern: for constructing tokens and AST nodes
- Strategy Pattern: different analysis strategies per node type
- Factory Pattern: creating appropriate node types during parsing
```

### 16.2 Live Demonstration Script
```
Step 1: Show source code (.px file)
  "This is our ParseX program that calculates Fibonacci numbers."

Step 2: Run compiler
  $ ./ParseX fibonacci.px -o fibonacci
  [Shows: Lexer tokens, Parser output, Semantic checks]

Step 3: Show generated C code
  "Notice how clean and readable the generated C code is. 
   This proves our semantic analysis was correct."

Step 4: Compile with GCC
  $ gcc -o fibonacci fibonacci.c

Step 5: Run executable
  $ ./fibonacci
  Output: 55

Step 6: Explain error handling
  "If we introduce a type error..." (modify source)
  "The compiler catches it before C compilation."
```

### 16.3 Common Questions You Might Face

**Q: How does your compiler compare to industry compilers?**
```
A: Industry compilers like GCC are highly optimized and use advanced 
techniques (SSA, dataflow analysis, register allocation). Our compiler 
prioritizes educational clarity. The pipeline is similar, but with 
simplified analysis and no optimizations.
```

**Q: Can you extend ParseX further?**
```
A: Yes! Possible extensions:
- Structs for basic OOP
- More operators (bitwise, etc.)
- String manipulation functions
- File I/O operations
- Better error messages
```

**Q: How would you handle optimization?**
```
A: We could add an optimization phase between semantic analysis and 
code generation. Examples:
- Constant folding: 5 + 3 â†’ 8
- Dead code elimination
- Common subexpression elimination
However, for this project, clarity is prioritized over performance.
```

**Q: How did you validate your compiler?**
```
A: We wrote comprehensive tests:
- Unit tests for each component (lexer, parser, etc.)
- Integration tests with sample programs
- Tests for error cases and edge cases
- Verification that generated C code compiles and runs correctly
```

---

## Summary

ParseX is a carefully designed educational compiler project that clearly demonstrates:

1. **Lexical Analysis:** Tokenization with state tracking
2. **Syntax Analysis:** Recursive descent parsing building an AST
3. **Semantic Analysis:** Type checking and symbol table management
4. **Code Generation:** Clean C code emission

The language is minimal yet complete enough to run interesting programs. The compiler architecture is transparent and educational, making it ideal for teaching compiler design concepts.

---

**Author's Note for Viva:**
"ParseX demonstrates that you don't need thousands of lines of code to build a complete compiler. By focusing on clarity and sound design principles, we created a tool that clearly teaches each compiler phase. The generated C code's readability proves that proper semantic analysis leads to correct code generation."

