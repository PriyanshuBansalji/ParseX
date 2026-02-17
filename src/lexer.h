#ifndef LEXER_H
#define LEXER_H

#include "token.h"
#include <vector>
#include <map>
#include <cctype>

/**
 * Lexer - Tokenizes EDULANG source code
 * 
 * The lexer reads input character by character and produces a stream of tokens.
 * It handles:
 * - Keywords and identifiers
 * - Numeric literals (integers and floats)
 * - String literals
 * - Operators and delimiters
 * - Comments (using // syntax)
 * - Line and column tracking for error reporting
 */
class Lexer {
private:
    std::string source;           // The source code being tokenized
    size_t position;              // Current position in source
    int line;                     // Current line number (1-indexed)
    int column;                   // Current column number (1-indexed)
    
    // Keyword map - maps keyword strings to their token types
    std::map<std::string, TokenType> keywordMap;

public:
    /**
     * Constructor - initializes lexer with source code
     */
    Lexer(const std::string& src);

    /**
     * Main tokenization function - returns vector of all tokens
     */
    std::vector<Token> tokenize();

private:
    // Helper functions
    
    /**
     * Peek at character at current position + offset
     * Returns '\0' if beyond end of source
     */
    char peek(int offset = 0);

    /**
     * Advance to next character
     */
    void advance();

    /**
     * Skip whitespace and comments
     */
    void skipWhitespace();
    void skipComment();

    /**
     * Get the next token
     */
    Token nextToken();

    /**
     * Tokenize keyword or identifier
     */
    Token makeKeywordOrIdentifier();

    /**
     * Tokenize numeric literal (integer or float)
     */
    Token makeNumber();

    /**
     * Tokenize string literal
     */
    Token makeString();

    /**
     * Tokenize operator or delimiter
     */
    Token makeOperator();

    /**
     * Initialize keyword map
     */
    void initializeKeywords();

    /**
     * Check if position is at end of source
     */
    bool isAtEnd();
};

#endif // LEXER_H
