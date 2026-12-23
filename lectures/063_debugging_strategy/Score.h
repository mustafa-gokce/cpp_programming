#ifndef SCORE_HUNT_SCORE_H
#define SCORE_HUNT_SCORE_H

#include <vector>

namespace score_hunt {

constexpr int MINIMUM_BONUS_ROUND = 10; // rounds with this many points or more earn a bonus
constexpr int BONUS = 5;                // the extra points for such a round

/*
 * Get the sum of the points of all rounds, plus the bonus of every round that earns one.
 * The sum must fit into an int.
 */
[[nodiscard]] int getTotal(const std::vector<int> &points);

} // namespace score_hunt

#endif // SCORE_HUNT_SCORE_H
