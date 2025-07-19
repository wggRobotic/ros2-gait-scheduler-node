#pragma once
#include <array>
#include <cstddef>

class Gait {
public:
  Gait(std::array<double, 4> duty_cycle, std::array<double, 4> phase_offsets,
       double gait_period);

  // Returns a phase in [0.0, 1.0) where:
  //   0.0   = start of swing
  //   0.5   = start of stance
  //   1.0   = end of stance (wraps to 0)
  double get_phase(std::size_t leg_index, double time_now) const;

private:
  std::array<double, 4> duty_cycle_;
  std::array<double, 4> phase_offsets_;
  double gait_period_;
};

Gait make_trot(double period);
Gait make_walk(double period);
Gait make_amble(double period);
