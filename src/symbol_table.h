#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <string>
#include <vector>
#include <map>

/**
 * Symbol - represents a declared entity (variable, function, etc.)
 */
struct Symbol {
    std::string name;
    std::string type;          // "int", "float", "bool", "string"
    bool isArray;
    int arraySize;
    bool isInitialized;
    bool isFunction;
    std::vector<std::string> paramTypes;
    std::string returnType;
    int scope;                 // For debugging/tracking
};

/**
 * SymbolTable - manages variable and function declarations
 * Uses a stack of scopes for handling function-local variables
 */
class SymbolTable {
private:
    struct Scope {
        std::map<std::string, Symbol> symbols;
    };

    std::vector<Scope> scopes;
    int currentScope;

public:
    SymbolTable();

    /**
     * Add a new symbol to current scope
     */
    void addSymbol(const Symbol& sym);

    /**
     * Look up a symbol by name (searches from current scope outward)
     */
    Symbol* lookup(const std::string& name);

    /**
     * Check if a symbol is declared in current scope
     */
    bool isDeclaredInCurrentScope(const std::string& name);

    /**
     * Check if a symbol is declared anywhere (current or outer scopes)
     */
    bool isDeclared(const std::string& name);

    /**
     * Enter a new scope (for function bodies)
     */
    void enterScope();

    /**
     * Exit current scope
     */
    void exitScope();

    /**
     * Get current scope depth
     */
    int getScopeDepth() const { return scopes.size(); }
};

#endif // SYMBOL_TABLE_H
