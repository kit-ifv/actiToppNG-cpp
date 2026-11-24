#pragma once

#include <array>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

#include "week_routine.hpp"
#include "enums/AgeCategory.hpp"


// Requires ActivityType (including ActivityType::HOME) from the domain model.
namespace mobility {
    struct MobilityWeek;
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

        void unrecord(const size_t day, ActivityType type) noexcept {
            assert(day < 7);
            assert(type != ActivityType::UNASSIGNED);
            if (type == ActivityType::HOME) return;
            const auto i = static_cast<std::size_t>(type);
            dayMasks[i] |= static_cast<std::uint8_t>(1u << day);
            --activityCounts[i];
            --activitiesPerDay[day][i];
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
        static constexpr int UNSET_START = -1;
        ActivityType type = ActivityType::UNASSIGNED;
        int start = UNSET_START; // Minutes since midnight, or UNSET_START.
        std::uint16_t duration = 1; // Minutes; assigned later, default is one, cannot exceed 10880

        [[nodiscard]]
        bool hasStart() const noexcept {
            return start != UNSET_START;
        }
    };

    struct TourView {
        std::span<Activity> activities;
        Activity* preceding_home = nullptr;
        Index main_activity = invalid_index;
        Index ordinal = 0; // Position within the day, starting at zero.

        [[nodiscard]] std::size_t previousTourEndCategory() const noexcept {
            assert(preceding_home != nullptr);

            const int start = preceding_home->start;
            assert(start >= 0);

            const int hour = (start % 1440) / 60;
            return hour >= 12 && hour <= 18
                       ? static_cast<std::size_t>(hour - 12)
                       : 7;

        }

        [[nodiscard]]
        Activity &mainActivity() const noexcept {
            return activities[main_activity];
        }

        [[nodiscard]]
        ActivityType purpose() const noexcept {
            return mainActivity().type;
        }

        [[nodiscard]]
        Index activityCount() const noexcept {
            return static_cast<Index>(activities.size());
        }

        [[nodiscard]]
        Index preMainActivityCount() const noexcept {
            return main_activity;
        }

        [[nodiscard]]
        Index postMainActivityCount() const noexcept {
            return static_cast<Index>(activities.size()) - main_activity - 1;
        }

        [[nodiscard]]
        std::size_t activityCountCategory() const noexcept {
            const auto n = activities.size();
            return n >= 1 && n <= 4 ? n - 1 : 4;
        }

        [[nodiscard]]
        int duration() const noexcept {
            int total = 0;
            for (const auto &activity: activities)
                total += activity.duration;

            return total;
        }

        [[nodiscard]]
        std::size_t durationCategory() const noexcept {
            const int category = duration() / 120;

            return category >= 0 && category < 6
                       ? static_cast<std::size_t>(category)
                       : 6; // OTHER
        }
    };

    struct DayView {
        std::span<Activity> activities; // Includes HOME intervals.
        std::span<TourView> tours;
        std::size_t index = 0;
        Index main_tour = invalid_index; // Local index within tours.
        Index mobile_activity_count = 0;
        int unassigned_minutes = 1440; // Keeps track of how much time during the day has not yet been spent

        explicit DayView(std::size_t index) : index(index) {
        }

        void assignDuration(Activity &activity, int duration) {
            duration = std::clamp(
                duration,
                1,
                static_cast<int>(activity.duration) + unassigned_minutes
            );
            const int additional = duration - activity.duration;

            assert(duration >= 1);
            assert(additional <= unassigned_minutes);

            unassigned_minutes -= additional;
            activity.duration = duration;
        }

        [[nodiscard]]
        bool mobile() const noexcept {
            return !tours.empty();
        }

        [[nodiscard]]
        TourView &mainTour() const noexcept {
            assert(mobile());
            assert(main_tour < tours.size());
            return tours[main_tour];
        }

        [[nodiscard]]
        int requiredDuration(
            const MobilityWeek &week,
            std::size_t from_index,
            std::size_t to_index
        ) const noexcept;
    };

    struct MobilityWeek {
        MobilityWeek() = default;

        MobilityWeek(const MobilityWeek &) = delete;

        MobilityWeek &operator=(const MobilityWeek &) = delete;

        MobilityWeek(MobilityWeek &&) noexcept = default;

        MobilityWeek &operator=(MobilityWeek &&) noexcept = default;

