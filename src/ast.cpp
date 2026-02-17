#include "ast.h"

// Implementation of accept() methods for all AST nodes
// These implement the Visitor pattern for tree traversal

// Literals
void LiteralNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// Variables
void VariableNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// Array Access
void ArrayAccessNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// Binary Expressions
void BinaryExprNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// Unary Expressions
void UnaryExprNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// Function Calls
void FunctionCallNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// Statements
void AssignmentNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

void IfNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

void WhileNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

void ReturnNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

void WriteNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

void ReadNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

// Declarations
void VarDeclNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

void ArrayDeclNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

void FunctionNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}

void ProgramNode::accept(ASTVisitor* visitor) {
    visitor->visit(this);
}
