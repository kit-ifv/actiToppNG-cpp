#pragma once

#include <array>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

#include "enums/AgeCategory.hpp"

// Requires ActivityType (including ActivityType::HOME) from the domain model.
namespace mobility {
    using Index = std::uint32_t;
    inline constexpr Index invalid_index = std::numeric_limits<Index>::max();

    struct Range {
        Index begin = 0;
        Index end = 0;
        [[nodiscard]] constexpr Index size() const noexcept { return end - begin; }
        [[nodiscard]] constexpr bool empty() const noexcept { return begin == end; }
    };

    struct Activity {
        ActivityType type = ActivityType::HOME;
        int start = -1; // Minutes since midnight; assigned later.
        int duration = -1; // Minutes; assigned later.
    };

    struct TourView {
        Range activities; // Mobile activities only, excludes HOME intervals.
        Index main_activity = invalid_index;
        ActivityType purpose = ActivityType::HOME;
        Index ordinal = 0; // Position within the day, starting at zero.
    };

    struct DayView {
        Range activities; // Includes HOME intervals.
        Range tours; // Range into MobilityWeek::tours.
        Index main_tour = invalid_index;
        Index mobile_activity_count = 0;
        [[nodiscard]] bool mobile() const noexcept { return !tours.empty(); }
    };

    struct MobilityWeek {
        std::vector<Activity> activities; // Chronological, contiguous, seven days.
        std::vector<TourView> tours; // Chronological, flat.
        std::array<DayView, 7> days{};
    };

    // Only cheap counts/identities are retained while making structural choices.
    struct TourDraft {
        ActivityType main_type = ActivityType::HOME;
        Index predecessors = 0;
        Index successors = 0;
    };

    struct DayDraft {
        ActivityType main_type = ActivityType::HOME;
        Index predecessor_tours = 0;
        Index successor_tours = 0;
        Range tours; // Filled after the side-tour count passes.
        Index main_tour = invalid_index;

        [[nodiscard]] bool mobile() const noexcept {
            return main_type != ActivityType::HOME;
        }
    };

    struct MobilityDraft {
        std::array<DayDraft, 7> days{};
        std::vector<TourDraft> tours;
    };

    struct ActivityDayTracker {
        // Assumes ActivityType values are contiguous, starting at 0.
        std::array<std::uint8_t, 6> dayMasks{};

        void record(std::size_t day, ActivityType type) noexcept {
            if (type == ActivityType::HOME) return;
            dayMasks[static_cast<std::size_t>(type)] |=
                    static_cast<std::uint8_t>(1u << day);
        }

        [[nodiscard]]
        bool hasActivity(std::size_t day, ActivityType type) const noexcept {
            return (dayMasks[static_cast<std::size_t>(type)] &
                    (1u << day)) != 0;
        }

        [[nodiscard]]
        int countDays(ActivityType type) const noexcept {
            if (type == ActivityType::HOME) return 0;
            return std::popcount(
                static_cast<unsigned>(dayMasks[static_cast<std::size_t>(type)])
            );
        }

        [[nodiscard]]
        bool saturatedForNewDay(
            std::size_t day,
            ActivityType type,
            int weeklyLimit
        ) const noexcept {
            return !hasActivity(day, type) &&
                   countDays(type) >= weeklyLimit;
        }
    };

    // Models are supplied as a concrete Decisions type (no virtual dispatch required).
    // Required methods, in invocation order:
    //
    // ActivityType main_activity(day, draft, person, household, routine)
    // Index precursor_tours(day, draft, person, household, routine)
    // Index successor_tours(day, draft, person, household, routine)
    // ActivityType side_tour_purpose(day, ordinal, draft, person, household, routine)
    // Index precursor_activities(day, tourIndex, minimum, draft, person, household, routine)
    // Index successor_activities(day, tourIndex, minimum, predecessorCount,
    //                           draft, person, household, routine)
    // void secondary_activity_types(day, tourIndex, draft, person, household, routine,
    //                               std::span<ActivityType> preceding,
    //                               std::span<ActivityType> following,
    //                               const MobilityWeek& partialPlan)
    //
    // Side-tour and secondary-activity callbacks must reproduce the original utility
    // decisions, including their availability filters and RNG use.

