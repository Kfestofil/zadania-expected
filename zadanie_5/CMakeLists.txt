cmake_minimum_required(VERSION 3.16)
project(Expected_Zadanie5 LANGUAGES CXX)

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
    #include <functional>
    #include <memory>
    int main() {
        std::expected<std::unique_ptr<int>, int> r = std::make_unique<int>(7);
        auto x = std::move(r).and_then([](std::unique_ptr<int> p) -> std::expected<std::unique_ptr<int>, int> {
            return p;
        });
        int v = 5;
        std::expected<std::reference_wrapper<int>, int> ref = std::ref(v);
        return x.has_value() && **x == 7 && ref.has_value() && ref->get() == 5 ? 0 : 1;
    }
]=] HAS_STD_EXPECTED_MONADIC_5)

if(NOT HAS_STD_EXPECTED_MONADIC_5)
    message(FATAL_ERROR
        "Zadanie 5 wymaga std::expected z operacjami monadycznymi oraz obsluga typow niekopiowalnych z C++23.\n"
        "Minimalne wersje kompilatorow: GCC >= 13 (lub 12.2+), Clang >= 17, "
        "MSVC >= 19.36 (VS 2022 17.6), Apple Clang >= 16.\n"
        "Wskaz nowszy kompilator przez -DCMAKE_CXX_COMPILER=... "
        "albo uruchom pojedynczy plik main.cpp w Compiler Explorer (https://godbolt.org/) z flaga -std=c++23.")
endif()

add_executable(zadanie_5 main.cpp)

if(EXPECTED_CXX_FLAG)
    target_compile_options(zadanie_5 PRIVATE ${EXPECTED_CXX_FLAG})
endif()

if(MSVC)
    target_compile_options(zadanie_5 PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(zadanie_5 PRIVATE -Wall -Wextra)
endif()
