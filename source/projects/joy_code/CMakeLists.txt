# joy_code: in-patch editor for joy, joy~ and dsp_graph~, tree-sitter highlighting.
# Links neither Joy nor MSP: it emits `code` messages.

include(${CMAKE_CURRENT_SOURCE_DIR}/../../max-sdk-base/script/max-pretarget.cmake)
enable_language(OBJCXX)

find_package(Python3 COMPONENTS Interpreter REQUIRED)

set(TS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/tree-sitter/lib)
set(TS_JOY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../joy/tree-sitter-joy/src)
set(TS_DSP_DIR ${CMAKE_CURRENT_SOURCE_DIR}/grammars/tree-sitter-joydsp/src)

# Vendored and generated C sources, warnings off.
add_library(joy_code_treesitter STATIC
    ${TS_DIR}/src/lib.c
    ${TS_JOY_DIR}/parser.c
    ${TS_JOY_DIR}/scanner.c
    ${TS_DSP_DIR}/parser.c
)
target_include_directories(joy_code_treesitter
    PUBLIC ${TS_DIR}/include
    PRIVATE ${TS_DIR}/src)
target_compile_options(joy_code_treesitter PRIVATE -w)
set_target_properties(joy_code_treesitter PROPERTIES C_STANDARD 11 POSITION_INDEPENDENT_CODE ON)

# Joy primitives (name, signature) from joy_core's generated table.
set(JOY_CODE_GEN_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)
file(MAKE_DIRECTORY ${JOY_CODE_GEN_DIR})
add_custom_command(
    OUTPUT ${JOY_CODE_GEN_DIR}/joy_words.inc
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_joy_words.py
            ${CMAKE_BINARY_DIR}/joy_generated/table.c ${JOY_CODE_GEN_DIR}/joy_words.inc
    DEPENDS joy_generated ${CMAKE_BINARY_DIR}/joy_generated/table.c
            ${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_joy_words.py
    VERBATIM)
add_custom_target(joy_code_words DEPENDS ${JOY_CODE_GEN_DIR}/joy_words.inc)

# Headless core, shared by the external and the tests.
file(GLOB JOY_CODE_CORE_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/core/*.cpp)
add_library(joy_code_core STATIC joy_syntax.cpp ${JOY_CODE_CORE_SOURCES})
add_dependencies(joy_code_core joy_code_words)
target_include_directories(joy_code_core
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
    PRIVATE ${JOY_CODE_GEN_DIR})
target_link_libraries(joy_code_core PUBLIC joy_code_treesitter dsp)
set_target_properties(joy_code_core PROPERTIES
    CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON POSITION_INDEPENDENT_CODE ON)
target_compile_options(joy_code_core PRIVATE -Wall -Wextra -Wno-unused-parameter)

file(GLOB JOY_CODE_MAX_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/joy_code*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/platform/*.mm)
add_library(${PROJECT_NAME} MODULE
    ${JOY_CODE_MAX_SOURCES}
    # UI boxes need the symbols jpatcher_syms_init() fills.
    "${MAX_SDK_INCLUDES}/common/jpatcher_syms.c")
target_include_directories(${PROJECT_NAME} PRIVATE "${MAX_SDK_INCLUDES}")
# The `(method)` casts of class_addmethod trip -Wcast-function-type-mismatch.
target_compile_options(${PROJECT_NAME} PRIVATE
    $<$<COMPILE_LANGUAGE:CXX,OBJCXX>:-Wall -Wextra -Wno-unused-parameter -Wno-cast-function-type-mismatch>)
target_link_libraries(${PROJECT_NAME} PRIVATE
    joy_code_core
    "-framework AppKit"
    "-weak_framework UniformTypeIdentifiers"
    # Export only the entry point: vendored symbols stay private.
    "-Wl,-exported_symbol,_ext_main")
include(${CMAKE_CURRENT_SOURCE_DIR}/../../max-sdk-base/script/max-posttarget.cmake)

file(GLOB JOY_CODE_TESTS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tests/*_test.cpp)
add_executable(joy_code_tests tests/main.cpp ${JOY_CODE_TESTS})
target_link_libraries(joy_code_tests PRIVATE joy_code_core)
set_target_properties(joy_code_tests PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
target_compile_definitions(joy_code_tests PRIVATE
    JOY_CODE_TEST_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests"
    JOY_CODE_EXAMPLES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../../../examples")
add_test(NAME joy_code_tests COMMAND joy_code_tests)
