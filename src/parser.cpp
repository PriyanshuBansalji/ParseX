#include "parser.h"
#include <iostream>
#include <sstream>

/**
 * Parser Constructor
 */
Parser::Parser(const std::vector<Token>& tkns)
    : tokens(tkns), current(0) {}

/**
 * Main parsing entry point
 */
std::unique_ptr<ProgramNode> Parser::parse() {
    return parseProgram();
}

/**
 * Parse: program NAME declarations statements endprogram
 */
std::unique_ptr<ProgramNode> Parser::parseProgram() {
    if (!match(TokenType::KEYWORD_PROGRAM)) {
        error("Expected 'program' keyword");
        return nullptr;
    }

    Token nameToken = consume(TokenType::IDENTIFIER, "Expected program name");
    if (nameToken.type == TokenType::ERROR) {
        return nullptr;
    }

    auto program = std::make_unique<ProgramNode>(nameToken.lexeme);

    // Parse declarations
    program->declarations = parseDeclarations();

    // Parse statements
    program->statements = parseStatements();

    if (!match(TokenType::KEYWORD_ENDPROGRAM)) {
        error("Expected 'endprogram' keyword");
        return nullptr;
    }

    return program;
}

/**
 * Parse declarations (can be variable declarations or function declarations)
 */
std::vector<std::unique_ptr<Node>> Parser::parseDeclarations() {
    std::vector<std::unique_ptr<Node>> declarations;

    while (isType() || check(TokenType::KEYWORD_FUNCTION) || 
           check(TokenType::KEYWORD_ARRAY)) {
        
        if (check(TokenType::KEYWORD_FUNCTION)) {
            auto funcDecl = parseFunctionDecl();
            if (funcDecl) {
                declarations.push_back(std::move(funcDecl));
            }
        } else if (check(TokenType::KEYWORD_ARRAY)) {
            advance(); // consume 'array'
            std::string type = parseType();
            Token name = consume(TokenType::IDENTIFIER, "Expected array name");
            
            if (name.type != TokenType::ERROR && 
                match(TokenType::LBRACKET)) {
                Token sizeToken = consume(TokenType::INTEGER, "Expected array size");
                consume(TokenType::RBRACKET, "Expected ']'");

                if (sizeToken.type != TokenType::ERROR) {
                    int size = std::stoi(sizeToken.literal);
                    declarations.push_back(std::make_unique<ArrayDeclNode>(type, name.lexeme, size));
                }
            }
        } else if (isType()) {
            auto varDecl = parseDeclaration();
            if (varDecl) {
                declarations.push_back(std::move(varDecl));
            }
        }
    }

    return declarations;
}

/**
 * Parse variable declaration: type NAME [= expression]
 */
std::unique_ptr<Node> Parser::parseDeclaration() {
    std::string type = parseType();
    Token name = consume(TokenType::IDENTIFIER, "Expected variable name");

    if (name.type == TokenType::ERROR) {
        return nullptr;
    }

    std::unique_ptr<ExprNode> initializer = nullptr;
    if (match(TokenType::ASSIGN)) {
        initializer = parseExpression();
    }

    return std::make_unique<VarDeclNode>(type, name.lexeme, std::move(initializer));
}

/**
 * Parse function declaration
 */
std::unique_ptr<FunctionNode> Parser::parseFunctionDecl() {
    if (!match(TokenType::KEYWORD_FUNCTION)) {
        error("Expected 'function' keyword");
        return nullptr;
    }

    Token nameToken = consume(TokenType::IDENTIFIER, "Expected function name");
    if (nameToken.type == TokenType::ERROR) {
        return nullptr;
    }

    if (!match(TokenType::LPAREN)) {
        error("Expected '(' after function name");
        return nullptr;
    }

    // Parse parameters
    auto params = parseParameterList();

    if (!match(TokenType::RPAREN)) {
        error("Expected ')' after parameters");
        return nullptr;
    }

    // Parse return type (optional)
    std::string returnType = "void";
    if (match(TokenType::KEYWORD_RETURNS)) {
        returnType = parseType();
    }

    auto func = std::make_unique<FunctionNode>(nameToken.lexeme, returnType);
    func->params = params;

    // Parse function body
    func->statements = parseStatements();

    if (!match(TokenType::KEYWORD_ENDFUNCTION)) {
        error("Expected 'endfunction' keyword");
        return nullptr;
    }

    return func;
}

/**
 * Parse parameter list for functions
 */
std::vector<std::pair<std::string, std::string>> Parser::parseParameterList() {
    std::vector<std::pair<std::string, std::string>> params;

    if (!check(TokenType::RPAREN)) {
        do {
            if (isType()) {
                std::string type = parseType();
                Token name = consume(TokenType::IDENTIFIER, "Expected parameter name");
                
                if (name.type != TokenType::ERROR) {
                    params.push_back({type, name.lexeme});
                }
            } else {
                error("Expected type in parameter list");
                break;
            }
        } while (match(TokenType::COMMA));
    }

    return params;
}

