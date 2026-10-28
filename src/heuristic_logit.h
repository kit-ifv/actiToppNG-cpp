//
// Created by fi7528 on 16.10.2026.
//

#ifndef FASTCHOICEMODEL_HEURISTIC_LOGIT_H
#define FASTCHOICEMODEL_HEURISTIC_LOGIT_H

/* Idea: Instead of doing an expensive utility calculation, perhaps i can just stick with a simple
 * heuristic that bounds the utility for each alternative. With the gumbel max selection i don't need
 * to calculate the closed form and thus each utility which i currently assume to be expensive.
 * I think i can assume that i need gumbels for all potential elements because gumbel can theoretically make
 * the most uninteresting alternative attractive, and also i can probably assume that each heuristic result
 * must be calculated to ensure model equivalence. Thus i pass these as an array.
 *
 * I also assume that the heuristic overestimated the actual utility, then i can theoretically run through the
 * list of heuristic + gumbel, calculate the actual utility, and thus spawn a witness, because once
 * witness >= largest remaining heuristic + largets gumbel random value all followup evaluations are unneccessary.
 *
 * Not sure whether passing utility function causes problems
*/
int heuristic_logit(
    const double *heuristics,
    const double *gumbels,
    int n,
    double (*utility)(int index)
);
#endif //FASTCHOICEMODEL_HEURISTIC_LOGIT_H
