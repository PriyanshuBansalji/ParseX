#include "semantic_analyzer.h"
#include <iostream>
#include <sstream>

/**
 * Constructor
 */
SemanticAnalyzer::SemanticAnalyzer() 
    : isInFunction(false) {}

/**
 * Main analysis function
 */
bool SemanticAnalyzer::analyze(ProgramNode* ast) {
    if (!ast) return false;
    
    ast->accept(this);
    return !hadError();
}

/**
 * Visit Program Node
 */
void SemanticAnalyzer::visit(ProgramNode* node) {
    // Process all declarations first
    for (auto& decl : node->declarations) {
        decl->accept(this);
    }

    // Then process statements
    for (auto& stmt : node->statements) {
        stmt->accept(this);
    }
}

/**
 * Visit Variable Declaration
 */
void SemanticAnalyzer::visit(VarDeclNode* node) {
    if (!isValidType(node->type)) {
        error("Invalid type '" + node->type + "' for variable '" + node->name + "'");
        return;
    }

    if (symbolTable.isDeclaredInCurrentScope(node->name)) {
        error("Variable '" + node->name + "' already declared");
        return;
    }

    // If there's an initializer, check its type
    if (node->initializer) {
        node->initializer->accept(this);
        
        if (!areTypesCompatible(node->initializer->type, node->type)) {
            error("Type mismatch in initialization of '" + node->name + 
                  "': cannot assign " + node->initializer->type + " to " + node->type);
        }
    }

    // Add to symbol table
    Symbol sym;
    sym.name = node->name;
    sym.type = node->type;
    sym.isArray = false;
    sym.arraySize = 0;
    sym.isInitialized = (node->initializer != nullptr);
    sym.isFunction = false;
    sym.scope = symbolTable.getScopeDepth();
    
    symbolTable.addSymbol(sym);
}

/**
 * Visit Array Declaration
 */
void SemanticAnalyzer::visit(ArrayDeclNode* node) {
    if (!isValidType(node->type)) {
        error("Invalid type '" + node->type + "' for array '" + node->name + "'");
        return;
    }

    if (symbolTable.isDeclaredInCurrentScope(node->name)) {
        error("Array '" + node->name + "' already declared");
        return;
    }

    if (node->size <= 0) {
        error("Array size must be positive for '" + node->name + "'");
        return;
    }

    // Add to symbol table
    Symbol sym;
    sym.name = node->name;
    sym.type = node->type;
    sym.isArray = true;
    sym.arraySize = node->size;
    sym.isInitialized = false;
    sym.isFunction = false;
    sym.scope = symbolTable.getScopeDepth();
    
    symbolTable.addSymbol(sym);
}

/**
 * Visit Function Declaration
 */
void SemanticAnalyzer::visit(FunctionNode* node) {
    if (!isValidType(node->returnType) && node->returnType != "void") {
        error("Invalid return type '" + node->returnType + "' for function '" + node->name + "'");
        return;
    }

    if (symbolTable.isDeclaredInCurrentScope(node->name)) {
        error("Function '" + node->name + "' already declared");
        return;
    }

    // Add function to symbol table
    Symbol funcSym;
    funcSym.name = node->name;
    funcSym.type = node->returnType;
    funcSym.isFunction = true;
    funcSym.returnType = node->returnType;
    
    for (const auto& param : node->params) {
        if (!isValidType(param.first)) {
            error("Invalid parameter type '" + param.first + "' in function '" + node->name + "'");
        }
        funcSym.paramTypes.push_back(param.first);
    }
    
    funcSym.scope = symbolTable.getScopeDepth();
    symbolTable.addSymbol(funcSym);

    // Enter function scope
    symbolTable.enterScope();
    
    bool prevInFunction = isInFunction;
    std::string prevReturnType = currentFunctionReturnType;
    
    isInFunction = true;
    currentFunctionReturnType = node->returnType;

    // Add parameters to function's local scope
    for (const auto& param : node->params) {
        Symbol paramSym;
        paramSym.name = param.second;
        paramSym.type = param.first;
        paramSym.isArray = false;
        paramSym.isInitialized = true;
        paramSym.isFunction = false;
        paramSym.scope = symbolTable.getScopeDepth();
        symbolTable.addSymbol(paramSym);
    }

    // Analyze function body
    for (auto& stmt : node->statements) {
        stmt->accept(this);
    }

    // Exit function scope
    symbolTable.exitScope();
    isInFunction = prevInFunction;
    currentFunctionReturnType = prevReturnType;
}

