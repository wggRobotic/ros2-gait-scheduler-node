#include <cmath>
#include <gait_scheduler/advanced_gait.hpp>

AdvancedGait::AdvancedGait(double swing_period, double clearance_period,
                           double overlap_period)
    : Gait({swing_period, swing_period, swing_period, swing_period},
           {0, clearance_period + swing_period + overlap_period,
            swing_period + clearance_period + overlap_period + clearance_period,
            clearance_period},
           (swing_period + clearance_period + overlap_period) * 2) {}

AdvancedGait AdvancedGait::make_walk(double period) {
  return AdvancedGait(0.2 * period, 0.2 * period, 0.1 * period);
}
AdvancedGait AdvancedGait::make_trot(double period) {
  return AdvancedGait(0.35 * period, 0.0, 0.15 * period);
}
AdvancedGait AdvancedGait::make_amble(double period) {
  return AdvancedGait(0.25 * period, 0.1 * period, 0.15 * period);
}