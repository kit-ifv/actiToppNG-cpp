cmake_minimum_required(VERSION 3.25)
project(fastChoiceModel LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ==========================================
# C libraries
# ==========================================

add_library(fastChoiceModel STATIC library.c)
add_library(gumbel STATIC gumbel.c gumbel.h)

# ==========================================
# C++ header-only choice model library
# ==========================================

add_library(fastchoice INTERFACE
        src_actitopp/enums.cpp)

target_include_directories(fastchoice INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(fastchoice INTERFACE cxx_std_20)

# ==========================================
# Executables
# ==========================================

add_executable(test_compute
        test_compute.c
        src/utility.c
        src/utility.h
)

target_link_libraries(test_compute PRIVATE
        fastChoiceModel
        gumbel
)

add_executable(benchmark benchmark.c)

target_link_libraries(benchmark PRIVATE
        fastChoiceModel
        gumbel
)

add_executable(bench
        bench.c
        choice_models.cpp
        choice_models.hpp
)

target_link_libraries(bench PRIVATE fastchoice)

add_executable(choice_test
        tests/test_choice.cpp
)

target_link_libraries(choice_test PRIVATE fastchoice)

# ==========================================
# Compiler optimizations
# ==========================================

if(MSVC)
    foreach(target
            fastChoiceModel
            gumbel
            benchmark
            bench
            choice_test
    )
        target_compile_options(${target} PRIVATE
                /O2
                /Ob3
                /arch:AVX2
                /fp:fast
        )
    endforeach()
endif()
add_executable(actitopp src_actitopp/week_routine.hpp
        src_actitopp/week_routine.cpp)
