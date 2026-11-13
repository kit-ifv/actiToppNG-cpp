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

#include "week_routine.hpp"
#include "enums/AgeCategory.hpp"

// Requires ActivityType (including ActivityType::HOME) from the domain model.
namespace mobility {
    using Index = std::uint32_t;
    inline constexpr Index invalid_index = std::numeric_limits<Index>::max();

    struct ActivityTracker {
        static constexpr std::size_t TYPE_COUNT = 6;

        std::array<std::uint8_t, TYPE_COUNT> dayMasks{};
        std::array<std::uint16_t, TYPE_COUNT> activityCounts{};
        std::array<std::array<std::uint8_t, TYPE_COUNT>, 7> activitiesPerDay{};

        void record(const std::size_t day, ActivityType type) noexcept {
            assert(day < 7);
            assert(type != ActivityType::UNASSIGNED);
            if (type == ActivityType::HOME) return;
            // TODO i am not entirely certain that the kotlin implementation truly never checks against the amount of home, probably wont but not 100% sure

            const auto i = static_cast<std::size_t>(type);
            dayMasks[i] |= static_cast<std::uint8_t>(1u << day);
            ++activityCounts[i];
            ++activitiesPerDay[day][i];
        }

        [[nodiscard]]
        int countDays(ActivityType type) const noexcept {
            return std::popcount(
                static_cast<unsigned>(
                    dayMasks[static_cast<std::size_t>(type)]
                )
            );
        }

        [[nodiscard]]
        int countActivities(ActivityType type) const noexcept {
            return activityCounts[static_cast<std::size_t>(type)];
        }

        [[nodiscard]]
        int countDaysCategory(const ActivityType type) const noexcept {
            switch (const int days = countDays(type)) {
                case 0: return 0; // anzahl_arbeitstage0
                case 1: return 1; // anzahl_arbeitstage1
                case 5: return 2; // anzahl_arbeitstage5
                default: return 3; // OTHER
            }
        }

        [[nodiscard]]
        int countDaysActivityCategory(ActivityType type) const noexcept {
            const int n = countDays(type);
            return n >= 1 && n <= 6 ? n - 1 : 6;
        }

        [[nodiscard]]
        int countActivities(std::size_t day, ActivityType type) const noexcept {
            return activitiesPerDay[day][static_cast<std::size_t>(type)];
        }

        [[nodiscard]]
        int countActivitiesCategory(std::size_t day, ActivityType type) const noexcept {
            const int n = countActivities(day, type);
            return n >= 1 && n <= 6 ? n - 1 : 6;
        }

        [[nodiscard]]
        int countActivities(std::size_t day) const noexcept {
            int total = 0;
            for (auto count: activitiesPerDay[day])
                total += count;
            return total;
        }
    };

    struct Range {
        Index begin = 0;
        Index end = 0;
        [[nodiscard]] constexpr Index size() const noexcept { return end - begin; }
        [[nodiscard]] constexpr bool empty() const noexcept { return begin == end; }
    };

    struct Activity {
        ActivityType type = ActivityType::UNASSIGNED;
        int start = -1; // Minutes since midnight; assigned later.
        std::uint16_t duration = 1; // Minutes; assigned later, default is one, cannot exceed 10880
    };

    struct TourView {
        Range activities; // Mobile activities only, excludes HOME intervals.
        Index main_activity = invalid_index;
        ActivityType purpose = ActivityType::HOME;
        Index ordinal = 0; // Position within the day, starting at zero.

        [[nodiscard]]
        Index activityCount() const noexcept {
            return activities.size();
        }

        [[nodiscard]]
        Index preMainActivityCount() const noexcept {
            return main_activity - activities.begin;
        }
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
        ActivityTracker tracker;
        std::vector<std::uint16_t> tripDurations;

        int durationOfActivities(std::size_t dayIndex) const noexcept {
            const auto &day = days[dayIndex];

            int total = 0;

            for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                const auto &tour = tours[t];

                for (Index a = tour.activities.begin; a < tour.activities.end; ++a) {
                    total += activities[a].duration;
                }

                // HOME between tours belongs to the MovingDayPlan.
                // The final HOME links to the next day and is excluded.
                if (t + 1 < day.tours.end) {
                    total += activities[tour.activities.end].duration;
                }
            }

