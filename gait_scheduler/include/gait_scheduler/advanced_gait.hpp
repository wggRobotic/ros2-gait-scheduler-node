#pragma once
#include <array>
#include <cstddef>

class AdvancedGait {
public:
/**
 * @brief Represents timing parameters for an advanced quadruped gait.
 *
 * The gait cycle is divided into phases that control the coordination of all four legs:
 *
 * @param swing_period       Time during which a leg is in the air (swing phase).
 * @param clearance_period   Time interval between the lifting of diagonally opposite legs (e.g. FL + RR, FR + RL).
 * @param overlap_period     Time during which all four legs are in contact with the ground (overlap phase).
 *
 * The full gait cycle time is computed as:
 *   gait_period = 2 × (swing_period + clearance_period + overlap_period)
 *
 * Inspired by: https://www.hackster.io/472607/quadruped-robot-gait-planning-and-application-761df2
 */
  AdvancedGait(double swing_period, double clearance_period, double overlap_period);
  double get_phase(std::size_t leg_index, double time_now) const;
  
  
  static AdvancedGait make_trot(double period);
  static AdvancedGait make_walk(double period);
  static AdvancedGait make_amble(double period);
private:
    double m_SwingPeriod;
    double m_ClearancePeriod;
    double m_OverlapPeriod;
    double m_GaitPeriod;
};