/**
 * Parse statements
 */
std::vector<std::unique_ptr<Node>> Parser::parseStatements() {
    std::vector<std::unique_ptr<Node>> statements;

    // Continue parsing statements until we hit a statement-terminating keyword
    while (!check(TokenType::KEYWORD_ENDPROGRAM) &&
           !check(TokenType::KEYWORD_ENDFUNCTION) &&
           !check(TokenType::KEYWORD_ENDIF) &&
           !check(TokenType::KEYWORD_ENDWHILE) &&
           !check(TokenType::KEYWORD_ELSE) &&
           !isAtEnd()) {
        
        auto stmt = parseStatement();
        if (stmt) {
            statements.push_back(std::move(stmt));
        }
    }

    return statements;
}

/**
 * Parse a single statement
 */
std::unique_ptr<Node> Parser::parseStatement() {
    // Type declaration
    if (isType()) {
        return parseDeclaration();
    }

    // Array declaration
    if (check(TokenType::KEYWORD_ARRAY)) {
        advance(); // consume 'array'
        std::string type = parseType();
        Token name = consume(TokenType::IDENTIFIER, "Expected array name");
        
        if (name.type != TokenType::ERROR && match(TokenType::LBRACKET)) {
            Token sizeToken = consume(TokenType::INTEGER, "Expected array size");
            consume(TokenType::RBRACKET, "Expected ']'");

            if (sizeToken.type != TokenType::ERROR) {
                int size = std::stoi(sizeToken.literal);
                return std::make_unique<ArrayDeclNode>(type, name.lexeme, size);
            }
        }
        return nullptr;
    }

    // Control flow statements
    if (check(TokenType::KEYWORD_IF)) {
        return parseIfStatement();
    }

    if (check(TokenType::KEYWORD_WHILE)) {
        return parseWhileStatement();
    }

    if (check(TokenType::KEYWORD_RETURN)) {
        return parseReturnStatement();
    }

    if (check(TokenType::KEYWORD_WRITE)) {
        return parseWriteStatement();
    }

    if (check(TokenType::KEYWORD_READ)) {
        return parseReadStatement();
    }

    // Assignment or function call statement
    if (check(TokenType::IDENTIFIER)) {
        // Lookahead to determine if it's an assignment or function call
        Token saved = peek();
        advance(); // consume identifier

        if (check(TokenType::ASSIGN) || check(TokenType::LBRACKET)) {
            // Assignment
            current--; // backtrack
            return parseAssignment();
        } else {
            // Function call statement (ignore return value)
            current--; // backtrack
            auto expr = parseExpression();
            return expr; // Just treat as expression statement
        }
    }

    error("Unexpected token in statement");
    advance();
    return nullptr;
}

/**
 * Parse if statement
 */
std::unique_ptr<IfNode> Parser::parseIfStatement() {
    if (!match(TokenType::KEYWORD_IF)) {
        error("Expected 'if' keyword");
        return nullptr;
    }

    auto condition = parseExpression();
    if (!match(TokenType::KEYWORD_THEN)) {
        error("Expected 'then' keyword");
        return nullptr;
    }

    auto ifNode = std::make_unique<IfNode>(std::move(condition));
    ifNode->thenBranch = parseStatements();

    if (match(TokenType::KEYWORD_ELSE)) {
        ifNode->elseBranch = parseStatements();
    }

    if (!match(TokenType::KEYWORD_ENDIF)) {
        error("Expected 'endif' keyword");
        return nullptr;
    }

    return ifNode;
}

/**
 * Parse while statement
 */
std::unique_ptr<WhileNode> Parser::parseWhileStatement() {
    if (!match(TokenType::KEYWORD_WHILE)) {
        error("Expected 'while' keyword");
        return nullptr;
    }

    auto condition = parseExpression();
    if (!match(TokenType::KEYWORD_DO)) {
        error("Expected 'do' keyword");
        return nullptr;
    }

    auto whileNode = std::make_unique<WhileNode>(std::move(condition));
    whileNode->body = parseStatements();

    if (!match(TokenType::KEYWORD_ENDWHILE)) {
        error("Expected 'endwhile' keyword");
        return nullptr;
    }

    return whileNode;
}

/**
 * Parse return statement
 */
