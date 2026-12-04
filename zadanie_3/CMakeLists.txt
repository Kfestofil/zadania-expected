cmake_minimum_required(VERSION 3.16)
project(Expected_Zadanie3 LANGUAGES CXX)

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
    #include <string>
    int main() {
        std::expected<int, int> r = 10;
        auto x = r.and_then([](int v) -> std::expected<int, int> { return v + 1; })
                  .transform([](int v) { return v * 2; })
                  .or_else([](int) -> std::expected<int, int> { return 0; })
                  .transform_error([](int) { return std::string("err"); });
        return x.has_value() && *x == 22 ? 0 : 1;
    }
]=] HAS_STD_EXPECTED_MONADIC)

if(NOT HAS_STD_EXPECTED_MONADIC)
    message(FATAL_ERROR
        "Zadanie 3 wymaga std::expected z operacjami monadycznymi (and_then, transform, or_else, transform_error) z C++23.\n"
        "Minimalne wersje kompilatorow: GCC >= 13 (lub 12.2+), Clang >= 17, "
        "MSVC >= 19.36 (VS 2022 17.6), Apple Clang >= 16.\n"
        "Wskaz nowszy kompilator przez -DCMAKE_CXX_COMPILER=... "
        "albo uruchom pojedynczy plik main.cpp w Compiler Explorer (https://godbolt.org/) z flaga -std=c++23.")
endif()

add_executable(zadanie_3 main.cpp)

if(EXPECTED_CXX_FLAG)
    target_compile_options(zadanie_3 PRIVATE ${EXPECTED_CXX_FLAG})
endif()

if(MSVC)
    target_compile_options(zadanie_3 PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(zadanie_3 PRIVATE -Wall -Wextra)
endif()
