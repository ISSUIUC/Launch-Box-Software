#include "systems.h"

static StaticSemaphore_t spi_mutex_buffer;
static StaticSemaphore_t i2c_mutex_buffer;
SemaphoreHandle_t spi_mutex;
SemaphoreHandle_t i2c_mutex;

/**
 * @brief These are all the functions that will run in each task
 * Each function has a `while (true)` loop within that should not be returned out of or yielded in any way
 *
 * The `DECLARE_THREAD` macro creates a function whose name is suffixed by _thread, and annotates it with [[noreturn]]
 */
DECLARE_THREAD(fsm, RocketSystems *arg)
{
    FSM &fsm = arg->fsm;

    arg->rocket_data.fsm_state.update(FSMData{FSMState::STATE_SAFE});
    while (true)
    {
        FSMData current_state_data = arg->rocket_data.fsm_state.getRecentUnsync();
        CommandFlags &telemetry_commands = arg->rocket_data.command_flags;
        double current_time = pdTICKS_TO_MS(xTaskGetTickCount());

        FSMTickData tick_data = {current_state_data, telemetry_commands, current_time};

        FSMData next_state = fsm.tick_fsm(tick_data);

        arg->rocket_data.fsm_state.update(next_state);

        THREAD_SLEEP(50);
    }
}

/**
 * @brief Creates and starts the thread for each system.
 */
[[noreturn]] void begin_systems(RocketSystems *config)
{
    Serial.println("Starting Systems...");
    spi_mutex = xSemaphoreCreateMutexStatic(&spi_mutex_buffer);
    i2c_mutex = xSemaphoreCreateMutexStatic(&i2c_mutex_buffer);

    START_THREAD(fsm, SENSOR_CORE, config, 8);

    while (true)
    {
        THREAD_SLEEP(1000);
    }
}
