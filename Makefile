CXX = clang++
CC = clang
CXXFLAGS = -std=c++20 -O2 -Wall -Wextra -MMD -MP -Icompiler/include -Iruntime/include
CFLAGS = -O2 -Wall -Iruntime/include

COMPILER_CORE_SRCS = \
	compiler/src/diagnostics/Diagnostic.cpp \
	compiler/src/lexer/Token.cpp \
	compiler/src/lexer/Lexer.cpp \
	compiler/src/ast/AST.cpp \
	compiler/src/parser/Parser.cpp \
	compiler/src/semantic/SemanticAnalyzer.cpp \
	compiler/src/ir/IR.cpp \
	compiler/src/ir/IRGenerator.cpp \
	compiler/src/codegen/llvm/LLVMIRCodeGen.cpp \
	compiler/src/codegen/arm64/ARM64Registers.cpp \
	compiler/src/codegen/arm64/ARM64AsmEmitter.cpp \
	compiler/src/codegen/arm64/ARM64CodeGen.cpp \
	compiler/src/object/AssemblerDriver.cpp \
	compiler/src/linker/Linker.cpp \
	compiler/src/driver/Process.cpp \
	compiler/src/driver/Formatter.cpp \
	compiler/src/driver/Driver.cpp

COMPILER_CORE_OBJS = $(COMPILER_CORE_SRCS:.cpp=.o)
DEPS = $(COMPILER_CORE_SRCS:.cpp=.d) compiler/src/main.d tests/cpp/test_main.d

RUNTIME_SRCS = runtime/src/runtime.c
RUNTIME_OBJS = runtime/src/runtime.o
RUNTIME_LIB = runtime/libipar_runtime.a

BIN = bin/iparc
TEST_BIN = bin/ipar_tests

all: $(RUNTIME_LIB) $(BIN)

$(RUNTIME_LIB): $(RUNTIME_OBJS)
	@mkdir -p runtime
	ar rcs $(RUNTIME_LIB) $(RUNTIME_OBJS)
	@echo "[build] Built $(RUNTIME_LIB)"

$(RUNTIME_OBJS): $(RUNTIME_SRCS)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN): $(COMPILER_CORE_OBJS) compiler/src/main.o $(RUNTIME_LIB)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(COMPILER_CORE_OBJS) compiler/src/main.o -o $(BIN)
	@echo "[build] Successfully compiled IPAR compiler: $(BIN)"

$(TEST_BIN): $(COMPILER_CORE_OBJS) tests/cpp/test_main.o $(RUNTIME_LIB)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(COMPILER_CORE_OBJS) tests/cpp/test_main.o -o $(TEST_BIN)
	@echo "[build] Built native test runner: $(TEST_BIN)"

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: $(BIN) $(RUNTIME_LIB) $(TEST_BIN)
	@echo "Running IPAR Native C++ Test Suite..."
	@./$(TEST_BIN)

clean:
	rm -rf $(COMPILER_CORE_OBJS) $(DEPS) compiler/src/main.o tests/cpp/test_main.o $(RUNTIME_OBJS) $(RUNTIME_LIB) bin/
	rm -rf tests/*/*.o tests/*/*_bin /tmp/ipar_*
	@echo "[clean] Cleaned all build artifacts."

-include $(DEPS)

PREFIX ?= $(HOME)/.local
BINDIR ?= $(PREFIX)/bin
LIBDIR ?= $(PREFIX)/lib
INCDIR ?= $(PREFIX)/include/ipar
STDLIBDIR ?= $(PREFIX)/share/ipar/stdlib

install: all
	@mkdir -p $(BINDIR) $(LIBDIR) $(INCDIR) $(STDLIBDIR)
	cp $(BIN) $(BINDIR)/iparc
	chmod +x $(BINDIR)/iparc
	cp $(RUNTIME_LIB) $(LIBDIR)/libipar_runtime.a
	cp runtime/include/ipar_runtime.h $(INCDIR)/
	cp stdlib/*.ipar $(STDLIBDIR)/
	@echo "[install] Installed iparc to $(BINDIR)/iparc"
	@echo "[install] Installed runtime to $(LIBDIR)/libipar_runtime.a"
	@echo "[install] Installed stdlib to $(STDLIBDIR)"

uninstall:
	rm -f $(BINDIR)/iparc
	rm -f $(LIBDIR)/libipar_runtime.a
	rm -rf $(INCDIR) $(STDLIBDIR)
	@echo "[uninstall] Uninstalled IPAR from $(PREFIX)"

pdf:
	@echo "Generating IPAR Programming Language Book PDF..."
	@node tools/generate_pdf.js

.PHONY: all clean test install uninstall pdf
