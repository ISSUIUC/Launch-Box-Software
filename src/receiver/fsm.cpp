#include "fsm.h"
#include "thresholds.h"
#include "common/command_flags.h"

/**
 * @brief FSM tick function, which will advance the current state if necessary
 *
 * @param state current FSM state
 * @param fsm_data Struct containing all data for FSM transitions
 *
 * @return New FSM State
 */
FSMData FSM::tick_fsm(FSMTickData &fsm_data)
{
    double current_time = fsm_data.cur_time;
    FSMData &state_data = fsm_data.cur_state;
    FSMState &state = state_data.state;
    CommandFlags &commands = fsm_data.commands;

    switch (state)
    {
    case FSMState::STATE_SAFE:
        // Deconflict if multiple commands are processed
        if (commands.should_transition_safe)
        {
            commands.should_transition_pyro_test = false;
            commands.should_transition_armed = false;
            commands.should_transition_safe = false;
            break;
        }

        // Only switch to STATE_PYRO_TEST if triggered wirelessly
        if (commands.should_transition_pyro_test)
        {
            state = FSMState::STATE_PYRO_TEST;
            pyro_test_entry_time = current_time;
            commands.should_transition_pyro_test = false;
        }

        // Only switch to STATE_ARMED if triggered wirelessly.
        if (commands.should_transition_armed)
        {
            state = FSMState::STATE_ARMED;
            commands.should_transition_armed = false;
        }

        break;
    case FSMState::STATE_PYRO_TEST:

        // Force transtion to safe if requested + clear all transition flags.
        if (commands.should_transition_safe)
        {
            state = FSMState::STATE_SAFE;
            commands.should_transition_pyro_test = false;
            commands.should_transition_armed = false;
            commands.should_transition_safe = false;
            break;
        }

        // Switch back to STATE_SAFE after a certain amount of time passes
        // + clear armed transition flag
        if ((current_time - pyro_test_entry_time) > fsms_pt_disarm_t)
        {
            commands.should_transition_pyro_test = false;
            commands.should_transition_armed = false;
            state = FSMState::STATE_SAFE;
        }

        break;
    case FSMState::STATE_ARMED:

        // Force transition to safe if requested + clear all transition flags.
        if (commands.should_transition_safe)
        {
            state = FSMState::STATE_SAFE;
            commands.should_transition_pyro_test = false;
            commands.should_transition_armed = false;
            commands.should_transition_safe = false;
            break;
        }

        break;
    }

    return state_data;
}