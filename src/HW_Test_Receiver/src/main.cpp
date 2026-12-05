#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>

#include "pins.h"

#define DELAY 1000
#define USER_INTERFACE_I2C_ADDRESS 0x40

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

#ifdef I2C_SCAN
  Serial.println("Beginning I2C Scan:");
  for (int i = 0; i < 128; i++) {
    Wire.beginTransmission(i);
    if (i == USER_INTERFACE_I2C_ADDRESS) {
      Wire.requestFrom(USER_INTERFACE_I2C_ADDRESS, 3);
    }
    if (!Wire.endTransmission()) {
      Serial.print("Device found at: 0x");
      Serial.println(i, HEX);
    }
  }
  delay(1000);

#endif

  delay(DELAY);
}