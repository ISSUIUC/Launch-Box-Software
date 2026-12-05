#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>

#include "pins.h"

#define DELAY 1000

uint64_t loop_iteration = 0;

void setup() {
  Serial.begin(9600);

  Serial.println("HELLO");

#ifdef WAIT_FOR_SERIAL
  while (!Serial) {
  };
  Serial.println("Serial ready");
#endif

  delay(DELAY);

  SPI.begin(SPI0_SCK, SPI0_MISO, SPI0_MOSI);
  Serial.println("Initialized SPI");

  Wire.begin(I2C_SDA, I2C_SCL);
  Serial.println("Initialized I2C");
}

void loop() {
#ifdef SERIAL_MONITOR
  Serial.println("Loop iteration: " + String(loop_iteration++));
#endif

#ifdef SIMPLE_LED_TEST
  digitalRead(LED_RED) == HIGH ? digitalWrite(LED_RED, LOW)
                               : digitalWrite(LED_RED, HIGH);
#endif

  delay(DELAY);
}