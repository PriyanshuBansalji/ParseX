#include "lexer.h"
#include <iostream>
#include <cctype>

/**
 * Lexer Constructor
 */
Lexer::Lexer(const std::string& src) 
    : source(src), position(0), line(1), column(1) {
    initializeKeywords();
}

/**
 * Initialize the keyword map
 */
void Lexer::initializeKeywords() {
    keywordMap["program"] = TokenType::KEYWORD_PROGRAM;
    keywordMap["endprogram"] = TokenType::KEYWORD_ENDPROGRAM;
    keywordMap["int"] = TokenType::KEYWORD_INT;
    keywordMap["float"] = TokenType::KEYWORD_FLOAT;
    keywordMap["bool"] = TokenType::KEYWORD_BOOL;
    keywordMap["string"] = TokenType::KEYWORD_STRING;
    keywordMap["array"] = TokenType::KEYWORD_ARRAY;
    keywordMap["function"] = TokenType::KEYWORD_FUNCTION;
    keywordMap["endfunction"] = TokenType::KEYWORD_ENDFUNCTION;
    keywordMap["return"] = TokenType::KEYWORD_RETURN;
    keywordMap["if"] = TokenType::KEYWORD_IF;
    keywordMap["then"] = TokenType::KEYWORD_THEN;
    keywordMap["else"] = TokenType::KEYWORD_ELSE;
    keywordMap["endif"] = TokenType::KEYWORD_ENDIF;
    keywordMap["while"] = TokenType::KEYWORD_WHILE;
    keywordMap["do"] = TokenType::KEYWORD_DO;
    keywordMap["endwhile"] = TokenType::KEYWORD_ENDWHILE;
    keywordMap["true"] = TokenType::KEYWORD_TRUE;
    keywordMap["false"] = TokenType::KEYWORD_FALSE;
    keywordMap["write"] = TokenType::KEYWORD_WRITE;
    keywordMap["read"] = TokenType::KEYWORD_READ;
    keywordMap["and"] = TokenType::KEYWORD_AND;
    keywordMap["or"] = TokenType::KEYWORD_OR;
    keywordMap["not"] = TokenType::KEYWORD_NOT;
    keywordMap["returns"] = TokenType::KEYWORD_RETURNS;
}

/**
 * Main tokenization function
 */
std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (!isAtEnd()) {
        skipWhitespace();
        
        if (isAtEnd()) {
            break;
        }

        Token token = nextToken();
        if (token.type != TokenType::ERROR) {
            tokens.push_back(token);
        }
    }

    // Add EOF token
    tokens.push_back(Token(TokenType::EOF_TOKEN, "", line, column));
    return tokens;
}

/**
 * Peek at character at current position + offset
 */
char Lexer::peek(int offset) {
    size_t pos = position + offset;
    if (pos >= source.length()) {
        return '\0';
    }
    return source[pos];
}

/**
 * Advance to next character, tracking line and column
 */
void Lexer::advance() {
    if (position < source.length()) {
        if (source[position] == '\n') {
            line++;
            column = 1;
        } else {
            column++;
        }
        position++;
    }
}

/**
 * Skip whitespace and comments
 */
void Lexer::skipWhitespace() {
    while (!isAtEnd()) {
        char c = peek();
        
        // Skip whitespace
        if (std::isspace(c)) {
            advance();
            continue;
        }
        
        // Skip comments (// to end of line)
        if (c == '/' && peek(1) == '/') {
            while (!isAtEnd() && peek() != '\n') {
                advance();
            }
            if (!isAtEnd()) {
                advance(); // Skip the newline
            }
            continue;
        }
        
        break;
    }
}

/**
 * Get next token
 */
Token Lexer::nextToken() {
    char c = peek();

    // Identifiers and keywords
    if (std::isalpha(c) || c == '_') {
        return makeKeywordOrIdentifier();
    }

    // Numbers
    if (std::isdigit(c)) {
        return makeNumber();
    }

    // Strings
    if (c == '"') {
        return makeString();
    }

    // Operators and delimiters
    if (c == '+' || c == '-' || c == '*' || c == '/' || c == '%' ||
        c == '=' || c == '!' || c == '<' || c == '>' ||
        c == '(' || c == ')' || c == '[' || c == ']' ||
        c == '{' || c == '}' || c == ',') {
        return makeOperator();
    }

    // Unknown character
    int startLine = line;
    int startCol = column;
    std::string badChar(1, c);
    advance();
    
    std::cerr << "Error: Invalid character '" << badChar 
              << "' at line " << startLine << ", column " << startCol << std::endl;
    
    return Token(TokenType::ERROR, badChar, startLine, startCol);
}

/**
 * Tokenize keyword or identifier
 */