    template<class Person, class Household, class WeekRoutine, class Decisions>
    [[nodiscard]] MobilityWeek generate_mobility_week(
        const Person &person,
        const Household &household,
        const WeekRoutine &routine,
        Decisions &decisions
    ) {
        MobilityDraft draft;

        // Step 2: all seven main activities first. Callbacks can inspect preceding days.
        for (std::size_t d = 0; d < 7; ++d) {
            draft.days[d].main_type = decisions.main_activity(
                d, draft, person, household, routine);
        }

        // Steps 3A and 3B: whole-week precursor pass before successor pass.
        // The draft contains previous-day selections on subsequent calls.
        for (std::size_t d = 0; d < 7; ++d) {
            if (draft.days[d].mobile()) {
                draft.days[d].predecessor_tours = decisions.precursor_tours(
                    d, draft, person, household, routine);
            }
        }
        for (std::size_t d = 0; d < 7; ++d) {
            if (draft.days[d].mobile()) {
                draft.days[d].successor_tours = decisions.successor_tours(
                    d, draft, person, household, routine);
            }
        }

        // Step 4: choose each side tour's main activity and establish chronological
        // tour order. No HOME or subordinate activity objects exist yet.
        Index total_tours = 0;
        for (const auto &day: draft.days) {
            if (day.mobile()) {
                total_tours += 1 + day.predecessor_tours + day.successor_tours;
            }
        }
        draft.tours.reserve(total_tours);

        for (std::size_t d = 0; d < 7; ++d) {
            auto &day = draft.days[d];
            day.tours.begin = static_cast<Index>(draft.tours.size());

            if (day.mobile()) {
                const Index tour_count = 1 + day.predecessor_tours + day.successor_tours;
                day.main_tour = day.tours.begin + day.predecessor_tours;

                for (Index ordinal = 0; ordinal < tour_count; ++ordinal) {
                    ActivityType type = ordinal == day.predecessor_tours
                                            ? day.main_type
                                            : decisions.side_tour_purpose(
                                                d, ordinal, draft, person, household, routine);
                    if (type == ActivityType::HOME) {
                        throw std::logic_error("Mobile tour cannot have HOME as its purpose");
                    }
                    draft.tours.push_back(TourDraft{type});
                }
            }
            day.tours.end = static_cast<Index>(draft.tours.size());
        }

        // Step 5: preserve the two-pass decision order within each day.
        for (std::size_t d = 0; d < 7; ++d) {
            const auto &day = draft.days[d];
            if (!day.mobile()) continue;

            // 5A: all predecessor counts first.
            for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                draft.tours[t].predecessors = decisions.precursor_activities(
                    d, t, draft, person, household, routine);
            }

            // 5B: successor counts, with the corresponding 5A result.
            for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                draft.tours[t].successors = decisions.successor_activities(
                    d, t, draft.tours[t].predecessors,
                    draft, person, household, routine);
            }
        }

        // Build EXACTLY ONE final chronological activity array. HOME entries are
        // induced, never selected by a choice model. Reserve exact capacity.
        Index total_activities = 0;
        for (const auto &day: draft.days) {
            if (!day.mobile()) {
                ++total_activities;
            } else {
                total_activities += day.tours.size() + 1; // HOME separators.
                for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                    const auto &tour = draft.tours[t];
                    total_activities += tour.predecessors + 1 + tour.successors;
                }
            }
        }

        MobilityWeek result;
        result.activities.reserve(total_activities);
        result.tours.reserve(draft.tours.size());

        for (std::size_t d = 0; d < 7; ++d) {
            const auto &day = draft.days[d];
            auto &output_day = result.days[d];
            output_day.activities.begin = static_cast<Index>(result.activities.size());
            output_day.tours.begin = static_cast<Index>(result.tours.size());

            if (!day.mobile()) {
                result.activities.push_back(Activity{ActivityType::HOME});
            } else {
                output_day.main_tour = day.main_tour;
                result.activities.push_back(Activity{ActivityType::HOME});

                for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                    const auto &tour = draft.tours[t];
                    TourView view;
                    view.activities.begin = static_cast<Index>(result.activities.size());
                    view.ordinal = t - day.tours.begin;
                    view.purpose = tour.main_type;

                    // Build activity slots in chronological order: -N...-1, 0, +1...+N.
                    for (Index i = 0; i < tour.predecessors; ++i)
                        result.activities.push_back(Activity{});
                    view.main_activity = static_cast<Index>(result.activities.size());
                    result.activities.push_back(Activity{tour.main_type});
                    for (Index i = 0; i < tour.successors; ++i)
                        result.activities.push_back(Activity{});

                    view.activities.end = static_cast<Index>(result.activities.size());
                    output_day.mobile_activity_count += view.activities.size();
                    result.tours.push_back(view);
                    result.activities.push_back(Activity{ActivityType::HOME});
                }
            }
            output_day.tours.end = static_cast<Index>(result.tours.size());
            output_day.activities.end = static_cast<Index>(result.activities.size());
        }

        // Secondary types: process days and tours chronologically,
        // as StandardImplementation does. Each callback writes to its final slots.
        std::vector<ActivityType> preceding;
        std::vector<ActivityType> following;
        for (std::size_t d = 0; d < 7; ++d) {
            const auto &day = draft.days[d];
            for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                const auto &tour = draft.tours[t];
                const auto &view = result.tours[t];
                auto *const base = result.activities.data();

                // Spans of ActivityType cannot be formed directly from interleaved
                // Activity records. Reuse two small type buffers across tours.
                preceding.assign(tour.predecessors, ActivityType::HOME);
                following.assign(tour.successors, ActivityType::HOME);

                decisions.secondary_activity_types(
                    d, t, draft, person, household, routine,
                    std::span<ActivityType>(preceding),
                    std::span<ActivityType>(following), result);

                for (Index i = 0; i < tour.predecessors; ++i) {
                    if (preceding[i] == ActivityType::HOME)
                        throw std::logic_error("Unassigned precursor activity type");
                    base[view.activities.begin + i].type = preceding[i];
                }
                for (Index i = 0; i < tour.successors; ++i) {
                    if (following[i] == ActivityType::HOME)
                        throw std::logic_error("Unassigned successor activity type");
                    base[view.main_activity + 1 + i].type = following[i];
                }
            }
        }

        assert(result.activities.size() == total_activities);
        return result;
    }
} // namespace mobility
