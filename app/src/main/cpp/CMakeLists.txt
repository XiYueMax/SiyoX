cmake_minimum_required(VERSION 3.10.2)

project("siyox_verify" LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(DOBBY_GENERATE_SHARED OFF CACHE BOOL "" FORCE)
set(DOBBY_DEBUG OFF CACHE BOOL "" FORCE)
set(Plugin.SymbolResolver OFF CACHE BOOL "" FORCE)

add_subdirectory(Dobby)
add_subdirectory(python)

add_library(
    siyox_verify
    SHARED
    SiyoX_Verify.cpp
    PythonHost.cpp
    common/FunctionsAddress.cpp
    common/Signatures.cpp
    common/Arm64SignatureScanner.cpp
    scripts/ScriptRuntime.cpp
    scripts/EmbeddedPython.cpp
)

target_include_directories(
    siyox_verify
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    Dobby/include
)

find_library(
    log-lib
    log
)

target_link_libraries(
    siyox_verify
    ${log-lib}
    pyloader_python27_compiler
    dobby
    dl
)
