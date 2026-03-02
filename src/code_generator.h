#ifndef CODE_GENERATOR_H
#define CODE_GENERATOR_H

#include "ast.h"
#include <string>
#include <sstream>
#include <set>

/**
 * CodeGenerator - Converts AST to C source code
 * 
 * Strategy:
 * - Traverse AST using Visitor pattern
 * - Build C code string incrementally
 * - Maintain proper indentation for readability
 * - Generate standard C with stdio for I/O
 */
class CodeGenerator : public ASTVisitor {
private:
    std::stringstream headerCode;     // #include, type definitions
    std::stringstream globalVars;     // Global variable declarations
    std::stringstream functionDefs;   // Function definitions
    std::stringstream mainCode;       // Main function body
    std::stringstream* currentStream; // Pointer to the current output stream
    
    std::string currentIndent;        // Current indentation level
    int indentLevel;
    bool inFunction;
    bool inMain;
    std::set<std::string> declaredGlobals;

public:
    CodeGenerator();

    /**
     * Main code generation function
     */
    std::string generate(ProgramNode* ast);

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
     * Utility methods
     */
    void indent();
    void dedent();
    std::string getIndent();
    
    std::string getCType(const std::string& ParseXType);
    std::string getFormatSpecifier(const std::string& type);
    
    // For building expressions
    std::string lastExprResult;
};

#endif // CODE_GENERATOR_H
