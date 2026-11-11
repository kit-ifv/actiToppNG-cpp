//
// Created by fi7528 on 06.11.2026.
//

#ifndef FASTCHOICEMODEL_TEMPORARY_HPP
#define FASTCHOICEMODEL_TEMPORARY_HPP
struct ActivityPatternCounter {
    int num_workdays;
    int num_educationdays;
    int num_leisuredays;
    int num_shoppingdays;
    int num_transportdays;
    int num_work_activities;
    int num_education_activities;
    int num_leisure_activities;
    int num_shopping_activities;
    int num_transport_activities;
};

struct TimeBudgets {
    int workbudget;
    int educationbudget;
    int leisurebudget;
    int shoppingbudget;
    int transportbudget;

    int work_category;
    int education_category;
    int leisure_category;
    int shopping_category;
    int transport_category;
};
#endif //FASTCHOICEMODEL_TEMPORARY_HPP