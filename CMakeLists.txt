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

add_library(fastchoice INTERFACE)

target_include_directories(fastchoice INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_features(fastchoice INTERFACE cxx_std_20)

add_library(fastchoice_simd INTERFACE)
target_link_libraries(fastchoice_simd INTERFACE fastchoice)

if(MSVC)
    target_compile_options(fastchoice_simd INTERFACE /arch:AVX2)
else()
    target_compile_options(fastchoice_simd INTERFACE
            -mavx2
            -mfma
    )
endif()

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

add_executable(benchmark2
        benchmark.cpp
)

target_include_directories(benchmark2 PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src_actitopp
)

target_link_libraries(benchmark2 PRIVATE fastchoice)


# ==========================================
# Compiler optimizations
# ==========================================

if(MSVC)
    foreach(target
            fastChoiceModel
            gumbel
            benchmark
            bench
            benchmark2
    )
        target_compile_options(${target} PRIVATE
                /O2
                /Ob3
                /arch:AVX2
                /fp:fast
        )
    endforeach()
endif()
add_executable(actitopp
        src_actitopp/week_routine.cpp
        src_actitopp/weekroutine/education_days_utility.hpp
        src_actitopp/enums/AgeCategory.hpp
        src_actitopp/weekroutine/leisure_days_utility.hpp
        src_actitopp/OffsetBuilder.hpp
        src_actitopp/weekroutine/shopping_days_utility.hpp
        src_actitopp/weekroutine/service_days_utility.hpp
        src_actitopp/weekroutine/immobile_days_utility.hpp
        src_actitopp/weekroutine/avg_touramount_utility.hpp
        src_actitopp/weekroutine/avg_activityamount_utility.hpp
        src_actitopp/mobilitystructure/activity_main_utility.hpp
        src_actitopp/mobilitystructure/maintour_precursoramount_utility.hpp
        src_actitopp/mobilitystructure/maintour_successoramount_utility.hpp
        src_actitopp/mobilitystructure/activity_tourmain_utility.hpp
        src_actitopp/mobilitystructure/sidetour_precursor_amount_utility.hpp
        src_actitopp/mobilitystructure/sidetour_successor_amount_utility.hpp
        src_actitopp/timebudgets/workbudget_utility.hpp
        src_actitopp/timebudgets/educationbudget_utility.hpp
        src_actitopp/timebudgets/leisurebudget_utility.hpp
        src_actitopp/timebudgets/shoppingbudget_utility.hpp
        src_actitopp/timebudgets/transportbudget_utility.hpp
        src_actitopp/histogram.hpp
        src_actitopp/util/histogram.hpp
        src_actitopp/util/alias_histogram.hpp
        src_actitopp/util/sparse_histogram.hpp
        src_actitopp/histogram_sources/educationBudgetHistograms.hpp
        src_actitopp/histogram_sources/firstTourStartHistograms.hpp
        src_actitopp/histogram_sources/leadActivityDurationHistograms.hpp
        src_actitopp/histogram_sources/leisureBudgetHistograms.hpp
        src_actitopp/histogram_sources/majorActivityDurationHistograms.hpp
        src_actitopp/histogram_sources/minorActivityDurationHistograms.hpp
        src_actitopp/histogram_sources/otherTourStartHistograms.hpp
        src_actitopp/histogram_sources/secondTourStartHistograms.hpp
        src_actitopp/histogram_sources/shoppingBudgetHistograms.hpp
        src_actitopp/histogram_sources/transportBudgetHistograms.hpp
        src_actitopp/histogram_sources/workBudgetHistograms.hpp
        src_actitopp/util/cumulative_histogram.hpp
        src_actitopp/activityduration/lead_activity_duration.hpp
        src_actitopp/activityduration/lead_activity_duration.hpp
        src_actitopp/activityduration/major_activity_duration.hpp
        src_actitopp/activityduration/major_activity_duration.hpp
        src_actitopp/activityduration/minor_activity_duration.hpp
        src_actitopp/activityduration/minor_activity_duration.hpp
        src_actitopp/activityduration/first_activity_standardduration.hpp
        src_actitopp/activityduration/first_activity_standardduration.hpp
        src_actitopp/choice_config.hpp
        src_actitopp/weekroutine/work_days_utility.hpp
        src_actitopp/activity_plan.hpp
        src_actitopp/activity_plan.hpp
        src_actitopp/activity_plan_durations.hpp
        src_actitopp/activity_plan_budgets.hpp
        src_actitopp/activity_plan_starttimes.hpp
        src_actitopp/activity_plan_starttimes.hpp
        src_actitopp/activitystarttime/firsttourhistogram.hpp
        src_actitopp/activitystarttime/has_preferred_tourstart.hpp
        src_actitopp/activitystarttime/othertourhistogram.hpp
        src_actitopp/activitystarttime/secondtourhistogram.hpp
        src_actitopp/activitystarttime/use_prefered_tour_start.hpp
        src_actitopp/mobilitystructure/activity_side_utility.hpp
        src_actitopp/activitystarttime/start_time_categories.hpp
        src_actitopp/execution/mobility_decisions.hpp
        src_actitopp/execution/duration_calculator.hpp
        src_actitopp/mobilitystructure/DayAmountTracker.hpp
        src_actitopp/activity_plan_routine.hpp
        src_actitopp/activity_for_person.hpp
        src_actitopp/load_activity_times.hpp
)

target_include_directories(actitopp PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src_actitopp
)

target_link_libraries(actitopp PRIVATE fastchoice_simd)



add_executable(actitoppNoSIMD
        src_actitopp/week_routine.cpp
        src_actitopp/weekroutine/education_days_utility.hpp
        src_actitopp/enums/AgeCategory.hpp
        src_actitopp/weekroutine/leisure_days_utility.hpp
        src_actitopp/OffsetBuilder.hpp
        src_actitopp/weekroutine/shopping_days_utility.hpp
        src_actitopp/weekroutine/service_days_utility.hpp
        src_actitopp/weekroutine/immobile_days_utility.hpp
        src_actitopp/weekroutine/avg_touramount_utility.hpp
        src_actitopp/weekroutine/avg_activityamount_utility.hpp
        src_actitopp/mobilitystructure/activity_main_utility.hpp
        src_actitopp/mobilitystructure/maintour_precursoramount_utility.hpp
        src_actitopp/mobilitystructure/maintour_successoramount_utility.hpp
        src_actitopp/mobilitystructure/activity_tourmain_utility.hpp
        src_actitopp/mobilitystructure/sidetour_precursor_amount_utility.hpp
        src_actitopp/mobilitystructure/sidetour_successor_amount_utility.hpp
        src_actitopp/timebudgets/workbudget_utility.hpp
        src_actitopp/timebudgets/educationbudget_utility.hpp
        src_actitopp/timebudgets/leisurebudget_utility.hpp
        src_actitopp/timebudgets/shoppingbudget_utility.hpp
        src_actitopp/timebudgets/transportbudget_utility.hpp
        src_actitopp/histogram.hpp
        src_actitopp/util/histogram.hpp
        src_actitopp/util/alias_histogram.hpp
        src_actitopp/util/sparse_histogram.hpp
        src_actitopp/histogram_sources/educationBudgetHistograms.hpp
        src_actitopp/histogram_sources/firstTourStartHistograms.hpp
        src_actitopp/histogram_sources/leadActivityDurationHistograms.hpp
        src_actitopp/histogram_sources/leisureBudgetHistograms.hpp
        src_actitopp/histogram_sources/majorActivityDurationHistograms.hpp
        src_actitopp/histogram_sources/minorActivityDurationHistograms.hpp
        src_actitopp/histogram_sources/otherTourStartHistograms.hpp
        src_actitopp/histogram_sources/secondTourStartHistograms.hpp
        src_actitopp/histogram_sources/shoppingBudgetHistograms.hpp
        src_actitopp/histogram_sources/transportBudgetHistograms.hpp
        src_actitopp/histogram_sources/workBudgetHistograms.hpp
        src_actitopp/util/cumulative_histogram.hpp
        src_actitopp/activityduration/lead_activity_duration.hpp
        src_actitopp/activityduration/lead_activity_duration.hpp
        src_actitopp/activityduration/major_activity_duration.hpp
        src_actitopp/activityduration/major_activity_duration.hpp
        src_actitopp/activityduration/minor_activity_duration.hpp
        src_actitopp/activityduration/minor_activity_duration.hpp
        src_actitopp/activityduration/first_activity_standardduration.hpp
        src_actitopp/activityduration/first_activity_standardduration.hpp
        src_actitopp/choice_config.hpp
        src_actitopp/weekroutine/work_days_utility.hpp
        src_actitopp/activity_plan.hpp
        src_actitopp/activity_plan.hpp
        src_actitopp/activity_plan_durations.hpp
        src_actitopp/activity_plan_budgets.hpp
        src_actitopp/activity_plan_starttimes.hpp
        src_actitopp/activity_plan_starttimes.hpp
        src_actitopp/activitystarttime/firsttourhistogram.hpp
        src_actitopp/activitystarttime/has_preferred_tourstart.hpp
        src_actitopp/activitystarttime/othertourhistogram.hpp
        src_actitopp/activitystarttime/secondtourhistogram.hpp
        src_actitopp/activitystarttime/use_prefered_tour_start.hpp
        src_actitopp/mobilitystructure/activity_side_utility.hpp
        src_actitopp/activitystarttime/start_time_categories.hpp
        src_actitopp/execution/mobility_decisions.hpp
        src_actitopp/execution/duration_calculator.hpp
        src_actitopp/mobilitystructure/DayAmountTracker.hpp
        src_actitopp/activity_plan_routine.hpp
        src_actitopp/activity_for_person.hpp
        src_actitopp/load_activity_times.hpp
)

target_include_directories(actitoppNoSIMD PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src_actitopp
)

target_link_libraries(actitoppNoSIMD PRIVATE fastchoice)


if(MSVC)
    target_compile_options(actitopp PRIVATE
            $<$<CONFIG:RelWithDebInfo>:/O2 /Ob2 /Oi /fp:fast /arch:AVX2>
    )
    target_compile_options(actitopp PRIVATE
            $<$<CONFIG:Release>:/O2 /Ob2 /Oi /arch:AVX2 /fp:fast /Qvec-report:2>
    )
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(actitopp PRIVATE
            $<$<CONFIG:RelWithDebInfo>:-O2 -g3 -fno-omit-frame-pointer -ffast-math -march=native -fno-lto>
    )
    target_compile_options(actitopp PRIVATE
            $<$<CONFIG:Release>:
            -O3
            -march=native
            -flto
            -fomit-frame-pointer
#            -ffast-math
#            -fno-math-errno
#            -funsafe-math-optimizations
            -fopt-info-vec-optimized-missed
            -fsave-optimization-record>
    )

    target_compile_options(actitoppNoSIMD PRIVATE
            $<$<CONFIG:Release>:
            -O3
            -fno-fast-math
            -fno-tree-vectorize
    )

endif()


# ==========================================
# GoogleTest
# ==========================================

include(FetchContent)

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(unit_tests
        tests/test_working_days.cpp
        tests/test_histogram.cpp
        tests/test_mobiiltygeneration.cpp
        tests/test_bounds_calculation.cpp
)

target_link_libraries(unit_tests PRIVATE
        fastchoice
        GTest::gtest_main
)

target_include_directories(unit_tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src_actitopp
)

include(GoogleTest)
gtest_discover_tests(unit_tests)
add_library(inspect src_actitopp/inspect.cpp)