std::unique_ptr<ReturnNode> Parser::parseReturnStatement() {
    if (!match(TokenType::KEYWORD_RETURN)) {
        error("Expected 'return' keyword");
        return nullptr;
    }

    std::unique_ptr<ExprNode> returnValue = nullptr;

    // Return value is optional (for void functions)
    if (!check(TokenType::KEYWORD_ENDIF) &&
        !check(TokenType::KEYWORD_ENDWHILE) &&
        !check(TokenType::KEYWORD_ENDFUNCTION) &&
        !check(TokenType::KEYWORD_ENDPROGRAM) &&
        !check(TokenType::KEYWORD_ELSE) &&
        !check(TokenType::KEYWORD_IF) &&
        !check(TokenType::KEYWORD_WHILE) &&
        !check(TokenType::KEYWORD_RETURN) &&
        !isAtEnd()) {
        returnValue = parseExpression();
    }

    return std::make_unique<ReturnNode>(std::move(returnValue));
}

/**
 * Parse write statement
 */
std::unique_ptr<WriteNode> Parser::parseWriteStatement() {
    if (!match(TokenType::KEYWORD_WRITE)) {
        error("Expected 'write' keyword");
        return nullptr;
    }

    auto expr = parseExpression();
    return std::make_unique<WriteNode>(std::move(expr));
}

/**
 * Parse read statement
 */
std::unique_ptr<ReadNode> Parser::parseReadStatement() {
    if (!match(TokenType::KEYWORD_READ)) {
        error("Expected 'read' keyword");
        return nullptr;
    }

    Token varName = consume(TokenType::IDENTIFIER, "Expected variable name");
    if (varName.type == TokenType::ERROR) {
        return nullptr;
    }

    return std::make_unique<ReadNode>(varName.lexeme);
}

/**
 * Parse assignment statement
 */
std::unique_ptr<AssignmentNode> Parser::parseAssignment() {
    Token target = consume(TokenType::IDENTIFIER, "Expected identifier");
    if (target.type == TokenType::ERROR) {
        return nullptr;
    }

    std::unique_ptr<ExprNode> index = nullptr;
    if (match(TokenType::LBRACKET)) {
        index = parseExpression();
        if (!match(TokenType::RBRACKET)) {
            error("Expected ']' after array index");
            return nullptr;
        }
    }

    if (!match(TokenType::ASSIGN)) {
        error("Expected '=' in assignment");
        return nullptr;
    }

    auto value = parseExpression();
    return std::make_unique<AssignmentNode>(target.lexeme, std::move(index), std::move(value));
}

/**
 * Expression parsing with operator precedence
 * Precedence (highest to lowest):
 * 1. Primary (literals, variables, parentheses)
 * 2. Unary (-, not)
 * 3. Factor (*, /, %)
 * 4. Term (+, -)
 * 5. Comparison (<, >, <=, >=)
 * 6. Equality (==, !=)
 * 7. Logical AND
 * 8. Logical OR
 */

std::unique_ptr<ExprNode> Parser::parseExpression() {
    return parseLogicalOr();
}

std::unique_ptr<ExprNode> Parser::parseLogicalOr() {
    auto expr = parseLogicalAnd();

    while (check(TokenType::KEYWORD_OR)) {
        Token op = advance();
        auto right = parseLogicalAnd();
        expr = std::make_unique<BinaryExprNode>(std::move(expr), "or", std::move(right));
    }

    return expr;
}

std::unique_ptr<ExprNode> Parser::parseLogicalAnd() {
    auto expr = parseEquality();

    while (check(TokenType::KEYWORD_AND)) {
        Token op = advance();
        auto right = parseEquality();
        expr = std::make_unique<BinaryExprNode>(std::move(expr), "and", std::move(right));
    }

    return expr;
}

std::unique_ptr<ExprNode> Parser::parseEquality() {
    auto expr = parseComparison();

    while (check(TokenType::EQUAL) || check(TokenType::NOT_EQUAL)) {
        Token op = advance();
        auto right = parseComparison();
        expr = std::make_unique<BinaryExprNode>(std::move(expr), op.lexeme, std::move(right));
    }

    return expr;
}

std::unique_ptr<ExprNode> Parser::parseComparison() {
    auto expr = parseTerm();

    while (check(TokenType::LESS) || check(TokenType::GREATER) ||
           check(TokenType::LESS_EQUAL) || check(TokenType::GREATER_EQUAL)) {
        Token op = advance();
        auto right = parseTerm();
        expr = std::make_unique<BinaryExprNode>(std::move(expr), op.lexeme, std::move(right));
    }

    return expr;
}

std::unique_ptr<ExprNode> Parser::parseTerm() {
    auto expr = parseFactor();

    while (check(TokenType::PLUS) || check(TokenType::MINUS)) {
        Token op = advance();
        auto right = parseFactor();
        expr = std::make_unique<BinaryExprNode>(std::move(expr), op.lexeme, std::move(right));
    }

    return expr;
}

