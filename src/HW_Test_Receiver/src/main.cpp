#include <Arduino.h>
#include <RadioLib.h>
#include <SPI.h>
#include <Wire.h>

#include "pins.h"

#define USER_INTERFACE_I2C_ADDRESS 0x40

uint64_t loop_iteration = 0;

// SX1262 has the following connections:
// NSS pin:   10
// DIO1 pin:  2
// NRST pin:  3
// BUSY pin:  9
SX1262 radio = new Module(10, 2, 3, 9);

// or detect the pinout automatically using RadioBoards
// https://github.com/radiolib-org/RadioBoards
/*
#define RADIO_BOARD_AUTO
#include <RadioBoards.h>
Radio radio = new RadioModule();
*/

void setup() {
  Serial.begin(9600);

  Serial.println("HELLO");

#ifdef WAIT_FOR_SERIAL
  while (!Serial) {
  };
  Serial.println("Serial ready");
#endif

  delay(1000);

  SPI.begin(SPI0_SCK, SPI0_MISO, SPI0_MOSI);
  Serial.println("Initialized SPI");

  Wire.begin(I2C_SDA, I2C_SCL);
  Serial.println("Initialized I2C");

#ifdef SX1262_RADIO_TEST
  // before calling begin(), correct crystal has to be selected
  // most SX126x have a TCXO which needs 1.6V reference
  // set to 0 if your radio has an XTAL
  radio.tcxoVoltage = RadioLibTCXOVoltage_t::Voltage1V6;

  // initialize SX1262 at 915 MHz
  Serial.print(F("[SX1262] Initializing ... "));
  ConfigLoRa_t config;
  config.frequency = RADIOLIB_UNIT_MEGA(915);
  int state = radio.begin(config);
  if (state == RADIOLIB_ERR_NONE) {
    Serial.println(F("success!"));
  } else {
    Serial.print(F("failed, code "));
    Serial.println(state);
    while (true) {
      delay(10);
    }
  }
#endif
}

void loop() {
#ifdef SERIAL_MONITOR
  Serial.println("Loop iteration: " + String(loop_iteration++));
  delay(1000);
#endif

#ifdef SIMPLE_LED_TEST
  digitalRead(LED_RED) == HIGH ? digitalWrite(LED_RED, LOW)
                               : digitalWrite(LED_RED, HIGH);
  delay(1000);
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

#ifdef SX1262_RADIO_TEST
  Serial.print(F("[SX1262] Scanning channel for LoRa transmission ... "));

  // start scanning current channel
  int state = radio.scanChannel();

  if (state == RADIOLIB_LORA_DETECTED) {
    // LoRa preamble was detected
    Serial.println(F("detected!"));

  } else if (state == RADIOLIB_CHANNEL_FREE) {
    // no preamble was detected, channel is free
    Serial.println(F("channel is free!"));

  } else {
    // some other error occurred
    Serial.print(F("failed, code "));
    Serial.println(state);
  }

  // wait 100 ms before new scan
  delay(100);
#endif
}