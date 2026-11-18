//
// Created by fi7528 on 06.11.2026.
//

#ifndef DEFAULT_METHOD
#define DEFAULT_METHOD 1
#endif
#ifndef FASTCHOICEMODEL_CHOICE_CONFIG_HPP
#define FASTCHOICEMODEL_CHOICE_CONFIG_HPP

#ifndef FASTCHOICEMODEL_SIMD_PADDING
#define FASTCHOICEMODEL_SIMD_PADDING 0
#include <array>
#include <cstdio>
#endif

#ifndef FASTCHOICEMODEL_BUDGET_HISTOGRAM_METHOD
#define FASTCHOICEMODEL_BUDGET_HISTOGRAM_METHOD DEFAULT_METHOD
#endif

#ifndef FASTCHOICEMODEL_LEAD_DURATION_HISTOGRAM_METHOD
#define FASTCHOICEMODEL_LEAD_DURATION_HISTOGRAM_METHOD DEFAULT_METHOD
#endif

#ifndef FASTCHOICEMODEL_MAJOR_DURATION_HISTOGRAM_METHOD
#define FASTCHOICEMODEL_MAJOR_DURATION_HISTOGRAM_METHOD DEFAULT_METHOD
#endif


#ifndef FASTCHOICEMODEL_MINOR_DURATION_HISTOGRAM_METHOD
#define FASTCHOICEMODEL_MINOR_DURATION_HISTOGRAM_METHOD DEFAULT_METHOD
#endif

#ifndef FASTCHOICEMODEL_FIRST_START_HISTOGRAM_METHOD
#define FASTCHOICEMODEL_FIRST_START_HISTOGRAM_METHOD DEFAULT_METHOD
#endif

#ifndef FASTCHOICEMODEL_SECOND_START_HISTOGRAM_METHOD
#define FASTCHOICEMODEL_SECOND_START_HISTOGRAM_METHOD DEFAULT_METHOD
#endif

#ifndef FASTCHOICEMODEL_OTHER_START_HISTOGRAM_METHOD
#define FASTCHOICEMODEL_OTHER_START_HISTOGRAM_METHOD DEFAULT_METHOD
#endif

namespace fastchoice {
    inline constexpr bool simd_padding =
            FASTCHOICEMODEL_SIMD_PADDING != 0;


    enum class HistogramMethod : std::uint8_t {
        ALIAS,
        SPARSE_CUMULATIVE,
        DENSE_CUMULATIVE
    };

    inline constexpr HistogramMethod budget_histogram_method =
            static_cast<HistogramMethod>(
                FASTCHOICEMODEL_BUDGET_HISTOGRAM_METHOD
            );

    inline constexpr HistogramMethod lead_activity_duration_histogram_method =
            static_cast<HistogramMethod>(
                FASTCHOICEMODEL_LEAD_DURATION_HISTOGRAM_METHOD
            );

    inline constexpr HistogramMethod major_activity_duration_histogram_method =
            static_cast<HistogramMethod>(
                FASTCHOICEMODEL_MAJOR_DURATION_HISTOGRAM_METHOD
            );

    inline constexpr HistogramMethod minor_activity_duration_histogram_method =
            static_cast<HistogramMethod>(
                FASTCHOICEMODEL_MINOR_DURATION_HISTOGRAM_METHOD
            );

    inline constexpr HistogramMethod first_tour_start_histogram_method =
            static_cast<HistogramMethod>(
                FASTCHOICEMODEL_FIRST_START_HISTOGRAM_METHOD
            );

    inline constexpr HistogramMethod second_tour_start_histogram_method =
            static_cast<HistogramMethod>(
                FASTCHOICEMODEL_SECOND_START_HISTOGRAM_METHOD
            );

    inline constexpr HistogramMethod other_tour_start_histogram_method =
            static_cast<HistogramMethod>(
                FASTCHOICEMODEL_OTHER_START_HISTOGRAM_METHOD
            );


    struct HistogramConfig {
        HistogramMethod budget = HistogramMethod::ALIAS;
        HistogramMethod duration = HistogramMethod::ALIAS;
        HistogramMethod startTime = HistogramMethod::SPARSE_CUMULATIVE;
    };

    template<
        std::size_t Width,
        std::size_t Alternatives,
        std::size_t N
    >
    consteval auto pad_weights(
        const std::array<float, N> &packed
    ) {
        static_assert(Width > 0);
        static_assert(Alternatives > 0);
        static_assert(N % Alternatives == 0);

        constexpr std::size_t rows = N / Alternatives;
        constexpr std::size_t stride =
                ((Alternatives + Width - 1) / Width) * Width;

        std::array<float, rows * stride> padded{};

        for (std::size_t row = 0; row < rows; ++row) {
            for (std::size_t column = 0; column < Alternatives; ++column) {
                padded[row * stride + column] =
                        packed[row * Alternatives + column];
            }
        }

        return padded;
    }


    struct BudgetSelection {
        int minutes = 0;
        int category = 0; // 1-based histogram index; 0 = no selection
    };
} // namespace fastchoice

#endif
