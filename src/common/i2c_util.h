#pragma once

#include <Arduino.h>
#include <Wire.h>

inline void i2c_scan(int sda, int scl)
{
	Wire.end();

	pinMode(sda, INPUT_PULLDOWN);
	pinMode(scl, INPUT_PULLDOWN);
	delay(1);
	Serial.printf("Beginning I2C Scan (idle SDA: %d SCL: %d, both must be 1):\n", digitalRead(sda), digitalRead(scl));

	Wire.begin(sda, scl);
	for (int i = 1; i < 127; i++)
	{
		Wire.beginTransmission(i);
		if (!Wire.endTransmission())
		{
			Serial.print("Device found at: 0x");
			Serial.println(i, HEX);
		}
	}
}

// Reads len bytes starting at register reg. Returns false if the device does not answer.
inline bool i2c_read(uint8_t addr, uint8_t reg, uint8_t *buf, uint8_t len)
{
	Wire.beginTransmission(addr);
	Wire.write(reg);
	if (Wire.endTransmission(false) != 0 || Wire.requestFrom(addr, len) != len)
	{
		return false;
	}
	for (uint8_t i = 0; i < len; i++)
	{
		buf[i] = Wire.read();
	}
	return true;
}
