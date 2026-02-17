#include "symbol_table.h"
#include <iostream>

/**
 * SymbolTable Constructor
 */
SymbolTable::SymbolTable() : currentScope(0) {
    // Create global scope
    scopes.push_back(Scope());
}

/**
 * Add symbol to current scope
 */
void SymbolTable::addSymbol(const Symbol& sym) {
    if (isDeclaredInCurrentScope(sym.name)) {
        std::cerr << "Error: Symbol '" << sym.name << "' already declared in current scope" << std::endl;
        return;
    }
    
    scopes[currentScope].symbols[sym.name] = sym;
}

/**
 * Look up symbol (searches from current scope outward)
 */
Symbol* SymbolTable::lookup(const std::string& name) {
    // Search from current scope to global scope
    for (int i = currentScope; i >= 0; i--) {
        auto it = scopes[i].symbols.find(name);
        if (it != scopes[i].symbols.end()) {
            return &it->second;
        }
    }
    return nullptr;
}

/**
 * Check if symbol is declared in current scope only
 */
bool SymbolTable::isDeclaredInCurrentScope(const std::string& name) {
    return scopes[currentScope].symbols.find(name) != scopes[currentScope].symbols.end();
}

/**
 * Check if symbol is declared in any scope
 */
bool SymbolTable::isDeclared(const std::string& name) {
    return lookup(name) != nullptr;
}

/**
 * Enter new scope (push new scope onto stack)
 */
void SymbolTable::enterScope() {
    scopes.push_back(Scope());
    currentScope++;
}

/**
 * Exit current scope (pop scope from stack)
 */
void SymbolTable::exitScope() {
    if (currentScope > 0) {
        scopes.pop_back();
        currentScope--;
    }
}
