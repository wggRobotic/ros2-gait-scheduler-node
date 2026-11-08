#include <gait_scheduler/advanced_gait.hpp>
#include <stdexcept>

AdvancedGait::AdvancedGait(double swing_period, double clearance_period, double overlap_period)
    : Gait(
        // --- 1. Duty cycle (stance share) for all 4 legs ---
        [=]() {
            double total_period = (swing_period + clearance_period + overlap_period) * 2.0;
            if (total_period <= 0.0) {
                throw std::invalid_argument("Gait periods must be greater than zero.");
            }
            double stance_time = total_period - (swing_period + clearance_period);
            double duty = stance_time / total_period;
            return std::array<double, 4>{duty, duty, duty, duty};
        }(),

        // --- 2. Phase offsets (normalized to [0.0, 1.0)) ---
        [=]() {
            double total_period = (swing_period + clearance_period + overlap_period) * 2.0;
            
            double offset_leg_0 = 0.0;
            double offset_leg_1 = (swing_period + clearance_period) / total_period;
            double offset_leg_2 = (swing_period * 2.0) / total_period;
            double offset_leg_3 = (swing_period + clearance_period) / 2.0 / total_period;

            return std::array<double, 4>{
                offset_leg_0,
                offset_leg_1,
                offset_leg_2,
                offset_leg_3
            };
        }(),

        // --- 3. Total gait period ---
        (swing_period + clearance_period + overlap_period) * 2.0
    ) {}

// Factory methods
AdvancedGait AdvancedGait::make_walk(double period) {
    double swing = 0.25 * period;
    double clearance = 0.05 * period;
    double overlap = 0.2 * period;
    return AdvancedGait(swing, clearance, overlap);
}

AdvancedGait AdvancedGait::make_trot(double period) {
    double swing = 0.35 * period;
    double clearance = 0.0 * period;
    double overlap = 0.15 * period;
    return AdvancedGait(swing, clearance, overlap);
}

AdvancedGait AdvancedGait::make_amble(double period) {
    double swing = 0.25 * period;
    double clearance = 0.1 * period;
    double overlap = 0.15 * period;
    return AdvancedGait(swing, clearance, overlap);
}