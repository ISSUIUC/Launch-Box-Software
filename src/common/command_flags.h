#pragma once

/**
 * @struct CommandFlags
 *
 * @brief Stores the status of commands from telemetry as boolean flags, commands are set whenever the corresponding telemetry command comes in.
 * Works in both directions, say to toggle states based on FSM transitions
 */
struct CommandFlags
{
    bool should_transition_safe = false;      // CommandType::SWITCH_TO_SAFE
    bool should_transition_armed = false;     // CommandType::SWITCH_TO_ARMED
    bool should_transition_pyro_test = false; // CommandType::SWITCH_TO_PYRO_TEST
};
