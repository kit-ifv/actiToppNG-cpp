#include <math.h>

int heuristic_logit(
    double *bounds,
    const double *gumbels,
    int n,
    double (*utility)(int)
) {
    int winner = -1;
    double best = -INFINITY;

    for (int i = 0; i < n; i++)
        bounds[i] += gumbels[i];

    for (;;) {
        int candidate = -1;
        double upper = -INFINITY;

        for (int i = 0; i < n; i++) {
            if (bounds[i] > upper) {
                upper = bounds[i];
                candidate = i;
            }
        }

        if (candidate == -1 || upper <= best)
            return winner;

        bounds[candidate] = -INFINITY;

        double score = utility(candidate) + gumbels[candidate];

        if (score > best) {
            best = score;
            winner = candidate;
        }
    }
}