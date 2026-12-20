#include "systems.h"
#include "common/pins.h"

/**
 * Sets the config file and then starts all the threads using the config.
 */

RocketSystems systems;
/**
 * @brief Sets up pinmodes for all sensors and starts threads
 */

void setup()
{
    // everything related to FETs should be low first
    pinMode(FIRE_1, OUTPUT);
    digitalWrite(FIRE_1, LOW);
    pinMode(FIRE_2, OUTPUT);
    digitalWrite(FIRE_2, LOW);
    pinMode(ALARM, OUTPUT);
    digitalWrite(ALARM, LOW);
    pinMode(VPYRO_ENABLE, OUTPUT);
    digitalWrite(VPYRO_ENABLE, LOW);

    Serial.begin(115200);

    delay(200);

    begin_systems(&systems);
}

void loop()
{
}
