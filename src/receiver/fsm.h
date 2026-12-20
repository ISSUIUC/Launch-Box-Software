#pragma once

#include "common/fsm_states.h"
#include "thresholds.h"

struct CommandFlags;

struct FSMTickData
{
    FSMData &cur_state;
    CommandFlags &commands;
    const double cur_time;
};

/**
 * @class FSM
 *
 * @brief Contains fsm tick function and timestamps for different events used for future calculations
 */
class FSM
{
public:
    FSM() = default;

    FSMData tick_fsm(FSMTickData &fsm_data);

private:
    double pyro_test_entry_time;
};