/**
 * Visit Assignment
 */
void SemanticAnalyzer::visit(AssignmentNode* node) {
    // Analyze the value expression
    node->value->accept(this);

    // Look up target variable
    Symbol* target = symbolTable.lookup(node->target);
    if (!target) {
        error("Variable '" + node->target + "' not declared");
        return;
    }

    if (target->isFunction) {
        error("Cannot assign to function '" + node->target + "'");
        return;
    }

    // Check array access
    if (node->index) {
        // Array assignment
        if (!target->isArray) {
            error("Variable '" + node->target + "' is not an array");
            return;
        }

        node->index->accept(this);
        if (node->index->type != "int") {
            error("Array index must be integer, got " + node->index->type);
        }

        // Check type compatibility
        if (!areTypesCompatible(node->value->type, target->type)) {
            error("Type mismatch in array assignment: cannot assign " + 
                  node->value->type + " to " + target->type);
        }
    } else {
        // Simple variable assignment
        if (target->isArray) {
            error("Cannot assign to array '" + node->target + "' without index");
            return;
        }

        if (!areTypesCompatible(node->value->type, target->type)) {
            error("Type mismatch: cannot assign " + node->value->type + 
                  " to " + target->type + " variable '" + node->target + "'");
        }
    }
}

/**
 * Visit If Statement
 */
void SemanticAnalyzer::visit(IfNode* node) {
    node->condition->accept(this);

    for (auto& stmt : node->thenBranch) {
        stmt->accept(this);
    }

    for (auto& stmt : node->elseBranch) {
        stmt->accept(this);
    }
}

/**
 * Visit While Statement
 */
void SemanticAnalyzer::visit(WhileNode* node) {
    node->condition->accept(this);

    for (auto& stmt : node->body) {
        stmt->accept(this);
    }
}

/**
 * Visit Return Statement
 */
void SemanticAnalyzer::visit(ReturnNode* node) {
    if (!isInFunction) {
        error("Return statement outside function");
        return;
    }

    if (node->value) {
        node->value->accept(this);
        
        if (currentFunctionReturnType != "void" && 
            !areTypesCompatible(node->value->type, currentFunctionReturnType)) {
            error("Return type mismatch: expected " + currentFunctionReturnType + 
                  ", got " + node->value->type);
        }
    }
}

/**
 * Visit Write Statement
 */
void SemanticAnalyzer::visit(WriteNode* node) {
    node->expression->accept(this);
}

/**
 * Visit Read Statement
 */
void SemanticAnalyzer::visit(ReadNode* node) {
    Symbol* var = symbolTable.lookup(node->varName);
    if (!var) {
        error("Variable '" + node->varName + "' not declared");
        return;
    }

    if (var->isArray) {
        error("Cannot read into array without index");
        return;
    }
}

/**
 * Visit Literal Node
 */
void SemanticAnalyzer::visit(LiteralNode* node) {
    // Type already set during parsing
}

/**
 * Visit Variable Node
 */
void SemanticAnalyzer::visit(VariableNode* node) {
    Symbol* var = symbolTable.lookup(node->name);
    if (!var) {
        error("Variable '" + node->name + "' not declared");
        node->type = "error";
        return;
    }

    if (var->isArray) {
        error("Array '" + node->name + "' requires index");
        node->type = "error";
        return;
    }

    if (var->isFunction) {
        error("Function '" + node->name + "' cannot be used as a variable");
        node->type = "error";
        return;
    }

    node->type = var->type;
}

/**
 * Visit Array Access Node
 */
void SemanticAnalyzer::visit(ArrayAccessNode* node) {
    Symbol* var = symbolTable.lookup(node->name);
    if (!var) {
        error("Variable '" + node->name + "' not declared");
        node->type = "error";
        return;
    }

    if (!var->isArray) {
        error("Variable '" + node->name + "' is not an array");
        node->type = "error";
        return;
    }

    // Check index type
    node->index->accept(this);
    if (node->index->type != "int") {
        error("Array index must be integer, got " + node->index->type);
    }

    node->type = var->type;
}

