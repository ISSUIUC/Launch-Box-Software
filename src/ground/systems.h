#pragma once

#include "common/rocket_state.h"
#include "fsm.h"

/**
 * @struct RocketSystems
 *
 * @brief holds all information about the rocket, sensors, and controllers
 */
struct RocketSystems
{
    RocketData rocket_data;
    FSM fsm;
};

[[noreturn]] void begin_systems(RocketSystems *config);
