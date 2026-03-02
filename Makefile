# ParseX Compiler Makefile
# Beginner-friendly compiler for ParseX language

# Compiler configuration
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -O2
DEBUGFLAGS = -g -O0
SRCDIR = src
OBJDIR = build/obj
BINDIR = build
TARGET = $(BINDIR)/ParseX
EXDIR = examples/generated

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

# Example files
EXAMPLES = hello_world fibonacci loops variables check array_sum arrayji myFirst onemore

# ============================================================================
# DEFAULT TARGET
# ============================================================================

all: $(TARGET)
	@echo "✓ ParseX compiler built successfully at $(TARGET)"

# ============================================================================
# BUILD TARGETS
# ============================================================================

# Link executable
$(TARGET): $(OBJECTS) | $(BINDIR) $(EXDIR)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile source files
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Create directories
$(OBJDIR) $(BINDIR) $(EXDIR):
	mkdir -p $@

# Debug build
debug: CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic $(DEBUGFLAGS)
debug: clean $(TARGET)
	@echo "✓ Debug build complete"

# ============================================================================
# CLEANING TARGETS
# ============================================================================

clean:
	rm -f $(OBJDIR)/*.o
	@echo "✓ Object files cleaned"

distclean: clean
	rm -f $(BINDIR)/ParseX $(EXDIR)/*.c
	@echo "✓ All build artifacts removed"

# Rebuild
rebuild: clean all

# ============================================================================
# EXAMPLE COMPILATION TARGETS
# ============================================================================

examples: $(addprefix example-,$(EXAMPLES))

example-hello_world: $(TARGET)
	$(TARGET) examples/hello_world.px -o $(EXDIR)/hello_world.c -v

example-fibonacci: $(TARGET)
	$(TARGET) examples/fibonacci.px -o $(EXDIR)/fibonacci.c -v

example-loops: $(TARGET)
	$(TARGET) examples/loops.px -o $(EXDIR)/loops.c -v

example-variables: $(TARGET)
	$(TARGET) examples/variables.px -o $(EXDIR)/variables.c -v

example-check: $(TARGET)
	$(TARGET) examples/check.px -o $(EXDIR)/check.c -v

example-array_sum: $(TARGET)
	$(TARGET) examples/array_sum.px -o $(EXDIR)/array_sum.c -v

example-arrayji: $(TARGET)
	$(TARGET) examples/arrayji.px -o $(EXDIR)/arrayji.c -v

example-myFirst: $(TARGET)
	$(TARGET) examples/myFirst.px -o $(EXDIR)/myFirst.c -v

example-onemore: $(TARGET)
	$(TARGET) examples/onemore.px -o $(EXDIR)/onemore.c -v

# ============================================================================
# HELP
# ============================================================================

help:
	@echo "ParseX Compiler - Makefile Targets"
	@echo ""
	@echo "BUILD TARGETS:"
	@echo "  make all           - Build the ParseX compiler (default)"
	@echo "  make debug         - Build with debugging symbols"
	@echo "  make clean         - Remove object files"
	@echo "  make distclean     - Remove all build artifacts"
	@echo "  make rebuild       - Clean and build"
	@echo ""
	@echo "EXAMPLE TARGETS:"
	@echo "  make examples              - Compile all examples"
	@echo "  make example-hello_world   - Compile hello world example"
	@echo "  make example-fibonacci     - Compile fibonacci example"
	@echo "  make example-loops         - Compile loops example"
	@echo "  make example-variables     - Compile variables example"
	@echo "  make example-check         - Compile check example"
	@echo "  make example-array_sum     - Compile array sum example"
	@echo "  make example-arrayji       - Compile arrayji example"
	@echo "  make example-myFirst       - Compile myFirst example"
	@echo "  make example-onemore       - Compile onemore example"
	@echo ""
	@echo "UTILITY TARGETS:"
	@echo "  make help          - Show this help message"
	@echo ""

# ============================================================================
# PHONY TARGETS
# ============================================================================

.PHONY: all debug clean distclean rebuild examples help \
        example-hello_world example-fibonacci example-loops \
        example-variables example-check example-array_sum \
        example-arrayji example-myFirst example-onemore