        std::vector<Activity> activities; // Chronological, contiguous, seven days. Size does not change. Ever.
        std::vector<TourView> tours; // Chronological, flat.
        std::array<DayView, 7> days{
            DayView{0}, DayView{1}, DayView{2},
            DayView{3}, DayView{4}, DayView{5}, DayView{6}
        };
        ActivityTracker tracker; // There will never be new activities, therefore the object shoulde be const.
        std::vector<std::uint16_t> tripDurations;


        [[nodiscard]]
        int tripDurationsOfDay(const DayView &day) const noexcept {
            if (day.activities.empty())
                return 0;

            const auto first = static_cast<std::size_t>(
                day.activities.data() - activities.data()
            );
            const auto last = first + day.activities.size() - 1;

            return std::accumulate(
                tripDurations.begin() + first,
                tripDurations.begin() + last,
                0
            );
        }

        [[nodiscard]]
        int tripDurationsOfDay(const size_t index) const noexcept {
            assert(index < days.size());
            return tripDurationsOfDay(days[index]);
        }

        [[nodiscard]]
        int durationOfActivities(const std::size_t dayIndex) const noexcept {
            const auto &day = days[dayIndex];
            int total = 0;
            for (const auto &tour: day.tours) {
                total += std::accumulate(
                    tour.activities.begin(),
                    tour.activities.end(),
                    0,
                    [](int sum, const Activity &activity) {
                        return sum + activity.duration;
                    }
                );
            }


            return total;
        }

        [[nodiscard]]
        ActivityType mainActivityType(const std::size_t day) const noexcept {
            return days[day].mainTour().purpose();
        }

        [[nodiscard]]
        std::size_t durationOfActivitiesCategory(const std::size_t dayIndex) const noexcept {
            const int minutes = durationOfActivities(dayIndex);

            if (minutes < 240 || minutes >= 840)
                return 5; // OTHER

            return static_cast<std::size_t>(minutes / 120 - 2);
        }

        [[nodiscard]]
        std::size_t previousTourEndCategory(Index tourIndex) const noexcept {
            const auto &tour = tours[tourIndex];

            assert(!tour.activities.empty());

            const Activity *first = tour.activities.data();

            // The preceding HOME activity must exist.
            assert(first > activities.data());

            const int start = (first - 1)->start;

            assert(start >= 0);

            const int hour = (start % 1440) / 60;

            return hour >= 12 && hour <= 18
                       ? static_cast<std::size_t>(hour - 12)
                       : 7; // OTHER
        }

        [[nodiscard]]
        int durationOfMainActivities(std::size_t dayIndex) const {
            const auto &day = days[dayIndex];

            int total = 0;
            total += std::accumulate(
                day.tours.begin(), day.tours.end(), 0,
                [](const int sum, const TourView &tour_view) {
                    return sum + tour_view.mainActivity().duration;
                });

            return total;
        }

        [[nodiscard]]
        std::size_t durationOfMainActivitiesCategory(std::size_t dayIndex) const {
            const int minutes = durationOfMainActivities(dayIndex);

            if (minutes < 240)
                return 6; // OTHER

            if (minutes > 840)
                return 5; // Over 14 hours

            return static_cast<std::size_t>(minutes / 120 - 2);
        }

        [[nodiscard]]
        int durationOfTour(const Index tourIndex) const noexcept {
            const auto &tour = tours[tourIndex];

            int total = 0;
            total += std::accumulate(
                tour.activities.begin(), tour.activities.end(),
                0, [](const int start, const Activity &activity) {
                    return start + activity.duration;
                });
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

            for (std::size_t t = 0; t < day.main_tour; ++t) {
                const auto &tour = day.tours[t];

                for (const auto &activity: tour.activities) {
                    total += activity.duration;
                }

                // Trip from HOME to first activity.
                const auto first = tour.activities.data();
                total += tripDurations[first - activities.data() - 1];

                // Trip from last activity back to HOME.
                const auto last = first + tour.activities.size();
                total += tripDurations[last - activities.data() - 1];
            }

            return total >= 1 && total < 120;
        }

        [[nodiscard]]
        int daysWithPrecursorTours() const noexcept {
            int count = 0;

            for (const auto &day: days) {
                if (day.mobile() && day.main_tour > 0)
                    ++count;
            }

            return count;
        }

