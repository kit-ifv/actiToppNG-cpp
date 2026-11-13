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

struct MobilityDecisions {
    std::mt19937 rng{std::random_device{}()};

    template<class Draft>
    ActivityType main_activity(
        std::size_t day, const Draft& draft, const Person& person,
        const Household& household, const WeekRoutine& routine
    ) {
        static const auto model = make_logit_choice_model(MainActivityUtility{});
        return as_activity(model.select(rng, person, household, routine, draft, day));
    }

    template<class Draft>
    Index precursor_tours(
        std::size_t day, const Draft& draft, const Person& person,
        const Household& household, const WeekRoutine& routine
    ) {
        static const auto model = make_logit_choice_model(MainTourPrecursorAmountUtility{});
        return static_cast<Index>(model.select(rng, person, routine, draft, day));
    }

    template<class Draft>
    Index successor_tours(
        std::size_t day, const Draft& draft, const Person& person,
        const Household& household, const WeekRoutine& routine
    ) {
        static const auto model = make_logit_choice_model(MainTourSuccessorAmountUtility{});
        return static_cast<Index>(model.select(rng, person, household, routine, draft, day));
    }

    template<class Draft>
    ActivityType side_tour_purpose(
        std::size_t day, Index ordinal, const Draft& draft,
        const Person& person, const Household& household,
        const WeekRoutine& routine
    ) {
        static const auto model =
            make_logit_choice_model(SideTourMainActivityUtility{});

        return as_activity(model.select(rng, person, draft, day, ordinal));
    }

    template<class Draft>
    Index precursor_activities(
        std::size_t day, Index tour, const Draft& draft, const Person& person,
        const Household& household, const WeekRoutine& routine
    ) {
        static const auto model = make_logit_choice_model(SideTourPrecursorUtility{});
        return static_cast<Index>(model.select(rng, person, routine, draft, day, tour));
    }

    template<class Draft>
    Index successor_activities(
        std::size_t day, Index tour, Index predecessorCount, const Draft& draft,
        const Person& person, const Household& household, const WeekRoutine& routine
    ) {

        static const auto model = make_logit_choice_model(SideTourSuccessorAmountUtility{});
        return static_cast<Index>(model.select(rng, person, routine, draft, day, tour));
    }

    template<class Draft>
    void secondary_activity_types(
        std::size_t day, Index tour, const Draft& draft,
        const Person& person, const Household& household, const WeekRoutine& routine,
        std::span<ActivityType> preceding, std::span<ActivityType> following,
        const MobilityWeek& week
    ) {
        static const auto model = make_logit_choice_model(SideActivityTypeUtility{});
        for (auto& type : preceding) {
            type = as_activity(model.select(rng, draft, day, tour, true));
            if (type == ActivityType::HOME || type == ActivityType::UNASSIGNED)
                throw std::runtime_error("Invalid secondary activity type");
        }
        for (auto& type : following) {
            type = as_activity(model.select(rng, draft, day, tour, false));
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
};

} // namespace mobility

