#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
#include <memory>

// Forward declaration
class ASTVisitor;

/**
 * Base class for all AST nodes
 */
class Node {
public:
    virtual ~Node() = default;
    virtual void accept(ASTVisitor* visitor) = 0;
};

/**
 * Expression node base class
 */
class ExprNode : public Node {
public:
    std::string type;  // Type determined during semantic analysis
    ExprNode() : type("") {}
    virtual ~ExprNode() = default;
};

// ============================================================================
// LITERALS
// ============================================================================

class LiteralNode : public ExprNode {
public:
    std::string value;
    
    LiteralNode(const std::string& val) : value(val) {}
    void accept(ASTVisitor* visitor) override;
};

// ============================================================================
// VARIABLES
// ============================================================================

class VariableNode : public ExprNode {
public:
    std::string name;
    
    VariableNode(const std::string& n) : name(n) {}
    void accept(ASTVisitor* visitor) override;
};

// ============================================================================
// ARRAY ACCESS
// ============================================================================

class ArrayAccessNode : public ExprNode {
public:
    std::string name;
    std::unique_ptr<ExprNode> index;
    
    ArrayAccessNode(const std::string& n, std::unique_ptr<ExprNode> idx)
        : name(n), index(std::move(idx)) {}
    void accept(ASTVisitor* visitor) override;
};

// ============================================================================
// BINARY OPERATIONS
// ============================================================================

class BinaryExprNode : public ExprNode {
public:
    std::unique_ptr<ExprNode> left;
    std::string op;  // "+", "-", "*", "/", "==", "!=", etc.
    std::unique_ptr<ExprNode> right;
    
    BinaryExprNode(std::unique_ptr<ExprNode> l, const std::string& o, std::unique_ptr<ExprNode> r)
        : left(std::move(l)), op(o), right(std::move(r)) {}
    void accept(ASTVisitor* visitor) override;
};

// ============================================================================
// UNARY OPERATIONS
// ============================================================================

class UnaryExprNode : public ExprNode {
public:
    std::string op;  // "-", "not"
    std::unique_ptr<ExprNode> operand;
    
    UnaryExprNode(const std::string& o, std::unique_ptr<ExprNode> expr)
        : op(o), operand(std::move(expr)) {}
    void accept(ASTVisitor* visitor) override;
};

// ============================================================================
// FUNCTION CALL
// ============================================================================

class FunctionCallNode : public ExprNode {
public:
    std::string name;
    std::vector<std::unique_ptr<ExprNode>> arguments;
    
    FunctionCallNode(const std::string& n) : name(n) {}
    void accept(ASTVisitor* visitor) override;
};

// ============================================================================
// STATEMENTS
// ============================================================================

class StatementNode : public Node {
public:
    virtual ~StatementNode() = default;
};

class AssignmentNode : public StatementNode {
public:
    std::string target;
    std::unique_ptr<ExprNode> index;  // nullptr for simple assignment, expr for array[idx]
    std::unique_ptr<ExprNode> value;
    
    AssignmentNode(const std::string& t, std::unique_ptr<ExprNode> idx, std::unique_ptr<ExprNode> v)
        : target(t), index(std::move(idx)), value(std::move(v)) {}
    void accept(ASTVisitor* visitor) override;
};

class IfNode : public StatementNode {
public:
    std::unique_ptr<ExprNode> condition;
    std::vector<std::unique_ptr<Node>> thenBranch;
    std::vector<std::unique_ptr<Node>> elseBranch;
    
    IfNode(std::unique_ptr<ExprNode> cond) : condition(std::move(cond)) {}
    void accept(ASTVisitor* visitor) override;
};

class WhileNode : public StatementNode {
public:
    std::unique_ptr<ExprNode> condition;
    std::vector<std::unique_ptr<Node>> body;
    
    WhileNode(std::unique_ptr<ExprNode> cond) : condition(std::move(cond)) {}
    void accept(ASTVisitor* visitor) override;
};

class ReturnNode : public StatementNode {
public:
    std::unique_ptr<ExprNode> value;
    
    ReturnNode(std::unique_ptr<ExprNode> val = nullptr) : value(std::move(val)) {}
    void accept(ASTVisitor* visitor) override;
};

class WriteNode : public StatementNode {
public:
    std::unique_ptr<ExprNode> expression;
    
    WriteNode(std::unique_ptr<ExprNode> expr) : expression(std::move(expr)) {}
    void accept(ASTVisitor* visitor) override;
};

class ReadNode : public StatementNode {
public:
    std::string varName;
    
    ReadNode(const std::string& name) : varName(name) {}
    void accept(ASTVisitor* visitor) override;
};

// ============================================================================
// DECLARATIONS
// ============================================================================

class VarDeclNode : public Node {
public:
    std::string type;
    std::string name;
    std::unique_ptr<ExprNode> initializer;
    
    VarDeclNode(const std::string& t, const std::string& n, std::unique_ptr<ExprNode> init = nullptr)
        : type(t), name(n), initializer(std::move(init)) {}
    void accept(ASTVisitor* visitor) override;
};

class ArrayDeclNode : public Node {
public:
    std::string type;
    std::string name;
    int size;
    std::vector<std::unique_ptr<ExprNode>> initializers;
    
    ArrayDeclNode(const std::string& t, const std::string& n, int s)
        : type(t), name(n), size(s) {}
    void accept(ASTVisitor* visitor) override;
};

class FunctionNode : public Node {
public:
    std::string name;
    std::vector<std::pair<std::string, std::string>> params;  // (type, name)
    std::string returnType;
    std::vector<std::unique_ptr<Node>> statements;
    
    FunctionNode(const std::string& n, const std::string& rt)
        : name(n), returnType(rt) {}
    void accept(ASTVisitor* visitor) override;
};

// ============================================================================
// PROGRAM (ROOT)
// ============================================================================

class ProgramNode : public Node {
public:
    std::string name;
    std::vector<std::unique_ptr<Node>> declarations;
    std::vector<std::unique_ptr<Node>> statements;
    
    ProgramNode(const std::string& n) : name(n) {}
    void accept(ASTVisitor* visitor) override;
};

// ============================================================================
// VISITOR INTERFACE
// ============================================================================

class ASTVisitor {
public:
    virtual ~ASTVisitor() = default;
    
    // Program and Declarations
    virtual void visit(ProgramNode* node) = 0;
    virtual void visit(VarDeclNode* node) = 0;
    virtual void visit(ArrayDeclNode* node) = 0;
    virtual void visit(FunctionNode* node) = 0;
    
    // Statements
    virtual void visit(AssignmentNode* node) = 0;
    virtual void visit(IfNode* node) = 0;
    virtual void visit(WhileNode* node) = 0;
    virtual void visit(ReturnNode* node) = 0;
    virtual void visit(WriteNode* node) = 0;
    virtual void visit(ReadNode* node) = 0;
    
    // Expressions
    virtual void visit(LiteralNode* node) = 0;
    virtual void visit(VariableNode* node) = 0;
    virtual void visit(ArrayAccessNode* node) = 0;
    virtual void visit(BinaryExprNode* node) = 0;
    virtual void visit(UnaryExprNode* node) = 0;
    virtual void visit(FunctionCallNode* node) = 0;
};

#endif // AST_H
