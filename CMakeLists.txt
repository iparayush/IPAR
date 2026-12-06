cmake_minimum_required(VERSION 3.20)
project(ipar VERSION 0.1.0 LANGUAGES C CXX)
set(IPAR_VERSION_STRING "0.1.0-alpha")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(IPAR_USE_SYSTEM_LLVM "Link against system LLVM C++ libraries when available" OFF)
option(IPAR_BUILD_TESTS "Build native C++ unit and integration tests" ON)

if(IPAR_USE_SYSTEM_LLVM)
    find_package(LLVM CONFIG REQUIRED)
    message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
    include_directories(${LLVM_INCLUDE_DIRS})
    separate_arguments(LLVM_DEFINITIONS_LIST NATIVE_COMMAND ${LLVM_DEFINITIONS})
    add_definitions(${LLVM_DEFINITIONS_LIST})
    add_definitions(-DIPAR_HAS_SYSTEM_LLVM=1)
endif()

# Runtime static library
add_library(ipar_runtime STATIC
    runtime/src/runtime.c
)
target_include_directories(ipar_runtime PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include
)
set_target_properties(ipar_runtime PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
)

# Compiler core library (reusable by iparc and unit tests)
set(IPAR_COMPILER_CORE_SRCS
    compiler/src/diagnostics/Diagnostic.cpp
    compiler/src/lexer/Token.cpp
    compiler/src/lexer/Lexer.cpp
    compiler/src/ast/AST.cpp
    compiler/src/parser/Parser.cpp
    compiler/src/semantic/SemanticAnalyzer.cpp
    compiler/src/ir/IR.cpp
    compiler/src/ir/IRGenerator.cpp
    compiler/src/codegen/llvm/LLVMIRCodeGen.cpp
    compiler/src/codegen/arm64/ARM64Registers.cpp
    compiler/src/codegen/arm64/ARM64AsmEmitter.cpp
    compiler/src/codegen/arm64/ARM64CodeGen.cpp
    compiler/src/object/AssemblerDriver.cpp
    compiler/src/linker/Linker.cpp
    compiler/src/driver/Process.cpp
    compiler/src/driver/Formatter.cpp
    compiler/src/driver/Driver.cpp
)

add_library(ipar_compiler_core STATIC ${IPAR_COMPILER_CORE_SRCS})
target_include_directories(ipar_compiler_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/include
    ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include
)

if(MSVC)
    target_compile_options(ipar_compiler_core PRIVATE /W4)
else()
    target_compile_options(ipar_compiler_core PRIVATE -Wall -Wextra)
endif()

if(IPAR_USE_SYSTEM_LLVM)
    llvm_map_components_to_libnames(LLVM_LIBS core support passes target native)
    target_link_libraries(ipar_compiler_core PUBLIC ${LLVM_LIBS})
endif()

# Compiler CLI executable
add_executable(iparc compiler/src/main.cpp)
target_link_libraries(iparc PRIVATE ipar_compiler_core)
add_dependencies(iparc ipar_runtime)
set_target_properties(iparc PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Installation rules
include(GNUInstallDirs)
install(TARGETS iparc RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(TARGETS ipar_runtime ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(FILES runtime/include/ipar_runtime.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/ipar)
install(DIRECTORY stdlib DESTINATION ${CMAKE_INSTALL_DATADIR}/ipar FILES_MATCHING PATTERN "*.ipar")

# Native C++ tests (zero Python)
if(IPAR_BUILD_TESTS)
    enable_testing()
    add_executable(ipar_tests tests/cpp/test_main.cpp)
    target_link_libraries(ipar_tests PRIVATE ipar_compiler_core)
    add_dependencies(ipar_tests iparc ipar_runtime)
    set_target_properties(ipar_tests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    )
    add_test(NAME ipar_suite COMMAND ipar_tests WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
endif()

