#pragma once

/**
 * @enum FSMState
 *
 * @brief Enum for the different FSM states
 */

enum FSMState
{
    STATE_SAFE,      // SAFE state
    STATE_PYRO_TEST, // Unsafe pyro testing state (accepts pyro firing commands)
    STATE_ARMED,     // State when the rocket is on pad and able to detect launch
    FSM_STATE_COUNT  // used to get the total number of fsm states so we can assert that the fsm will fit in 4 bits
};

struct FSMData
{
    FSMState state;
};
