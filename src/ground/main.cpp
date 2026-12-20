#include "systems.h"

/**
 * Sets the config file and then starts all the threads using the config.
 */

RocketSystems systems;
/**
 * @brief Sets up pinmodes for all sensors and starts threads
 */

void setup()
{
    Serial.begin(115200);

    delay(200);

    begin_systems(&systems);
}

void loop()
{
}
