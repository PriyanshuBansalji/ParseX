#include "code_generator.h"
#include <iostream>

/**
 * Constructor
 */
CodeGenerator::CodeGenerator() 
    : currentStream(&globalVars), indentLevel(0), inFunction(false), inMain(false) {
    // Add standard headers
    headerCode << "#include <stdio.h>\n"
               << "#include <stdlib.h>\n"
               << "#include <string.h>\n"
               << "#include <math.h>\n"
               << "#include <stdbool.h>\n\n";
}

/**
 * Main code generation function
 */
std::string CodeGenerator::generate(ProgramNode* ast) {
    if (!ast) return "";
    
    ast->accept(this);

    // Combine all parts
    std::stringstream result;
    result << headerCode.str();
    result << globalVars.str();
    result << "\n";
    result << functionDefs.str();
    result << "\nint main() {\n";
    result << mainCode.str();
    result << "    return 0;\n";
    result << "}\n";

    return result.str();
}

/**
 * Visit Program Node
 */
void CodeGenerator::visit(ProgramNode* node) {
    // Process declarations
    inFunction = false;
    inMain = false;
    currentStream = &globalVars;
    for (auto& decl : node->declarations) {
        decl->accept(this);
    }

    // Process statements (main body) - treat as if we're in a function
    inFunction = false; 
    inMain = true;
    currentStream = &mainCode;
    indentLevel = 1;
    for (auto& stmt : node->statements) {
        stmt->accept(this);
    }
    indentLevel = 0;
    inMain = false;
}

/**
 * Visit Variable Declaration
 */
void CodeGenerator::visit(VarDeclNode* node) {
    std::string cType = getCType(node->type);
    
    if (inFunction || inMain) {
        // Inside a function - can use initializers
        (*currentStream) << getIndent() << cType << " " << node->name;
        
        if (node->initializer) {
            node->initializer->accept(this);
            (*currentStream) << " = " << lastExprResult;
        }
        
        (*currentStream) << ";\n";
    } else {
        // Global scope - check if initializer is a simple literal
        bool isSimpleLiteral = false;
        if (node->initializer) {
            if (dynamic_cast<LiteralNode*>(node->initializer.get())) {
                isSimpleLiteral = true;
            }
        }
        
        if (isSimpleLiteral) {
            // Simple literal - can initialize at global scope
            globalVars << cType << " " << node->name;
            node->initializer->accept(this);
            globalVars << " = " << lastExprResult << ";\n";
        } else {
            // Complex initializer - declare global, initialize in main
            globalVars << cType << " " << node->name << ";\n";
            
            if (node->initializer) {
                // Use default 1 indent for mainCode body initialization block
                mainCode << "    " << node->name;
                node->initializer->accept(this);
                mainCode << " = " << lastExprResult << ";\n";
            }
        }
    }
}

/**
 * Visit Array Declaration
 */
void CodeGenerator::visit(ArrayDeclNode* node) {
    std::string cType = getCType(node->type);
    
    (*currentStream) << getIndent() << cType << " " << node->name 
           << "[" << node->size << "];\n";
}

/**
 * Visit Function Declaration
 */
void CodeGenerator::visit(FunctionNode* node) {
    std::string returnType = getCType(node->returnType);
    
    functionDefs << returnType << " " << node->name << "(";
    
    // Parameters
    for (size_t i = 0; i < node->params.size(); i++) {
        if (i > 0) functionDefs << ", ";
        functionDefs << getCType(node->params[i].first) << " " << node->params[i].second;
    }
    
    functionDefs << ") {\n";
    
    inFunction = true;
    inMain = false;
    currentStream = &functionDefs;
    indentLevel = 1;
    
    // Function body
    for (auto& stmt : node->statements) {
        stmt->accept(this);
    }
    
    indentLevel = 0;
    functionDefs << "}\n\n";
    inFunction = false;
    currentStream = &globalVars;
}

/**
 * Visit Assignment Node
 */
void CodeGenerator::visit(AssignmentNode* node) {
    (*currentStream) << getIndent() << node->target;
    
    if (node->index) {
        (*currentStream) << "[";
        node->index->accept(this);
        (*currentStream) << lastExprResult << "]";
    }
    
    (*currentStream) << " = ";
    node->value->accept(this);
    (*currentStream) << lastExprResult << ";\n";
}

/**
 * Visit If Statement
 */
void CodeGenerator::visit(IfNode* node) {
    (*currentStream) << getIndent() << "if (";
    node->condition->accept(this);
    (*currentStream) << lastExprResult << ") {\n";
    
    indent();
    for (auto& stmt : node->thenBranch) {
        stmt->accept(this);
    }
    dedent();
    
    if (!node->elseBranch.empty()) {
        (*currentStream) << getIndent() << "} else {\n";
        indent();
        for (auto& stmt : node->elseBranch) {
            stmt->accept(this);
        }
        dedent();
    }
    
    (*currentStream) << getIndent() << "}\n";
}

/**
 * Visit While Statement
 */
void CodeGenerator::visit(WhileNode* node) {
    (*currentStream) << getIndent() << "while (";
    node->condition->accept(this);
    (*currentStream) << lastExprResult << ") {\n";
    
    indent();
    for (auto& stmt : node->body) {
        stmt->accept(this);
    }
    dedent();
    
    (*currentStream) << getIndent() << "}\n";
}

