#include <cmath>
#include <gait_scheduler/advanced_gait.hpp>
#include <gait_scheuler/gait.hpp>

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

  double start_overlap_ratio = (m_SwingPeriod + m_ClearancePeriod)/m_GaitPeriod;
  switch (leg_index) {
    case 0: // Front Left
      double start_swing_ratio = 0.0;
      double start_stance_ratio = m_SwingPeriod;
      break;
    case 1: // Front Right
      double start_swing_ratio = m_SwingPeriod + m_ClearancePeriod + m_OverlapPeriod;
      double start_stance_ratio =;
      break;
    case 2: // Back Left
      double start_swing_ratio = m_SwingPeriod + m_ClearancePeriod * 2 + m_OverlapPeriod;
      double start_stance_ratio =;
      break;
    case 3: // Back Right
      double start_swing_ratio = m_ClearancePeriod;
      double start_stance_ratio = m_ClearancePeriod + m_;
      break;
    default:
      throw std::out_of_range("Invalid leg index");

   if (t_norm >= start_swing_ratio && t_norm < start_swing_ratio + m_SwingPeriod/m_GaitPeriod) {
    return 0 // swing_phase values between 0 and 0.5
  }else{
    // stance_phase values between 0.5 and 1.0
  }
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