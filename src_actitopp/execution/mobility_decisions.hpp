#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <random>
#include <span>
#include <stdexcept>

#include "fastchoice/choice_model.hpp"
#include "mobilitystructure/activity_main_utility.hpp"
#include "mobilitystructure/activity_side_utility.hpp"
#include "mobilitystructure/activity_tourmain_utility.hpp"
#include "mobilitystructure/maintour_precursoramount_utility.hpp"
#include "mobilitystructure/maintour_successoramount_utility.hpp"
#include "mobilitystructure/sidetour_precursor_amount_utility.hpp"
#include "mobilitystructure/sidetour_successor_amount_utility.hpp"

// Integration scaffold: utility class identifiers and model argument lists below
// must be checked against the actual generated headers. In particular, the
// generator currently supplies MobilityDraft here, not MobilityWeek.
namespace mobility {
    template<std::uniform_random_bit_generator RNG>
    struct MobilityDecisions {
        RNG &rng;

        explicit MobilityDecisions(RNG &rng) : rng(rng) {
        }

        ActivityType main_activity(
            const DayDraft &day, const MobilityDraft &draft, const Person &person,
            const Household &household, const WeekRoutine &routine
        ) {
            static const auto model = make_logit_choice_model(MainActivityUtility{});

            const bool workSaturated =
                    person.isAnywayEmployed() &&
                    draft.tracker.countDays(ActivityType::WORK) >=
                    routine.amountOfWorkingDays;

            const bool educationSaturated =
                    person.isInEducation() &&
                    draft.tracker.countDays(ActivityType::EDUCATION) >=
                    routine.amountOfEducationDays;
            const std::size_t from = workSaturated ? 1 : 0;
            const std::size_t to = educationSaturated ? 5 : 6;
            return as_activity(model.select(rng, from, to, person, household, routine, draft, day));
        }

        Index precursor_tours(
            const DayDraft &day, const MobilityDraft &draft, const Person &person,
            const Household &household, const WeekRoutine &routine
        ) {
            static const auto model = make_logit_choice_model(MainTourPrecursorAmountUtility{});
            const int maximum = routine.averageAmountOfTours >= 1 &&
                                routine.averageAmountOfTours <= 2
                                    ? routine.averageAmountOfTours
                                    : 5; // Model's maximum alternative
            return static_cast<Index>(model.select(rng, 0, maximum + 1, person, routine, draft, day));
        }

        Index successor_tours(
            const DayDraft &day, const MobilityDraft &draft, const Person &person,
            const Household &household, const WeekRoutine &routine
        ) {
            static const auto model = make_logit_choice_model(MainTourSuccessorAmountUtility{});

            const int maximum = routine.averageAmountOfTours >= 1 &&
                                routine.averageAmountOfTours <= 2
                                    ? routine.averageAmountOfTours
                                    : 5; // Model's maximum alternative

            return static_cast<Index>(model.select(rng, 0, maximum + 1, person, household, routine, draft, day));
        }

        ActivityType side_tour_purpose(
            const DayDraft &day, const TourDraft &tour, const MobilityDraft &draft,
            const Person &person, const Household &household,
            const WeekRoutine &routine
        ) {
            static const auto model =
                   make_logit_choice_model(SideTourMainActivityUtility{});

            const auto& tracker = draft.tracker;

            const bool excludeWork =
                !person.isAllowedToWork ||
                (tracker.countDays(ActivityType::WORK) >= routine.amountOfWorkingDays &&
                 tracker.activitiesPerDay[day.index][static_cast<std::size_t>(ActivityType::WORK)] == 0);

            const bool excludeEducation =
                tracker.countDays(ActivityType::EDUCATION) >= routine.amountOfEducationDays &&
                tracker.activitiesPerDay[day.index][static_cast<std::size_t>(ActivityType::EDUCATION)] == 0;

            const std::size_t from = excludeWork ? 1 : 0;
            const std::size_t to = excludeEducation ? 4 : 5;

            return as_outofhome_activity(
                model.select(rng, from, to, person, draft, routine, tour, day)
            );
        }

        Index precursor_activities(
            const DayDraft &day, const TourDraft &tour, const Person &person, const WeekRoutine &routine, int minimum_amount
        ) {
            static const auto model = make_logit_choice_model(SideTourPrecursorUtility{});
            return static_cast<Index>(model.select(rng, minimum_amount, 6, person, routine, tour, day));
        }


        Index successor_activities(
            const DayDraft &day, const TourDraft &tour,
            const Person &person, const Household &household, const WeekRoutine &routine, int minimum_amount
        ) {
            static const auto model = make_logit_choice_model(SideTourSuccessorAmountUtility{});
            return static_cast<Index>(model.select(rng, minimum_amount, 6, person, routine, tour, day));
        }


        void secondary_activity_types(
            const DayDraft &day, const TourDraft &tour, const MobilityDraft &draft,
            const Person &person, const Household &household, const WeekRoutine &routine,
            std::span<ActivityType> preceding, std::span<ActivityType> following,
            const MobilityWeek &week
        ) {
            static const auto model = make_logit_choice_model(SideActivityTypeUtility{});

            const auto& tracker = draft.tracker;

            const bool excludeWork =
                !person.isAllowedToWork ||
                (tracker.countDays(ActivityType::WORK) >= routine.amountOfWorkingDays &&
                 tracker.activitiesPerDay[day.index][static_cast<std::size_t>(ActivityType::WORK)] == 0);

            const bool excludeEducation =
                tracker.countDays(ActivityType::EDUCATION) >= routine.amountOfEducationDays &&
                tracker.activitiesPerDay[day.index][static_cast<std::size_t>(ActivityType::EDUCATION)] == 0;

            const std::size_t from = excludeWork ? 1 : 0;
            const std::size_t to = excludeEducation ? 4 : 5;
            for (auto &type: preceding) {
                type = as_outofhome_activity(model.select(rng,from ,to,  draft, true, tour, day));
                if (type == ActivityType::HOME || type == ActivityType::UNASSIGNED)
                    throw std::runtime_error("Invalid secondary activity type");
            }
            for (auto &type: following) {
                auto alternative = model.select(rng, from, to, draft, false, tour, day);
                type = as_outofhome_activity(alternative);
                if (type == ActivityType::HOME || type == ActivityType::UNASSIGNED)
                    throw std::runtime_error("Invalid secondary activity type");
            }
        }

    private:
        template<class Alternative>
        static ActivityType as_activity(Alternative alternative) {
            const auto result = static_cast<ActivityType>(alternative);
            if (result == ActivityType::UNASSIGNED)
                throw std::runtime_error("Unassigned activity selected");
            return result;
        }

        template<class Alternative>
        static ActivityType as_outofhome_activity(Alternative alternative) {
            const auto index = static_cast<int>(alternative);
            return static_cast<ActivityType>(index >= 4 ? index + 1 : index);
        }
    };
} // namespace mobility