/**
 * Visit Return Statement
 */
void CodeGenerator::visit(ReturnNode* node) {
    (*currentStream) << getIndent() << "return";
    
    if (node->value) {
        (*currentStream) << " ";
        node->value->accept(this);
        (*currentStream) << lastExprResult;
    }
    
    (*currentStream) << ";\n";
}

/**
 * Visit Write Statement
 */
/**
 * Visit Write Statement
 */
void CodeGenerator::visit(WriteNode* node) {
    (*currentStream) << getIndent();
    
    // Check if it's a literal
    if (auto literal = dynamic_cast<LiteralNode*>(node->expression.get())) {
        // For string literals, just print them directly with newline
        if (node->expression->type == "string") {
            // literal->value contains the actual string value
            (*currentStream) << "printf(\"" << literal->value << "\\n\");\n";
        } else if (node->expression->type == "int") {
            (*currentStream) << "printf(\"%d\\n\", " << literal->value << ");\n";
        } else if (node->expression->type == "float") {
            (*currentStream) << "printf(\"%.6f\\n\", " << literal->value << ");\n";
        } else if (node->expression->type == "bool") {
            (*currentStream) << "printf(\"%s\\n\", " << literal->value << " ? \"true\" : \"false\");\n";
        }
    } else {
        // For non-literal expressions, evaluate first
        (*currentStream) << "printf(";
        
        if (node->expression->type == "string") {
            (*currentStream) << "\"%s\\n\", ";
        } else if (node->expression->type == "float") {
            (*currentStream) << "\"%.6f\\n\", ";
        } else if (node->expression->type == "bool") {
            (*currentStream) << "\"%s\\n\", ";
        } else {
            (*currentStream) << "\"%d\\n\", ";
        }
        
        node->expression->accept(this);
        
        if (node->expression->type == "bool") {
            (*currentStream) << lastExprResult << " ? \"true\" : \"false\"";
        } else {
            (*currentStream) << lastExprResult;
        }
        (*currentStream) << ");\n";
    }
}

/**
 * Visit Read Statement
 */
void CodeGenerator::visit(ReadNode* node) {
    (*currentStream) << getIndent() << "scanf(\"%d\", &" << node->varName << ");\n";
}

/**
 * Visit Literal Node
 */
void CodeGenerator::visit(LiteralNode* node) {
    lastExprResult = node->value;
}

/**
 * Visit Variable Node
 */
void CodeGenerator::visit(VariableNode* node) {
    lastExprResult = node->name;
}

/**
 * Visit Array Access Node
 */
void CodeGenerator::visit(ArrayAccessNode* node) {
    node->index->accept(this);
    std::string indexStr = lastExprResult;
    
    lastExprResult = node->name + "[" + indexStr + "]";
}

/**
 * Visit Binary Expression Node
 */
void CodeGenerator::visit(BinaryExprNode* node) {
    node->left->accept(this);
    std::string leftStr = lastExprResult;
    
    node->right->accept(this);
    std::string rightStr = lastExprResult;
    
    // Handle operator
    std::string op = node->op;
    if (op == "and") op = "&&";
    if (op == "or") op = "||";
    
    lastExprResult = "(" + leftStr + " " + op + " " + rightStr + ")";
}

/**
 * Visit Unary Expression Node
 */
void CodeGenerator::visit(UnaryExprNode* node) {
    node->operand->accept(this);
    std::string operandStr = lastExprResult;
    
    if (node->op == "-") {
        lastExprResult = "(-" + operandStr + ")";
    } else if (node->op == "not") {
        lastExprResult = "(!(" + operandStr + "))";
    }
}

/**
 * Visit Function Call Node
 */
void CodeGenerator::visit(FunctionCallNode* node) {
    std::string callStr = node->name + "(";
    
    for (size_t i = 0; i < node->arguments.size(); i++) {
        if (i > 0) callStr += ", ";
        node->arguments[i]->accept(this);
        callStr += lastExprResult;
    }
    
    callStr += ")";
    lastExprResult = callStr;
}

// ============================================================================
// Helper Methods
// ============================================================================

void CodeGenerator::indent() {
    indentLevel++;
}

void CodeGenerator::dedent() {
    if (indentLevel > 0) indentLevel--;
}

std::string CodeGenerator::getIndent() {
    std::string indent;
    for (int i = 0; i < indentLevel; i++) {
        indent += "    ";  // 4 spaces per indent
    }
    return indent;
}

std::string CodeGenerator::getCType(const std::string& ParseXType) {
    if (ParseXType == "int") return "int";
    if (ParseXType == "float") return "float";
    if (ParseXType == "bool") return "int";  // bool as int in C
    if (ParseXType == "string") return "char*";
    if (ParseXType == "void") return "void";
    return "int";  // default
}

std::string CodeGenerator::getFormatSpecifier(const std::string& type) {
    if (type == "int") return "%d";
    if (type == "float") return "%.6f";
    if (type == "bool") return "%d";
    if (type == "string") return "%s";
    return "%d";
}
