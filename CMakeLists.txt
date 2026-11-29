cmake_minimum_required(VERSION 3.20)
project(ScalableServerArchitecture VERSION 2.0.0 LANGUAGES CXX)

option(SSA_BUILD_TESTS "Build unit and integration tests" ON)
option(SSA_BUILD_EXAMPLE_PLUGIN "Build the example dynamic plugin" ON)
option(SSA_ENABLE_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
include(CTest)

add_library(ssa_core
    src/core/command_registry.cpp
    src/core/server_runtime.cpp
    src/plugins/plugin_manager.cpp
    src/networking/udp_server.cpp
)
target_include_directories(ssa_core PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_compile_definitions(ssa_core PRIVATE SSA_BUILDING_CORE)
if(WIN32)
    target_link_libraries(ssa_core PRIVATE ws2_32)
endif()

if(MSVC)
    target_compile_options(ssa_core PRIVATE /W4)
    if(SSA_ENABLE_WARNINGS_AS_ERRORS)
        target_compile_options(ssa_core PRIVATE /WX)
    endif()
else()
    target_compile_options(ssa_core PRIVATE -Wall -Wextra -Wpedantic)
    if(SSA_ENABLE_WARNINGS_AS_ERRORS)
        target_compile_options(ssa_core PRIVATE -Werror)
    endif()
endif()

add_executable(ssa_server src/app/main.cpp)
target_link_libraries(ssa_server PRIVATE ssa_core)

if(SSA_BUILD_EXAMPLE_PLUGIN)
    add_library(example_plugin SHARED plugins/example/example_plugin.cpp)
    target_include_directories(example_plugin PRIVATE ${PROJECT_SOURCE_DIR}/include)
    set_target_properties(example_plugin PROPERTIES
        PREFIX ""
        OUTPUT_NAME "ssa_example_plugin"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins"
    )
endif()

if(SSA_BUILD_TESTS AND BUILD_TESTING)
    add_executable(ssa_tests
        tests/test_main.cpp
        tests/unit/command_registry_tests.cpp
        tests/unit/parser_tests.cpp
        tests/integration/plugin_manager_tests.cpp
    )
    target_link_libraries(ssa_tests PRIVATE ssa_core)
    target_include_directories(ssa_tests PRIVATE ${PROJECT_SOURCE_DIR}/tests)
    target_compile_definitions(ssa_tests PRIVATE
        SSA_TEST_PLUGIN_PATH="$<TARGET_FILE:example_plugin>"
    )
    if(TARGET example_plugin)
        add_dependencies(ssa_tests example_plugin)
    endif()
    add_test(NAME ssa_tests COMMAND ssa_tests)
endif()

install(TARGETS ssa_server RUNTIME DESTINATION bin)
