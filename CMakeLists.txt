cmake_minimum_required(VERSION 4.0)
project(fastChoiceModel LANGUAGES C CXX)

set(CMAKE_C_STANDARD 23)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_library(fastChoiceModel STATIC library.c)


add_executable(test_compute test_compute.c
        src/utility.c
        src/utility.h)
target_link_libraries(test_compute PRIVATE fastChoiceModel)
target_link_libraries(test_compute PRIVATE gumbel)
add_executable(benchmark benchmark.c)
add_executable(bench bench.c
        choice_models.cpp
        choice_models.hpp
)
target_link_libraries(benchmark PRIVATE fastChoiceModel)
target_link_libraries(benchmark PRIVATE gumbel)
add_library(gumbel gumbel.c gumbel.h)


add_library(aergw INTERFACE)

target_include_directories(aergw INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(aergw INTERFACE cxx_std_20)

add_executable(choice_test choice_models.cpp)
target_link_libraries(choice_test PRIVATE aergw)


if(MSVC)
    target_compile_options(fastChoiceModel PRIVATE
            /O2         # Maximize speed
            /Ob3        # Aggressive function inlining
            /arch:AVX2  # Enable AVX2 instructions
            /fp:fast    # Relax floating-point rules
    )
    target_compile_options(benchmark PRIVATE
            /O2 /arch:AVX2 /fp:fast
    )

    target_compile_options(bench PRIVATE
            /O2 /arch:AVX2 /fp:fast
    )

    target_compile_options(gumbel PRIVATE
            /O2 /arch:AVX2 /fp:fast
    )
    target_compile_options(choice_test PRIVATE
            /O2 /arch:AVX2 /fp:fast
    )
endif()