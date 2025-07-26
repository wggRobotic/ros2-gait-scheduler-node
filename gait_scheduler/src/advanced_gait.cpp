#include <cmath>
#include <gait_scheduler/advanced_gait.hpp>

AdvancedGait::AdvancedGait(double swing_period, double clearance_period,
                           double overlap_period)
    : m_SwingPeriod(swing_period), m_ClearancePeriod(clearance_period),
      m_OverlapPeriod(overlap_period) {
  // Calculate the total gait period
  m_GaitPeriod = (m_SwingPeriod + m_ClearancePeriod + m_OverlapPeriod) * 2;
}
double AdvancedGait::get_phase(std::size_t leg_index, double time_now) const {
  // Normalize time to [0, 1)
  double t_norm = std::fmod(time_now, m_GaitPeriod) / m_GaitPeriod;

  // Calculate the phase for each leg based on the index
  double phase = t_norm + (leg_index * (1.0 / 4.0));
  phase = std::fmod(phase, 1.0); // Wrap around to [0, 1)

  double swing_ratio = m_SwingPeriod / m_GaitPeriod;
  double clearance_ratio = m_ClearancePeriod / m_GaitPeriod;
  double overlap_ratio = m_OverlapPeriod / m_GaitPeriod;

  if (phase < swing_ratio) {
    return phase / swing_ratio; // Swing phase
  } else if (phase < (swing_ratio + clearance_ratio)) {
    return 0.5; // Clearance
  } else {
    return (phase - swing_ratio - clearance_ratio) / overlap_ratio + 0.5;
  }
}
AdvancedGait AdvancedGait::make_walk(double period) {
  return AdvancedGait(0.2 * period, 0.2 * period, 0.1 * period);
}
AdvancedGait AdvancedGait::make_trot(double period) {
  return AdvancedGait(0.35 * period, 0.0, 0.15 * period);
}
AdvancedGait AdvancedGait::make_amble(double period) {
  return AdvancedGait(0.25 * period, 0.1 * period, 0.15 * period);
}