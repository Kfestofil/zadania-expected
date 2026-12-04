cmake_minimum_required(VERSION 3.16)
project(Expected_Zadanie2 LANGUAGES CXX)

include(CheckCXXCompilerFlag)
include(CheckCXXSourceCompiles)

set(EXPECTED_CXX_FLAG "")
if(CMAKE_VERSION VERSION_LESS 3.20)
    if(MSVC)
        set(EXPECTED_CXX_FLAG "/std:c++latest")
    else()
        check_cxx_compiler_flag("-std=c++23" HAS_CXX23_FLAG)
        if(HAS_CXX23_FLAG)
            set(EXPECTED_CXX_FLAG "-std=c++23")
        else()
            check_cxx_compiler_flag("-std=c++2b" HAS_CXX2B_FLAG)
            if(HAS_CXX2B_FLAG)
                set(EXPECTED_CXX_FLAG "-std=c++2b")
            endif()
        endif()
    endif()
    set(CMAKE_REQUIRED_FLAGS "${EXPECTED_CXX_FLAG}")
else()
    set(CMAKE_CXX_STANDARD 23)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
endif()

check_cxx_source_compiles([=[
    #include <expected>
    enum class E { err };
    int main() {
        std::expected<void, E> ok{};
        std::expected<void, E> fail = std::unexpected(E::err);
        return ok.has_value() && !fail.has_value() && fail.error() == E::err ? 0 : 1;
    }
]=] HAS_STD_EXPECTED_VOID)

if(NOT HAS_STD_EXPECTED_VOID)
    message(FATAL_ERROR
        "Zadanie 2 wymaga naglowka <expected> (w tym std::expected<void, E>) z C++23.\n"
        "Minimalne wersje kompilatorow: GCC >= 12 (zalecane >= 13), Clang >= 16 (zalecane >= 17), "
        "MSVC >= 19.33 (VS 2022 17.3; zalecane >= 17.6), Apple Clang >= 16.\n"
        "Wskaz nowszy kompilator przez -DCMAKE_CXX_COMPILER=... "
        "albo uruchom pojedynczy plik main.cpp w Compiler Explorer (https://godbolt.org/) z flaga -std=c++23.")
endif()

add_executable(zadanie_2 main.cpp)

if(EXPECTED_CXX_FLAG)
    target_compile_options(zadanie_2 PRIVATE ${EXPECTED_CXX_FLAG})
endif()

if(MSVC)
    target_compile_options(zadanie_2 PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(zadanie_2 PRIVATE -Wall -Wextra)
endif()
