#ifndef TOKEN_H
#define TOKEN_H

#include <string>
#include <iostream>

/**
 * TokenType enumeration - represents all possible token types in EDULANG
 */
enum class TokenType {
    // Keywords
    KEYWORD_PROGRAM,
    KEYWORD_ENDPROGRAM,
    KEYWORD_INT,
    KEYWORD_FLOAT,
    KEYWORD_BOOL,
    KEYWORD_STRING,
    KEYWORD_ARRAY,
    KEYWORD_FUNCTION,
    KEYWORD_ENDFUNCTION,
    KEYWORD_RETURN,
    KEYWORD_IF,
    KEYWORD_THEN,
    KEYWORD_ELSE,
    KEYWORD_ENDIF,
    KEYWORD_WHILE,
    KEYWORD_DO,
    KEYWORD_ENDWHILE,
    KEYWORD_TRUE,
    KEYWORD_FALSE,
    KEYWORD_WRITE,
    KEYWORD_READ,
    KEYWORD_AND,
    KEYWORD_OR,
    KEYWORD_NOT,
    KEYWORD_RETURNS,

    // Identifiers & Literals
    IDENTIFIER,
    INTEGER,
    FLOATING,
    STRING,
    BOOLEAN,

    // Operators
    PLUS,           // +
    MINUS,          // -
    MULTIPLY,       // *
    DIVIDE,         // /
    MODULO,         // %
    EQUAL,          // ==
    NOT_EQUAL,      // !=
    LESS,           // <
    GREATER,        // >
    LESS_EQUAL,     // <=
    GREATER_EQUAL,  // >=
    ASSIGN,         // =

    // Delimiters
    LPAREN,         // (
    RPAREN,         // )
    LBRACKET,       // [
    RBRACKET,       // ]
    LBRACE,         // {
    RBRACE,         // }
    COMMA,          // ,

    // Special
    EOF_TOKEN,
    ERROR
};

/**
 * Token struct - represents a single token from the source code
 */
struct Token {
    TokenType type;
    std::string lexeme;      // The actual text from source
    int line;                // Line number (1-indexed)
    int column;              // Column number (1-indexed)
    std::string literal;     // For STRING, INTEGER, FLOATING values

    Token() : type(TokenType::ERROR), line(0), column(0) {}

    Token(TokenType t, const std::string& lex, int l, int c, const std::string& lit = "")
        : type(t), lexeme(lex), line(l), column(c), literal(lit) {}

    /**
     * Get human-readable representation of token type
     */
    static std::string typeToString(TokenType type) {
        switch (type) {
            case TokenType::KEYWORD_PROGRAM:     return "KEYWORD_PROGRAM";
            case TokenType::KEYWORD_ENDPROGRAM:  return "KEYWORD_ENDPROGRAM";
            case TokenType::KEYWORD_INT:         return "KEYWORD_INT";
            case TokenType::KEYWORD_FLOAT:       return "KEYWORD_FLOAT";
            case TokenType::KEYWORD_BOOL:        return "KEYWORD_BOOL";
            case TokenType::KEYWORD_STRING:      return "KEYWORD_STRING";
            case TokenType::KEYWORD_ARRAY:       return "KEYWORD_ARRAY";
            case TokenType::KEYWORD_FUNCTION:    return "KEYWORD_FUNCTION";
            case TokenType::KEYWORD_ENDFUNCTION: return "KEYWORD_ENDFUNCTION";
            case TokenType::KEYWORD_RETURN:      return "KEYWORD_RETURN";
            case TokenType::KEYWORD_IF:          return "KEYWORD_IF";
            case TokenType::KEYWORD_THEN:        return "KEYWORD_THEN";
            case TokenType::KEYWORD_ELSE:        return "KEYWORD_ELSE";
            case TokenType::KEYWORD_ENDIF:       return "KEYWORD_ENDIF";
            case TokenType::KEYWORD_WHILE:       return "KEYWORD_WHILE";
            case TokenType::KEYWORD_DO:          return "KEYWORD_DO";
            case TokenType::KEYWORD_ENDWHILE:    return "KEYWORD_ENDWHILE";
            case TokenType::KEYWORD_TRUE:        return "KEYWORD_TRUE";
            case TokenType::KEYWORD_FALSE:       return "KEYWORD_FALSE";
            case TokenType::KEYWORD_WRITE:       return "KEYWORD_WRITE";
            case TokenType::KEYWORD_READ:        return "KEYWORD_READ";
            case TokenType::KEYWORD_AND:         return "KEYWORD_AND";
            case TokenType::KEYWORD_OR:          return "KEYWORD_OR";
            case TokenType::KEYWORD_NOT:         return "KEYWORD_NOT";
            case TokenType::KEYWORD_RETURNS:     return "KEYWORD_RETURNS";
            case TokenType::IDENTIFIER:          return "IDENTIFIER";
            case TokenType::INTEGER:             return "INTEGER";
            case TokenType::FLOATING:            return "FLOATING";
            case TokenType::STRING:              return "STRING";
            case TokenType::BOOLEAN:             return "BOOLEAN";
            case TokenType::PLUS:                return "PLUS";
            case TokenType::MINUS:               return "MINUS";
            case TokenType::MULTIPLY:            return "MULTIPLY";
            case TokenType::DIVIDE:              return "DIVIDE";
            case TokenType::MODULO:              return "MODULO";
            case TokenType::EQUAL:               return "EQUAL";
            case TokenType::NOT_EQUAL:           return "NOT_EQUAL";
            case TokenType::LESS:                return "LESS";
            case TokenType::GREATER:             return "GREATER";
            case TokenType::LESS_EQUAL:          return "LESS_EQUAL";
            case TokenType::GREATER_EQUAL:       return "GREATER_EQUAL";
            case TokenType::ASSIGN:              return "ASSIGN";
            case TokenType::LPAREN:              return "LPAREN";
            case TokenType::RPAREN:              return "RPAREN";
            case TokenType::LBRACKET:            return "LBRACKET";
            case TokenType::RBRACKET:            return "RBRACKET";
            case TokenType::LBRACE:              return "LBRACE";
            case TokenType::RBRACE:              return "RBRACE";
            case TokenType::COMMA:               return "COMMA";
            case TokenType::EOF_TOKEN:           return "EOF_TOKEN";
            case TokenType::ERROR:               return "ERROR";
            default:                             return "UNKNOWN";
        }
    }

    // For debugging
    void print() const {
        std::cout << "Token(" << typeToString(type) << ", \"" << lexeme 
                  << "\", line=" << line << ", col=" << column;
        if (!literal.empty()) {
            std::cout << ", literal=\"" << literal << "\"";
        }
        std::cout << ")" << std::endl;
    }
};

#endif // TOKEN_H
