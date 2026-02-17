# Edulang Compiler Makefile

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
SRCDIR = src
OBJDIR = build
BINDIR = build
TARGET = $(BINDIR)/edulang

# Source files
SOURCES = $(SRCDIR)/main.cpp \
          $(SRCDIR)/lexer.cpp \
          $(SRCDIR)/parser.cpp \
          $(SRCDIR)/ast.cpp \
          $(SRCDIR)/symbol_table.cpp \
          $(SRCDIR)/semantic_analyzer.cpp \
          $(SRCDIR)/code_generator.cpp

# Object files
OBJECTS = $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SOURCES))

# Default target
all: $(TARGET)

# Link executable
$(TARGET): $(OBJECTS) | $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "Build successful! Compiler at $(TARGET)"

# Compile source files
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Create directories
$(OBJDIR) $(BINDIR):
	mkdir -p $@

# Clean build artifacts
clean:
	rm -rf $(OBJDIR)/* $(BINDIR)/*
	@echo "Cleaned build artifacts"

# Rebuild
rebuild: clean all

# Run example programs
example-hello: $(TARGET)
	@echo "Compiling hello_world.edu..."
	$(TARGET) examples/hello_world.edu -o examples/generated/hello_world.c -v
	@echo ""
	@echo "Generated C code:"
	@cat examples/generated/hello_world.c

example-fibonacci: $(TARGET)
	@echo "Compiling fibonacci.edu..."
	$(TARGET) examples/fibonacci.edu -o examples/generated/fibonacci.c -v

# Help
help:
	@echo "Edulang Compiler - Make Targets"
	@echo ""
	@echo "  all              - Build the compiler (default)"
	@echo "  clean            - Remove build artifacts"
	@echo "  rebuild          - Clean and build"
	@echo "  example-hello    - Compile hello world example"
	@echo "  example-fibonacci - Compile fibonacci example"
	@echo "  help             - Show this help message"

.PHONY: all clean rebuild help example-hello example-fibonacci
