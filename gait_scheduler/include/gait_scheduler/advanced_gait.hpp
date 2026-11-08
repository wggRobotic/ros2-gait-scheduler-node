#pragma once

#include <array>
#include <gait_scheduler/gait.hpp>

class AdvancedGait : public Gait {
public:
    // Konstruktor, der die intuitiven Zeitparameter in die normalisierten Basis-Parameter übersetzt
    AdvancedGait(double swing_period, double clearance_period, double overlap_period);

    // Factory-Methoden für die gängigen Gangarten
    static AdvancedGait make_walk(double period);
    static AdvancedGait make_trot(double period);
    static AdvancedGait make_amble(double period);
};