Token Lexer::makeKeywordOrIdentifier() {
    int startLine = line;
    int startCol = column;
    
    std::string text;
    while (!isAtEnd() && (std::isalnum(peek()) || peek() == '_')) {
        text += peek();
        advance();
    }

    // Check if it's a keyword
    if (keywordMap.find(text) != keywordMap.end()) {
        TokenType keywordType = keywordMap[text];
        
        // For boolean keywords, store the literal value
        if (keywordType == TokenType::KEYWORD_TRUE) {
            return Token(TokenType::KEYWORD_TRUE, text, startLine, startCol, "true");
        } else if (keywordType == TokenType::KEYWORD_FALSE) {
            return Token(TokenType::KEYWORD_FALSE, text, startLine, startCol, "false");
        }
        
        return Token(keywordType, text, startLine, startCol);
    }

    // Otherwise it's an identifier
    return Token(TokenType::IDENTIFIER, text, startLine, startCol);
}

/**
 * Tokenize numeric literal
 */
Token Lexer::makeNumber() {
    int startLine = line;
    int startCol = column;
    
    std::string number;
    bool isFloat = false;

    // Read integer part
    while (!isAtEnd() && std::isdigit(peek())) {
        number += peek();
        advance();
    }

    // Check for decimal point
    if (!isAtEnd() && peek() == '.' && std::isdigit(peek(1))) {
        isFloat = true;
        number += peek();
        advance();
        
        while (!isAtEnd() && std::isdigit(peek())) {
            number += peek();
            advance();
        }
    }

    // Check for exponent notation (e.g., 1e-5)
    if (!isAtEnd() && (peek() == 'e' || peek() == 'E')) {
        isFloat = true;
        number += peek();
        advance();
        
        if (!isAtEnd() && (peek() == '+' || peek() == '-')) {
            number += peek();
            advance();
        }
        
        while (!isAtEnd() && std::isdigit(peek())) {
            number += peek();
            advance();
        }
    }

    TokenType type = isFloat ? TokenType::FLOATING : TokenType::INTEGER;
    return Token(type, number, startLine, startCol, number);
}

/**
 * Tokenize string literal
 */
Token Lexer::makeString() {
    int startLine = line;
    int startCol = column;
    
    std::string str;
    advance(); // Skip opening quote

    while (!isAtEnd() && peek() != '"') {
        if (peek() == '\\' && peek(1) == '"') {
            // Handle escaped quote
            str += '"';
            advance();
            advance();
        } else if (peek() == '\\' && peek(1) == 'n') {
            // Handle newline escape
            str += '\n';
            advance();
            advance();
        } else if (peek() == '\\' && peek(1) == 't') {
            // Handle tab escape
            str += '\t';
            advance();
            advance();
        } else {
            str += peek();
            advance();
        }
    }

    if (isAtEnd()) {
        std::cerr << "Error: Unterminated string at line " << startLine 
                  << ", column " << startCol << std::endl;
        return Token(TokenType::ERROR, "\"" + str, startLine, startCol);
    }

    advance(); // Skip closing quote
    return Token(TokenType::STRING, "\"" + str + "\"", startLine, startCol, str);
}

/**
 * Tokenize operator or delimiter
 */
Token Lexer::makeOperator() {
    int startLine = line;
    int startCol = column;
    
    char c = peek();
    advance();

    // Two-character operators
    if (c == '=' && peek() == '=') {
        advance();
        return Token(TokenType::EQUAL, "==", startLine, startCol);
    } else if (c == '!' && peek() == '=') {
        advance();
        return Token(TokenType::NOT_EQUAL, "!=", startLine, startCol);
    } else if (c == '<' && peek() == '=') {
        advance();
        return Token(TokenType::LESS_EQUAL, "<=", startLine, startCol);
    } else if (c == '>' && peek() == '=') {
        advance();
        return Token(TokenType::GREATER_EQUAL, ">=", startLine, startCol);
    }

    // Single-character operators
    switch (c) {
        case '+': return Token(TokenType::PLUS, "+", startLine, startCol);
        case '-': return Token(TokenType::MINUS, "-", startLine, startCol);
        case '*': return Token(TokenType::MULTIPLY, "*", startLine, startCol);
        case '/': return Token(TokenType::DIVIDE, "/", startLine, startCol);
        case '%': return Token(TokenType::MODULO, "%", startLine, startCol);
        case '=': return Token(TokenType::ASSIGN, "=", startLine, startCol);
        case '<': return Token(TokenType::LESS, "<", startLine, startCol);
        case '>': return Token(TokenType::GREATER, ">", startLine, startCol);
        case '(': return Token(TokenType::LPAREN, "(", startLine, startCol);
        case ')': return Token(TokenType::RPAREN, ")", startLine, startCol);
        case '[': return Token(TokenType::LBRACKET, "[", startLine, startCol);
        case ']': return Token(TokenType::RBRACKET, "]", startLine, startCol);
        case '{': return Token(TokenType::LBRACE, "{", startLine, startCol);
        case '}': return Token(TokenType::RBRACE, "}", startLine, startCol);
        case ',': return Token(TokenType::COMMA, ",", startLine, startCol);
        default:
            std::cerr << "Error: Unknown operator '" << c << "' at line " 
                      << startLine << ", column " << startCol << std::endl;
            return Token(TokenType::ERROR, std::string(1, c), startLine, startCol);
    }
}

/**
 * Check if at end of source
 */
bool Lexer::isAtEnd() {
    return position >= source.length();
}
