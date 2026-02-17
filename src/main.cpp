#include "lexer.h"
#include "parser.h"
#include "semantic_analyzer.h"
#include "code_generator.h"
#include <iostream>
#include <fstream>
#include <sstream>

/**
 * Read file contents
 */
std::string readFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file '" << filename << "'" << std::endl;
        return "";
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

/**
 * Write file contents
 */
bool writeFile(const std::string& filename, const std::string& content) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot create file '" << filename << "'" << std::endl;
        return false;
    }
    
    file << content;
    return true;
}

/**
 * Print usage information
 */
void printUsage(const char* programName) {
    std::cout << "EDULANG Compiler\n\n";
    std::cout << "Usage: " << programName << " <input.edu> [-o output.c]\n\n";
    std::cout << "Options:\n";
    std::cout << "  -o FILE   Output C file (default: a.c)\n";
    std::cout << "  -v        Verbose output\n";
    std::cout << "  -h        Show this help\n";
}

/**
 * Main compiler function
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    std::string inputFile = argv[1];
    std::string outputFile = "a.c";
    bool verbose = false;

    // Parse command line arguments
    for (int i = 2; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "-o" && i + 1 < argc) {
            outputFile = argv[++i];
        } else if (arg == "-v") {
            verbose = true;
        } else if (arg == "-h") {
            printUsage(argv[0]);
            return 0;
        }
    }

    // Phase 1: Read source file
    if (verbose) std::cout << "[1/5] Reading source file..." << std::endl;
    std::string source = readFile(inputFile);
    if (source.empty()) {
        return 1;
    }

    // Phase 2: Lexical Analysis (Tokenization)
    if (verbose) std::cout << "[2/5] Lexical analysis..." << std::endl;
    Lexer lexer(source);
    auto tokens = lexer.tokenize();
    
    if (verbose) {
        std::cout << "  Generated " << tokens.size() << " tokens\n";
        for (const auto& token : tokens) {
            if (token.type != TokenType::EOF_TOKEN) {
                token.print();
            }
        }
    }

    // Phase 3: Parsing (Syntax Analysis)
    if (verbose) std::cout << "[3/5] Parsing..." << std::endl;
    Parser parser(tokens);
    auto ast = parser.parse();
    
    if (verbose) {
        std::cout << "  Parser returned: " << (ast ? "valid AST" : "nullptr") << "\n";
        std::cout << "  Parser errors: " << parser.getErrors().size() << "\n";
        for (const auto& err : parser.getErrors()) {
            std::cout << "    " << err << "\n";
        }
    } else {
        // Always print errors even in non-verbose mode
        if (parser.hadError()) {
            for (const auto& err : parser.getErrors()) {
                std::cout << "Parse error: " << err << "\n";
            }
        }
    }
    
    if (parser.hadError()) {
        std::cerr << "Parse errors encountered. Compilation failed.\n";
        return 1;
    }
    
    if (!ast) {
        std::cerr << "Failed to parse program.\n";
        return 1;
    }
    
    if (verbose) std::cout << "  AST generated successfully\n";

    // Phase 4: Semantic Analysis
    if (verbose) std::cout << "[4/5] Semantic analysis..." << std::endl;
    SemanticAnalyzer semanticAnalyzer;
    bool semanticOK = semanticAnalyzer.analyze(ast.get());
    
    if (!semanticOK) {
        std::cerr << "Semantic errors encountered. Compilation failed.\n";
        return 1;
    }
    
    if (verbose) std::cout << "  Semantic analysis successful\n";

    // Phase 5: Code Generation
    if (verbose) std::cout << "[5/5] Code generation..." << std::endl;
    CodeGenerator codegen;
    std::string cCode = codegen.generate(ast.get());
    
    if (verbose) {
        std::cout << "  Generated C code:\n";
        std::cout << "------- BEGIN C CODE -------\n";
        std::cout << cCode << "\n";
        std::cout << "------- END C CODE -------\n";
    }

    // Write output file
    if (verbose) std::cout << "Writing output file..." << std::endl;
    if (!writeFile(outputFile, cCode)) {
        return 1;
    }
    
    std::cout << "Compilation successful!\n";
    std::cout << "Generated C code: " << outputFile << "\n";
    std::cout << "\nTo compile the generated C code:\n";
    std::cout << "  gcc -o " << outputFile.substr(0, outputFile.find('.')) 
              << " " << outputFile << " -lm\n";

    return 0;
}
