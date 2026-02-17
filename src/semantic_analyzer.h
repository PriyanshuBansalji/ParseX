#ifndef SEMANTIC_ANALYZER_H
#define SEMANTIC_ANALYZER_H

#include "ast.h"
#include "symbol_table.h"
#include <vector>
#include <string>

/**
 * SemanticAnalyzer - performs semantic analysis on the AST
 * 
 * Checks:
 * - All variables declared before use
 * - No duplicate declarations
 * - Type compatibility in operations
 * - Function parameters match arguments
 * - Return types match function signature
 * - Array indices are integers
 */
class SemanticAnalyzer : public ASTVisitor {
private:
    SymbolTable symbolTable;
    std::vector<std::string> errors;
    std::string currentFunctionReturnType;
    bool isInFunction;

public:
    SemanticAnalyzer();

    /**
     * Main analysis function
     */
    bool analyze(ProgramNode* ast);

    /**
     * Get all errors
     */
    const std::vector<std::string>& getErrors() const { return errors; }

    /**
     * Check if analysis succeeded
     */
    bool hadError() const { return !errors.empty(); }

    // Visitor methods
    void visit(ProgramNode* node) override;
    void visit(VarDeclNode* node) override;
    void visit(ArrayDeclNode* node) override;
    void visit(FunctionNode* node) override;
    void visit(AssignmentNode* node) override;
    void visit(IfNode* node) override;
    void visit(WhileNode* node) override;
    void visit(ReturnNode* node) override;
    void visit(WriteNode* node) override;
    void visit(ReadNode* node) override;
    void visit(LiteralNode* node) override;
    void visit(VariableNode* node) override;
    void visit(ArrayAccessNode* node) override;
    void visit(BinaryExprNode* node) override;
    void visit(UnaryExprNode* node) override;
    void visit(FunctionCallNode* node) override;

private:
    /**
     * Get the C type name for EDULANG types
     */
    static std::string getCType(const std::string& type);

    /**
     * Check if a type is valid
     */
    static bool isValidType(const std::string& type);

    /**
     * Check if two types are compatible
     */
    static bool areTypesCompatible(const std::string& from, const std::string& to);

    /**
     * Get the resulting type from a binary operation
     */
    static std::string getOperationResultType(const std::string& op, 
                                             const std::string& leftType,
                                             const std::string& rightType);

    /**
     * Report an error
     */
    void error(const std::string& message);
};

#endif // SEMANTIC_ANALYZER_H
