#include <Arduino.h>
#include <SPI.h>
#include "pins.h"
#include "print.h"

#define WAIT_FOR_SERIAL

// Tests
#define SERIAL_MONITOR // print to serial monitor
#define SIMPLE_LED_TEST // blink LEDs

#ifdef SIMPLE_LED_TEST
	bool light_state = false;
#endif



void setup(){
    Serial.begin(9600);

    #ifdef WAIT_FOR_SERIAL
        while(!Serial) {};
        Serial.println("Serial ready");
	#endif

    #ifdef SERIAL_MONITOR
        int serial_monitor_i = 0;
    #endif
    
    delay(1000);

    SPI.begin(SPI0_SCK, SPI0_MISO, SPI0_MOSI);
}

void loop(){
    #ifdef SERIAL_MONITOR
        Serial.printf("Iteration: %d\n\r", serial_monitor_i++);
        delay(1000);
    #endif

    #ifdef SIMPLE_LED_TEST
        light_state = !light_state;

		digitalWrite(LED_RED_IGNITER_1_ARMED, light_state ? HIGH : LOW);
        digitalWrite(LED_RED_IGNITER_2_ARMED, !light_state ? HIGH : LOW);
    #endif
}