            return total;
        }
        [[nodiscard]]
        ActivityType mainActivityType(std::size_t day) const noexcept {
            return tours[days[day].main_tour].purpose;
        }
        [[nodiscard]]
        std::size_t durationOfActivitiesCategory(std::size_t dayIndex) const noexcept {
            const int minutes = durationOfActivities(dayIndex);

            if (minutes < 240 || minutes >= 840)
                return 5; // OTHER

            return static_cast<std::size_t>(minutes / 120 - 2);
        }

        [[nodiscard]]
        std::size_t previousTourEndCategory(Index tourIndex) const noexcept {
            const auto &tour = tours[tourIndex];

            assert(tour.activities.begin > 0);

            const int start =
                    activities[tour.activities.begin - 1].start;

            assert(start >= 0);

            const int hour = (start % 1440) / 60;

            return hour >= 12 && hour <= 18
                       ? static_cast<std::size_t>(hour - 12)
                       : 7; // OTHER
        }
        [[nodiscard]]
        int durationOfMainActivities(std::size_t dayIndex) const {
            const auto& day = days[dayIndex];

            int total = 0;
            for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                const auto& tour = tours[t];
                total += activities[tour.main_activity].duration;
            }
            return total;
        }
        [[nodiscard]]
        int durationOfTour(const Index tourIndex) const noexcept {
            const auto &tour = tours[tourIndex];

            int total = 0;
            for (Index a = tour.activities.begin; a < tour.activities.end; ++a) {
                total += activities[a].duration;
            }
            return total;
        }

        [[nodiscard]]
        std::size_t durationOfTourCategory(const Index tourIndex) const noexcept {
            const int category = durationOfTour(tourIndex) / 120;

            // Six explicit categories: 0–2h through 10–12h.
            return category < 6
                       ? static_cast<std::size_t>(category)
                       : 6; // OTHER
        }

        [[nodiscard]]
        bool durationBeforeMainTourIn1To120(std::size_t dayIndex) const noexcept {
            const auto &day = days[dayIndex];

            if (!day.mobile()) return false;

            int total = 0;

            for (Index t = day.tours.begin; t < day.main_tour; ++t) {
                const auto &tour = tours[t];

                // Sum all activity durations within this tour.
                for (Index a = tour.activities.begin; a < tour.activities.end; ++a) {
                    total += activities[a].duration;
                }

                // Trip from HOME to first activity.
                total += tripDurations[tour.activities.begin - 1];

                // Trip from last activity back to HOME.
                total += tripDurations[tour.activities.end - 1];
            }

            // Kotlin: in 1.minutes..<120.minutes
            return total >= 1 && total < 120;
        }

        [[nodiscard]]
        int daysWithPrecursorTours() const noexcept {
            int count = 0;

            for (const auto &day: days) {
                if (day.mobile() && day.tours.begin < day.main_tour)
                    ++count;
            }

            return count;
        }

        [[nodiscard]]
        int daysWithSuccessorTours() const noexcept {
            int count = 0;

            for (const auto &day: days) {
                if (day.mobile() && day.main_tour + 1 < day.tours.end)
                    ++count;
            }

            return count;
        }
    };

    // Only cheap counts/identities are retained while making structural choices.
    struct TourDraft {
        ActivityType purpose = ActivityType::HOME;
        Index predecessors = 0;
        Index successors = 0;
        Index ordinal = 0;

        [[nodiscard]]
        Index activityCount() const noexcept {
            return predecessors + 1 + successors;
        }

        [[nodiscard]]
        Index preMainActivityCount() const noexcept {
            return predecessors;
        }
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
        ActivityTracker tracker;

        [[nodiscard]]
        ActivityType mainActivityType(std::size_t day) const noexcept {
            return days[day].main_type;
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


    [[nodiscard]]
    inline int commute_duration(double distanceKm, ActivityType type) noexcept {
        if (distanceKm == 0.0)
            return 15;

        double speed;

        if (type == ActivityType::WORK) {
            if (distanceKm <= 5.0) speed = 16.0;
            else if (distanceKm <= 10.0) speed = 29.0;
            else if (distanceKm <= 20.0) speed = 38.0;
            else if (distanceKm <= 50.0) speed = 51.0;
            else speed = 67.0;
        } else if (type == ActivityType::EDUCATION) {
            if (distanceKm <= 5.0) speed = 12.0;
            else if (distanceKm <= 10.0) speed = 21.0;
            else if (distanceKm <= 20.0) speed = 28.0;
            else if (distanceKm <= 50.0) speed = 40.0;
            else speed = 55.0;
        } else {
            return 15;
        }

        // km / (km/h) -> minutes; minimum 1 minute.
        return std::max(1, static_cast<int>(std::round(distanceKm * 60.0 / speed)));
    }

    [[nodiscard]]
    inline int trip_duration(const Person &person, ActivityType type) noexcept {
        switch (type) {
            case ActivityType::WORK:
                return commute_duration(person.commutingDistanceWork, type);

            case ActivityType::EDUCATION:
                return commute_duration(person.commutingDistanceEducation, type);

            default:
                return 15;
        }
    }

    inline void load_trip_times(const Person &person, MobilityWeek &week) {
        assert(!week.activities.empty());

        // Every consecutive activity pair has one trip.
        week.tripDurations.assign(week.activities.size() - 1, 15);

        for (std::size_t d = 0; d < 7; ++d) {
            const auto &day = week.days[d];
            if (!day.mobile()) continue;

            const auto &firstTour = week.tours[day.tours.begin];
            const auto &lastTour = week.tours[day.tours.end - 1];

            const Index firstActivity = firstTour.activities.begin;
            const Index lastActivity = lastTour.activities.end - 1;

            assert(firstActivity > 0);
            assert(lastActivity < week.tripDurations.size());

            // Interday HOME -> first activity of the day.
            week.tripDurations[firstActivity - 1] =
                    static_cast<std::uint16_t>(
                        trip_duration(person, week.activities[firstActivity].type)
                    );

            // Last activity of the day -> interday HOME.
            week.tripDurations[lastActivity] =
                    static_cast<std::uint16_t>(
                        trip_duration(person, week.activities[lastActivity].type)
                    );
        }
    }

    template<class Decisions>
    [[nodiscard]] MobilityWeek generate_mobility_week(
        const Person &person,
        const Household &household,
        const WeekRoutine &routine,
        Decisions &decisions
    ) {
        MobilityDraft draft;

        /* Step 2: Generates the main activity for each day: Note - this does introduce side effects in the mobility
         * draft, such as incrementing counters. This means that changes, such as checking whether the number of
         * work or education days is met, can be checked via the draft, but also means that this step cannot be SIMD
         * if the logic of dependent generation steps remains.
         */
        for (std::size_t d = 0; d < 7; ++d) {
            auto main_activity = decisions.main_activity(
                d, draft, person, household, routine);
            draft.days[d].main_type = main_activity;
            draft.tracker.record(d, main_activity);
        }

        /* Step 3A: For Each day determine the number of precursor tours. The original code ran through each day in
         * order. Again introducing side effects, like keeping track of the number of generated tours, so that later
         * steps can take into account this number. Meaning that we need to store the number of predecessor tours.
         *
         */
        for (std::size_t d = 0; d < 7; ++d) {
            if (draft.days[d].mobile()) {
                draft.days[d].predecessor_tours = decisions.precursor_tours(
                    d, draft, person, household, routine);
            }
        }
        /* Step 3B: Determine the number of successor tours, potentially using the draft information for some shenanignas
         * (Up to the decisions implementation)
         */
        for (std::size_t d = 0; d < 7; ++d) {
            if (draft.days[d].mobile()) {
                draft.days[d].successor_tours = decisions.successor_tours(
                    d, draft, person, household, routine);
            }
        }

        /*
         * We track the amount of tours in our draft: Each mobile day contributes 1 Main tour & the number of
         * predecessor and successor tours which were rolled before. That allows us to reserve the tour vector
         * to the amount of tours that we expect.
         */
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
                /* Update the index of the main tour, because there could be predecessors, and thus the index must
                 * be correctly updated.
                 */

                day.main_tour = day.tours.begin + day.predecessor_tours;

                for (Index ordinal = 0; ordinal < tour_count; ++ordinal) {
                    const bool isMainTour = ordinal == day.predecessor_tours;

                    const ActivityType type = isMainTour
                                                  ? day.main_type
                                                  : decisions.side_tour_purpose(
                                                      d, ordinal, draft, person, household, routine);

                    assert(type != ActivityType::HOME);

                    if (!isMainTour) {
                        draft.tracker.record(d, type);
                    }

                    draft.tours.push_back(TourDraft{
                        .purpose = type,
                        .ordinal = ordinal
                    }); // Rememeber to also push back the main tour
                }
            }
            /* This feels weird, using twice the same logic to determine begin & end works, but needs the insight
             * that the tours vector is going to increment in the loop above, i think it would be better if the tour
             * count were calculated outside of the if block, setting the tour count to 0 for immobile days & setting
             * because the variables are all there already.
             */

            day.tours.end = static_cast<Index>(draft.tours.size());
        }

        // Step 5: preserve the two-pass decision order within each day.
        for (std::size_t d = 0; d < 7; ++d) {
            const auto &day = draft.days[d];
            if (!day.mobile()) continue;

            // 5A: all predecessor counts first.

            /* Ok this needs a bit of insight for an external user, because predecessors and successors are overloaded
             * terms in this general structures. These are not the amount of predecessor tours BUT The amount of
             * predecessor activities within a tour (main tour included)
             */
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
        // induced, never selected by a choice model.  TODO i am not entirely sure i agree with that description: The main activity model theoretically generates HOME Activities, from my understanding it just causes the index stuff to create an empty span?
        Index total_activities = 1; // One initial HOME

        for (const auto &day: draft.days) {
            if (!day.mobile()) continue;

            total_activities += day.tours.size();
            // HOME after each tour implicitly added because size is +1 larger than the amount of activities in the tour

            for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                const auto &tour = draft.tours[t];
                total_activities += tour.predecessors + 1 + tour.successors;
            }
        }
        MobilityWeek result;
        result.activities.reserve(total_activities);
        result.tours.reserve(draft.tours.size());

        // One initial HOME for the entire week.
        result.activities.push_back(Activity{ActivityType::HOME});

        for (std::size_t d = 0; d < 7; ++d) {
            const auto &day = draft.days[d];
            auto &[activities, tours, main_tour, mobile_activity_count] = result.days[d];

            // Adjacent days share the same HOME activity. TODO i dont understand why, but maybe it makes sense
            // TODO can the activities.end perhaps be lifted to here, otherwise it feels a bit naked having a massive loop between these two
            activities.begin =
                    static_cast<Index>(result.activities.size() - 1);

            tours.begin =
                    static_cast<Index>(result.tours.size());

            if (day.mobile()) {
                main_tour = day.main_tour;

                for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                    const auto &tour = draft.tours[t];

                    TourView view;
                    view.activities.begin =
                            static_cast<Index>(result.activities.size());
                    view.ordinal = t - day.tours.begin;
                    view.purpose = tour.purpose;

                    // Predecessor activities
                    for (Index i = 0; i < tour.predecessors; ++i) {
                        result.activities.push_back(Activity{});
                    }

                    // Main activity
                    view.main_activity =
                            static_cast<Index>(result.activities.size());

                    result.activities.push_back(Activity{tour.purpose});

                    // Successor activities
                    for (Index i = 0; i < tour.successors; ++i) {
                        result.activities.push_back(Activity{});
                    }

                    view.activities.end =
                            static_cast<Index>(result.activities.size());

                    mobile_activity_count += view.activities.size();

                    result.tours.push_back(view);

                    // One HOME separator after each tour.
                    result.activities.push_back(Activity{ActivityType::HOME});
                }
            }

            tours.end =
                    static_cast<Index>(result.tours.size());

            activities.end =
                    static_cast<Index>(result.activities.size());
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

                preceding.assign(tour.predecessors, ActivityType::UNASSIGNED);
                following.assign(tour.successors, ActivityType::UNASSIGNED);

                decisions.secondary_activity_types(
                    d, t, draft, person, household, routine,
                    std::span<ActivityType>(preceding),
                    std::span<ActivityType>(following),
                    result
                );

                for (Index i = 0; i < tour.predecessors; ++i) {
                    const auto type = preceding[i];

                    assert(type != ActivityType::UNASSIGNED);
                    assert(type != ActivityType::HOME);

                    result.activities[view.activities.begin + i].type = type;
                    draft.tracker.record(d, type);
                }

                for (Index i = 0; i < tour.successors; ++i) {
                    const auto type = following[i];

                    assert(type != ActivityType::UNASSIGNED);
                    assert(type != ActivityType::HOME);

                    result.activities[view.main_activity + 1 + i].type = type;
                    draft.tracker.record(d, type);
                }
            }
        }

        // After all activity types have been assigned:
        result.tracker = draft.tracker;

        assert(result.activities.size() == total_activities);
        load_trip_times(person, result);

        return result;
    }
} // namespace mobility
