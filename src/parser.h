#ifndef PARSER_H
#define PARSER_H

#include "token.h"
#include "ast.h"
#include <vector>
#include <memory>

/**
 * Parser - Converts token stream into Abstract Syntax Tree
 * 
 * Uses recursive descent parsing:
 * - Each grammar rule corresponds to a function
 * - Functions call each other to build the parse tree
 * - Operator precedence handled by function nesting
 */
class Parser {
private:
    std::vector<Token> tokens;
    size_t current;
    std::vector<std::string> errors;

public:
    /**
     * Constructor - initializes parser with token stream
     */
    Parser(const std::vector<Token>& tkns);

    /**
     * Main parsing function - returns the program AST
     */
    std::unique_ptr<ProgramNode> parse();

    /**
     * Get all errors encountered during parsing
     */
    const std::vector<std::string>& getErrors() const { return errors; }

    /**
     * Check if parsing succeeded (no errors)
     */
    bool hadError() const { return !errors.empty(); }

private:
    // Top-level parsing
    std::unique_ptr<ProgramNode> parseProgram();
    std::vector<std::unique_ptr<Node>> parseDeclarations();
    std::vector<std::unique_ptr<Node>> parseStatements();

    // Declarations
    std::unique_ptr<Node> parseDeclaration();
    std::unique_ptr<FunctionNode> parseFunctionDecl();
    std::vector<std::pair<std::string, std::string>> parseParameterList();

    // Statements
    std::unique_ptr<Node> parseStatement();
    std::unique_ptr<IfNode> parseIfStatement();
    std::unique_ptr<WhileNode> parseWhileStatement();
    std::unique_ptr<ReturnNode> parseReturnStatement();
    std::unique_ptr<WriteNode> parseWriteStatement();
    std::unique_ptr<ReadNode> parseReadStatement();
    std::unique_ptr<AssignmentNode> parseAssignment();

    // Expressions (with operator precedence)
    std::unique_ptr<ExprNode> parseExpression();
    std::unique_ptr<ExprNode> parseLogicalOr();
    std::unique_ptr<ExprNode> parseLogicalAnd();
    std::unique_ptr<ExprNode> parseEquality();
    std::unique_ptr<ExprNode> parseComparison();
    std::unique_ptr<ExprNode> parseTerm();
    std::unique_ptr<ExprNode> parseFactor();
    std::unique_ptr<ExprNode> parseUnary();
    std::unique_ptr<ExprNode> parsePrimary();

    // Helper utilities
    Token peek();
    Token peekNext();
    Token advance();
    bool check(TokenType type);
    bool match(TokenType type);
    bool matchAny(std::initializer_list<TokenType> types);
    Token consume(TokenType type, const std::string& message);
    void error(const std::string& message);
    bool isAtEnd();
    
    // For parsing type names
    bool isType();
    std::string parseType();
};

#endif // PARSER_H
