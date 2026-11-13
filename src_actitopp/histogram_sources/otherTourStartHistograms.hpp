#pragma once
#include <array>

#include "choice_config.hpp"
#include "util/alias_histogram.hpp"
#include "util/sparse_histogram.hpp"
#include "util/cumulative_histogram.hpp"

inline constexpr std::array<int, 367> otherTourStartHistograms_elements{
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 248, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 260, 261, 263, 264, 265, 267, 268, 269, 270, 272, 273, 274, 275, 277, 278, 279, 280, 283, 285, 286, 289, 290, 291, 293, 294, 295, 296, 298, 300, 302, 303, 305, 306, 308, 310, 312, 313, 314, 315, 317, 318, 320, 323, 324, 325, 327, 328, 330, 331, 332, 333, 334, 335, 338, 340, 345, 348, 350, 352, 357, 359, 360, 361, 365, 366, 367, 370, 372, 374, 375, 380, 382, 385, 387, 390, 394, 395, 400, 405, 407, 409, 410, 415, 419, 420, 423, 430, 435, 443, 445, 454, 457, 458, 460, 466, 480, 481, 489, 490, 495, 523, 538, 542, 543, 545, 555, 579, 585, 593, 625
};

inline constexpr std::array<int, 367> otherTourStartHistograms_counts{
    3, 79, 30, 20, 7, 140, 12, 16, 20, 14, 133, 8, 21, 18, 9, 145, 13, 17, 20, 11, 113, 13, 16, 8, 11, 86, 11, 13, 10, 9, 130, 2, 17, 7, 6, 69, 10, 13, 12, 7, 73, 5, 5, 9, 8, 85, 8, 16, 12, 7, 66, 9, 10, 8, 6, 55, 1, 8, 8, 4, 77, 7, 5, 8, 2, 50, 4, 13, 11, 8, 59, 4, 5, 10, 5, 58, 4, 8, 8, 6, 49, 10, 6, 8, 4, 61, 8, 12, 8, 9, 64, 4, 9, 3, 5, 47, 4, 5, 7, 4, 58, 6, 6, 7, 3, 51, 6, 8, 7, 5, 44, 6, 3, 7, 2, 37, 4, 3, 3, 2, 53, 1, 6, 6, 3, 28, 4, 2, 9, 2, 43, 3, 5, 3, 2, 42, 6, 8, 7, 5, 30, 2, 2, 6, 4, 36, 1, 10, 8, 2, 51, 2, 2, 3, 5, 32, 4, 2, 6, 1, 31, 6, 5, 4, 3, 33, 5, 4, 5, 2, 20, 5, 1, 1, 7, 29, 1, 5, 4, 1, 34, 1, 3, 2, 3, 23, 3, 7, 9, 1, 33, 5, 3, 7, 1, 22, 1, 3, 4, 2, 32, 3, 3, 1, 4, 14, 2, 2, 4, 35, 3, 5, 3, 5, 11, 1, 2, 4, 5, 18, 2, 3, 3, 2, 21, 3, 3, 2, 15, 4, 6, 1, 1, 19, 2, 2, 3, 2, 26, 2, 2, 4, 1, 11, 2, 7, 3, 10, 2, 4, 3, 1, 8, 5, 1, 3, 2, 10, 1, 2, 2, 13, 2, 5, 2, 18, 1, 3, 1, 17, 6, 1, 1, 13, 4, 6, 1, 1, 18, 1, 3, 1, 11, 1, 1, 16, 4, 2, 9, 2, 1, 9, 1, 1, 1, 5, 1, 1, 7, 1, 1, 5, 3, 1, 5, 1, 1, 1, 1, 3, 2, 7, 4, 1, 5, 1, 1, 1, 5, 1, 1, 2, 1, 3, 1, 1, 1, 5, 1, 2, 1, 2, 2, 2, 5, 2, 1, 1, 3, 2, 1, 5, 1, 1, 1, 1, 4, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1
};
inline constexpr auto otherTourStartHistogramsAlias = make_alias_histogram_table(
    otherTourStartHistograms_elements,
    otherTourStartHistograms_counts,
    15, 30, 60, 120, 180, 238, 285, 318, 341
);

inline constexpr auto otherTourStartHistogramsSparseCumulative = make_sparse_histogram_table(
    otherTourStartHistograms_elements,
    otherTourStartHistograms_counts,
    15, 30, 60, 120, 180, 238, 285, 318, 341
);

inline constexpr auto otherTourStartHistogramsDenseCumulative = make_cumulative_histogram_table<625>(
    otherTourStartHistograms_elements,
    otherTourStartHistograms_counts,
    15, 30, 60, 120, 180, 238, 285, 318, 341
);

template<fastchoice::HistogramMethod Method>
constexpr auto selectotherTourHistograms() {
    if constexpr (Method == fastchoice::HistogramMethod::ALIAS) {
        return otherTourStartHistogramsAlias;
    } else if constexpr (Method == fastchoice::HistogramMethod::SPARSE_CUMULATIVE) {
        return otherTourStartHistogramsSparseCumulative;
    } else {
        return otherTourStartHistogramsDenseCumulative;
    }
}

inline constexpr auto otherTourstartHistograms =
    selectotherTourHistograms<fastchoice::other_tourstart_histogram_method>();