/**
 * Visit Binary Expression Node
 */
void SemanticAnalyzer::visit(BinaryExprNode* node) {
    node->left->accept(this);
    node->right->accept(this);

    node->type = getOperationResultType(node->op, node->left->type, node->right->type);
    
    if (node->type == "error") {
        error("Invalid operation: " + node->left->type + " " + node->op + " " + node->right->type);
    }
}

/**
 * Visit Unary Expression Node
 */
void SemanticAnalyzer::visit(UnaryExprNode* node) {
    node->operand->accept(this);

    if (node->op == "-") {
        if (node->operand->type == "int" || node->operand->type == "float") {
            node->type = node->operand->type;
        } else {
            error("Unary minus requires numeric type, got " + node->operand->type);
            node->type = "error";
        }
    } else if (node->op == "not") {
        node->type = "bool";
    }
}

/**
 * Visit Function Call Node
 */
void SemanticAnalyzer::visit(FunctionCallNode* node) {
    Symbol* func = symbolTable.lookup(node->name);
    if (!func) {
        error("Function '" + node->name + "' not declared");
        node->type = "error";
        return;
    }

    if (!func->isFunction) {
        error("'" + node->name + "' is not a function");
        node->type = "error";
        return;
    }

    // Check argument count
    if (node->arguments.size() != func->paramTypes.size()) {
        error("Function '" + node->name + "' expects " + 
              std::to_string(func->paramTypes.size()) + " arguments, got " + 
              std::to_string(node->arguments.size()));
    }

    // Check argument types
    for (size_t i = 0; i < node->arguments.size(); i++) {
        node->arguments[i]->accept(this);
        
        if (i < func->paramTypes.size()) {
            if (!areTypesCompatible(node->arguments[i]->type, func->paramTypes[i])) {
                error("Argument " + std::to_string(i + 1) + " to function '" + node->name + 
                      "': expected " + func->paramTypes[i] + ", got " + node->arguments[i]->type);
            }
        }
    }

    node->type = func->returnType;
}

// ============================================================================
// Helper Methods
// ============================================================================

std::string SemanticAnalyzer::getCType(const std::string& type) {
    if (type == "int") return "int";
    if (type == "float") return "float";
    if (type == "bool") return "int";  // bool is int in C
    if (type == "string") return "char*";
    if (type == "void") return "void";
    return "unknown";
}

bool SemanticAnalyzer::isValidType(const std::string& type) {
    return type == "int" || type == "float" || type == "bool" || type == "string";
}

bool SemanticAnalyzer::areTypesCompatible(const std::string& from, const std::string& to) {
    if (from == to) return true;
    
    // int can be promoted to float
    if (from == "int" && to == "float") return true;
    
    return false;
}

std::string SemanticAnalyzer::getOperationResultType(const std::string& op, 
                                                    const std::string& leftType,
                                                    const std::string& rightType) {
    // Arithmetic operations
    if (op == "+" || op == "-" || op == "*" || op == "/" || op == "%") {
        if ((leftType == "int" || leftType == "float") && 
            (rightType == "int" || rightType == "float")) {
            // If either is float, result is float
            if (leftType == "float" || rightType == "float") {
                return "float";
            }
            return "int";
        }
        return "error";
    }

    // Comparison operations (result is bool)
    if (op == "<" || op == ">" || op == "<=" || op == ">=" || 
        op == "==" || op == "!=") {
        if ((leftType == "int" || leftType == "float") && 
            (rightType == "int" || rightType == "float")) {
            return "bool";
        }
        if (leftType == "string" && rightType == "string") {
            return "bool";
        }
        if (leftType == "bool" && rightType == "bool") {
            return "bool";
        }
        return "error";
    }

    // Logical operations
    if (op == "and" || op == "or") {
        return "bool";
    }

    return "error";
}

void SemanticAnalyzer::error(const std::string& message) {
    std::stringstream ss;
    ss << "Semantic error: " << message;
    errors.push_back(ss.str());
    std::cerr << ss.str() << std::endl;
}
