#include <cmath>
#include <gait_scheduler/gait.hpp>

Gait::Gait(std::array<double, 4> duty_cycle,
           std::array<double, 4> phase_offsets, double gait_period)
    : duty_cycle_(duty_cycle), phase_offsets_(phase_offsets),
      gait_period_(gait_period) {}

double Gait::get_phase(std::size_t leg_index, double time_now) const {
  // Normalize time to [0, 1)
  double t_norm = std::fmod(time_now, gait_period_) / gait_period_;
  // Apply per-leg phase offset
  double leg_phase = std::fmod(t_norm - phase_offsets_[leg_index] + 1.0, 1.0);

  double duty = duty_cycle_[leg_index];

  if (leg_phase < duty) {
    // Stance phase → scale to [0.0, 0.5)
    return (leg_phase / duty) * 0.5;
  } else {
    // Swing phase → scale to [0.5, 1.0)
    return 0.5 + ((leg_phase - duty) / (1.0 - duty)) * 0.5;
  }
}

Gait make_trot(double period) {
  return Gait({0.5, 0.5, 0.5, 0.5}, {0.0, 0.5, 0.5, 0.0}, period);
}

Gait make_walk(double period) {
  return Gait({0.75, 0.75, 0.75, 0.75}, {0.0, 0.25, 0.5, 0.75}, period);
}

Gait make_amble(double period) {
  return Gait({0.5, 0.5, 0.5, 0.5}, {0.0, 0.5, 0.0, 0.5}, period);
}
