//
// Created by fi7528 on 06.11.2026.
//

#ifndef FASTCHOICEMODEL_CHOICE_CONFIG_HPP
#define FASTCHOICEMODEL_CHOICE_CONFIG_HPP

#ifndef FASTCHOICEMODEL_SIMD_PADDING
#define FASTCHOICEMODEL_SIMD_PADDING 0
#include <array>
#include <cstdio>
#endif

namespace fastchoice {
    inline constexpr bool simd_padding =
        FASTCHOICEMODEL_SIMD_PADDING != 0;


    template<
        std::size_t Width,
        std::size_t Alternatives,
        std::size_t N
    >
    consteval auto pad_weights(
        const std::array<float, N>& packed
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

    enum class HistogramMethod : std::uint8_t {
        ALIAS,
        SPARSE_CUMULATIVE,
        DENSE_CUMULATIVE
    };

    struct HistogramConfig {
        HistogramMethod budget = HistogramMethod::ALIAS;
        HistogramMethod duration = HistogramMethod::ALIAS;
        HistogramMethod startTime = HistogramMethod::SPARSE_CUMULATIVE;
    };

    struct BudgetSelection {
        int minutes = 0;
        int category = 0; // 1-based histogram index; 0 = no selection
    };

} // namespace fastchoice

#endif