        [[nodiscard]]
        int daysWithSuccessorTours() const noexcept {
            int count = 0;

            for (const auto &day: days) {
                if (day.mobile() && day.main_tour + 1 < day.tours.size())
                    ++count;
            }

            return count;
        }

        [[nodiscard]]
        int requiredDuration(const size_t from, const size_t to) const noexcept {
            assert(from <= to && to <= activities.size());

            int total = 0;

            for (std::size_t i = from; i < to; ++i) {
                total += activities[i].duration;
            }

            for (std::size_t i = from; i < to - 1; ++i)
                total += tripDurations[i];

            return total;
        }
    };

    inline int DayView::requiredDuration(
        const MobilityWeek &week,
        std::size_t from,
        std::size_t to
    ) const noexcept {
        assert(from <= to && to <= activities.size());

        int total = 0;

        for (std::size_t i = from; i < to; ++i) {
            const auto &activity = activities[i];
            total += activity.duration;

            const auto index = static_cast<std::size_t>(
                &activity - week.activities.data()
            );

            if (index < week.tripDurations.size())
                total += week.tripDurations[index];
        }

        return total;
    }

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
        explicit DayDraft(std::size_t index) : index(index) {
        }

        ActivityType main_type = ActivityType::HOME;
        Index predecessor_tours = 0;
        Index successor_tours = 0;
        Range tours; // Filled after the side-tour count passes.
        Index main_tour = invalid_index;
        std::size_t index = -1;