std::unique_ptr<ExprNode> Parser::parseFactor() {
    auto expr = parseUnary();

    while (check(TokenType::MULTIPLY) || check(TokenType::DIVIDE) || 
           check(TokenType::MODULO)) {
        Token op = advance();
        auto right = parseUnary();
        expr = std::make_unique<BinaryExprNode>(std::move(expr), op.lexeme, std::move(right));
    }

    return expr;
}

std::unique_ptr<ExprNode> Parser::parseUnary() {
    if (check(TokenType::MINUS) || check(TokenType::KEYWORD_NOT)) {
        Token op = advance();
        auto expr = parseUnary();
        return std::make_unique<UnaryExprNode>(op.lexeme, std::move(expr));
    }

    return parsePrimary();
}

std::unique_ptr<ExprNode> Parser::parsePrimary() {
    // Literals
    if (check(TokenType::INTEGER)) {
        Token token = advance();
        auto literal = std::make_unique<LiteralNode>(token.literal);
        literal->type = "int";
        return literal;
    }

    if (check(TokenType::FLOATING)) {
        Token token = advance();
        auto literal = std::make_unique<LiteralNode>(token.literal);
        literal->type = "float";
        return literal;
    }

    if (check(TokenType::STRING)) {
        Token token = advance();
        auto literal = std::make_unique<LiteralNode>(token.literal);
        literal->type = "string";
        return literal;
    }

    if (check(TokenType::KEYWORD_TRUE) || check(TokenType::KEYWORD_FALSE)) {
        Token token = advance();
        auto literal = std::make_unique<LiteralNode>(token.literal);
        literal->type = "bool";
        return literal;
    }

    // Parenthesized expression
    if (match(TokenType::LPAREN)) {
        auto expr = parseExpression();
        if (!match(TokenType::RPAREN)) {
            error("Expected ')' after expression");
            return nullptr;
        }
        return expr;
    }

    // Variable, array access, or function call
    if (check(TokenType::IDENTIFIER)) {
        Token name = advance();
        
        // Array access
        if (check(TokenType::LBRACKET)) {
            advance(); // consume '['
            auto index = parseExpression();
            if (!match(TokenType::RBRACKET)) {
                error("Expected ']' after array index");
                return nullptr;
            }
            return std::make_unique<ArrayAccessNode>(name.lexeme, std::move(index));
        }
        
        // Function call
        if (check(TokenType::LPAREN)) {
            advance(); // consume '('
            auto funcCall = std::make_unique<FunctionCallNode>(name.lexeme);
            
            if (!check(TokenType::RPAREN)) {
                do {
                    funcCall->arguments.push_back(parseExpression());
                } while (match(TokenType::COMMA));
            }
            
            if (!match(TokenType::RPAREN)) {
                error("Expected ')' after function arguments");
                return nullptr;
            }
            
            return funcCall;
        }
        
        // Simple variable
        return std::make_unique<VariableNode>(name.lexeme);
    }

    error("Unexpected token in expression");
    return nullptr;
}

// ============================================================================
// Helper methods
// ============================================================================

Token Parser::peek() {
    if (isAtEnd()) {
        return Token();
    }
    return tokens[current];
}

Token Parser::peekNext() {
    if (current + 1 >= tokens.size()) {
        return Token();
    }
    return tokens[current + 1];
}

Token Parser::advance() {
    if (!isAtEnd()) {
        current++;
    }
    return tokens[current - 1];
}

bool Parser::check(TokenType type) {
    if (isAtEnd()) return false;
    return peek().type == type;
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

bool Parser::matchAny(std::initializer_list<TokenType> types) {
    for (TokenType type : types) {
        if (check(type)) {
            advance();
            return true;
        }
    }
    return false;
}

Token Parser::consume(TokenType type, const std::string& message) {
    if (check(type)) {
        return advance();
    }
    error(message);
    return Token(TokenType::ERROR, "", peek().line, peek().column);
}

void Parser::error(const std::string& message) {
    std::stringstream ss;
    ss << "Parse error at line " << peek().line << ", column " << peek().column 
       << ": " << message;
    errors.push_back(ss.str());
    std::cerr << ss.str() << std::endl;
}

bool Parser::isAtEnd() {
    return current >= tokens.size() || tokens[current].type == TokenType::EOF_TOKEN;
}

bool Parser::isType() {
    return check(TokenType::KEYWORD_INT) ||
           check(TokenType::KEYWORD_FLOAT) ||
           check(TokenType::KEYWORD_BOOL) ||
           check(TokenType::KEYWORD_STRING);
}

std::string Parser::parseType() {
    if (match(TokenType::KEYWORD_INT)) return "int";
    if (match(TokenType::KEYWORD_FLOAT)) return "float";
    if (match(TokenType::KEYWORD_BOOL)) return "bool";
    if (match(TokenType::KEYWORD_STRING)) return "string";
    error("Expected type name");
    return "";
}