        [[nodiscard]] bool mobile() const noexcept {
            return main_type != ActivityType::HOME;
        }
    };

    struct MobilityDraft {
        std::array<DayDraft, 7> days{
            DayDraft{0}, DayDraft{1}, DayDraft{2},
            DayDraft{3}, DayDraft{4}, DayDraft{5}, DayDraft{6}
        };
        std::vector<TourDraft> tours;
        ActivityTracker tracker;

        [[nodiscard]]
        ActivityType mainActivityType(std::size_t day) const noexcept {
            return days[day].main_type;
        }

        [[nodiscard]]
        int numActivities() const noexcept {
            int total_activities = 1; // One initial HOME

            for (const auto &day: days) {
                if (!day.mobile()) continue;

                total_activities += day.tours.size();
                // HOME after each tour implicitly added because size is +1 larger than the amount of activities in the tour

                for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                    const auto &tour = tours[t];
                    total_activities += tour.predecessors + 1 + tour.successors;
                }
            }
            return total_activities;
        }

        [[nodiscard]]
        Index currentTourCount() const noexcept {
            Index total = 0;

            for (const auto &day: days) {
                if (day.mobile()) {
                    total += 1 + day.predecessor_tours + day.successor_tours;
                }
            }

            return total;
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

        week.tripDurations.assign(week.activities.size() - 1, 15);

        for (const auto &day: week.days) {
            if (!day.mobile()) continue;

            const auto &firstTour = day.tours.front();
            const auto &lastTour = day.tours.back();

            const auto &firstActivity = firstTour.activities.front();
            const auto &lastActivity = lastTour.activities.back();

            const auto firstIndex = static_cast<std::size_t>(
                &firstActivity - week.activities.data()
            );

            const auto lastIndex = static_cast<std::size_t>(
                &lastActivity - week.activities.data()
            );

            assert(firstIndex > 0);
            assert(lastIndex < week.tripDurations.size());

            // Interday HOME -> first activity of the day.
            week.tripDurations[firstIndex - 1] =
                    static_cast<std::uint16_t>(
                        trip_duration(person, firstActivity.type)
                    );

            // Last activity of the day -> interday HOME.
            week.tripDurations[lastIndex] =
                    static_cast<std::uint16_t>(
                        trip_duration(person, lastActivity.type)
                    );
        }
    }

    template<class Decisions>
    [[nodiscard]]
    MobilityWeek build_mobility_week(
        MobilityDraft &draft,
        const Person &person,
        const Household &household,
        const WeekRoutine &routine,
        Decisions &decisions
    ) {
        std::size_t total_activities = draft.numActivities();
        std::size_t total_tours = draft.currentTourCount();
        MobilityWeek result;
        result.activities.reserve(total_activities);
        result.tours.reserve(draft.tours.size());

        // One initial HOME for the entire week.
        result.activities.push_back(Activity{ActivityType::HOME});
        // Temporary offsets used only during construction.
        std::vector<std::pair<Index, Index> > tourActivityRanges;
        std::array<std::pair<Index, Index>, 7> dayActivityRanges;
        std::array<std::pair<Index, Index>, 7> dayTourRanges;

        tourActivityRanges.reserve(total_tours);

        for (std::size_t d = 0; d < 7; ++d) {
            const auto &day = draft.days[d];
            auto &view = result.days[d];

            // Adjacent days share the boundary HOME activity.
            const auto activityBegin =
                    static_cast<Index>(result.activities.size() - 1);

            const auto tourBegin =
                    static_cast<Index>(result.tours.size());

            view.mobile_activity_count = 0;
            view.main_tour = day.mobile()
                                 ? day.main_tour - day.tours.begin
                                 : invalid_index;

            if (day.mobile()) {
                for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                    const auto &tour = draft.tours[t];

                    const Index begin =
                            static_cast<Index>(result.activities.size());

                    // Predecessor activities
                    for (Index i = 0; i < tour.predecessors; ++i) {
                        result.activities.push_back(Activity{});
                    }

                    // Main activity
                    result.activities.push_back(Activity{tour.purpose});

                    // Successor activities
                    for (Index i = 0; i < tour.successors; ++i) {
                        result.activities.push_back(Activity{});
                    }

                    const Index end =
                            static_cast<Index>(result.activities.size());

                    TourView tourView{};
                    tourView.main_activity = tour.predecessors;
                    tourView.ordinal = t - day.tours.begin;

                    result.tours.push_back(tourView);
                    tourActivityRanges.emplace_back(begin, end);

                    view.mobile_activity_count += end - begin;

                    // HOME after each tour.
                    result.activities.push_back(Activity{ActivityType::HOME});
                }
            }

            dayTourRanges[d] = {
                tourBegin,
                static_cast<Index>(result.tours.size())
            };

            dayActivityRanges[d] = {
                activityBegin,
                static_cast<Index>(result.activities.size())
            };
        }

        // All vectors have their final sizes now.
        // No more push_back() or resize() on either vector.

        for (std::size_t t = 0; t < result.tours.size(); ++t) {
            const auto [begin, end] = tourActivityRanges[t];

            result.tours[t].activities = std::span<Activity>(
                result.activities.data() + begin,
                end - begin
            );
        }

        for (std::size_t d = 0; d < 7; ++d) {
            const auto [activityBegin, activityEnd] = dayActivityRanges[d];
            const auto [tourBegin, tourEnd] = dayTourRanges[d];

            auto &day = result.days[d];

            day.activities = std::span<Activity>(
                result.activities.data() + activityBegin,
                activityEnd - activityBegin
            );

            day.tours = std::span<TourView>(
                result.tours.data() + tourBegin,
                tourEnd - tourBegin
            );
            for (auto& tour : day.tours) {
                auto* first = tour.activities.data();

                assert(!tour.activities.empty());
                assert(first > day.activities.data());

                tour.preceding_home = first - 1;
                assert(tour.preceding_home->type == ActivityType::HOME);
            }
        }
        // Secondary types: process days and tours chronologically,
        // as StandardImplementation does. Each callback writes to its final slots.
        std::vector<ActivityType> preceding;
        std::vector<ActivityType> following;

        for (const auto &day: draft.days) {
            const std::size_t d = day.index;

            for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                const auto &tour = draft.tours[t];
                auto &view = result.tours[t];

                preceding.assign(tour.predecessors, ActivityType::UNASSIGNED);
                following.assign(tour.successors, ActivityType::UNASSIGNED);

                decisions.secondary_activity_types(
                    day, tour, draft, person, household, routine,
                    std::span<ActivityType>(preceding),
                    std::span<ActivityType>(following),
                    result
                );

                for (Index i = 0; i < tour.predecessors; ++i) {
                    const auto type = preceding[i];

                    assert(type != ActivityType::UNASSIGNED);
                    assert(type != ActivityType::HOME);

                    view.activities[i].type = type;
                    draft.tracker.record(d, type);
                }

                for (Index i = 0; i < tour.successors; ++i) {
                    const auto type = following[i];

                    assert(type != ActivityType::UNASSIGNED);
                    assert(type != ActivityType::HOME);

                    view.activities[view.main_activity + 1 + i].type = type;
                    draft.tracker.record(d, type);
                }
            }
        }

        // After all activity types have been assigned:
        result.tracker = draft.tracker;

        assert(result.activities.size() == total_activities);
        load_trip_times(person, result);
        for (std::size_t i = 0; i < result.days.size(); ++i) {
            auto &day_view = result.days[i];
            day_view.index = i;
            // Counts both home activities. I think that is ok, they are only one minute long anyways.
            day_view.unassigned_minutes = 1440 - (day_view.activities.size() * 1 + result.tripDurationsOfDay(i));
        }


        return result;
    }


    struct DayAmountTracker {
        int remainingPlacements;
        int counter;

        explicit DayAmountTracker(const DayDraft &day, int minimumRequiredActivities = 0)
            : remainingPlacements(minimumRequiredActivities - static_cast<int>(day.tours.size())),
              counter(2 * static_cast<int>(day.tours.size())) {
        }

        [[nodiscard]]
        int minimum() const noexcept {
            return std::max(0, remainingPlacements / counter);
        }

        void record(int amount) noexcept {
            remainingPlacements -= amount;
            --counter;
        }
    };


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
                draft.days[d], draft, person, household, routine);
            draft.days[d].main_type = main_activity;
            draft.tracker.record(d, main_activity);
        }

        /* Step 3A: For Each day determine the number of precursor tours. The original code ran through each day in
         * order. Again introducing side effects, like keeping track of the number of generated tours, so that later
         * steps can take into account this number. Meaning that we need to store the number of predecessor tours.
         *
         */
        for (std::size_t d = 0; d < 7; ++d) {
            if (auto& day_draft = draft.days[d]; day_draft.mobile()) {
                auto precursor_tours = decisions.precursor_tours(
                    day_draft, draft, person, household, routine);
                day_draft.predecessor_tours = precursor_tours;
            }
        }
        /* Step 3B: Determine the number of successor tours, potentially using the draft information for some shenanignas
         * (Up to the decisions implementation)
         */
        for (std::size_t d = 0; d < 7; ++d) {
            if (auto& day_draft = draft.days[d]; day_draft.mobile()) {
                auto successor_tours = decisions.successor_tours(
                    day_draft, draft, person, household, routine);
                day_draft.successor_tours = successor_tours;
            }
        }

        /*
         * We track the amount of tours in our draft: Each mobile day contributes 1 Main tour & the number of
         * predecessor and successor tours which were rolled before. That allows us to reserve the tour vector
         * to the amount of tours that we expect.
         */
        draft.tours.resize(draft.currentTourCount());
        Index absolute_tour_index = 0;

        for (auto &day: draft.days) {
            day.tours.begin = absolute_tour_index;
            day.tours.end = absolute_tour_index;

            if (!day.mobile())
                continue;

            const Index tour_count =
                    1 + day.predecessor_tours + day.successor_tours;


            day.tours.end = absolute_tour_index + tour_count;
            day.main_tour = day.tours.begin + day.predecessor_tours;

            for (; absolute_tour_index < day.tours.end; ++absolute_tour_index) {
                auto &tour = draft.tours[absolute_tour_index];

                const bool isMainTour =
                        absolute_tour_index == day.main_tour;

                const Index ordinal =
                        absolute_tour_index - day.tours.begin;

                tour.ordinal = ordinal;

                const ActivityType type = isMainTour
                                              ? day.main_type
                                              : decisions.side_tour_purpose(
                                                  day, tour, draft, person, household, routine
                                              );

                assert(type != ActivityType::HOME);
                assert(type != ActivityType::UNASSIGNED);

                if (!isMainTour) {
                    draft.tracker.record(day.index, type);
                }
                draft.tours[absolute_tour_index].purpose = type;
            }
        }

        // Step 5: preserve the two-pass decision order within each day.
        for (const auto &day: draft.days) {
            if (!day.mobile()) continue;
            DayAmountTracker tracker(day);
            // 5A: Predecessor activity counts for every tour.
            for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                auto &tour = draft.tours[t];

                tour.predecessors = decisions.precursor_activities(
                    day, tour, person, routine, tracker.minimum()
                );
            }

            // 5B: Successor activity counts, using the results from 5A.
            for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                auto &tour = draft.tours[t];

                tour.successors = decisions.successor_activities(
                    day, tour, person, household, routine, tracker.minimum()
                );
            }
        }

        return build_mobility_week(draft, person, household, routine, decisions);
    }
} // namespace mobility
