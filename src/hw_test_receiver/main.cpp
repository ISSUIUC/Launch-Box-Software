#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>

#include "common/telemetry_backend.h"
#include "common/pins.h"
#include "common/i2c_util.h"

#ifdef IS_RECEIVER

#define WAIT_FOR_SERIAL

#define MCU_TEST
#define ENABLE_SENSE
#define ENABLE_EFUSE
#define ENABLE_E22
// DO NOT ENABLE THIS WHEN YOU HAVE A LIVE MOTOR PLEASE
// Tests ignitor FETs & Alarm Fet & eFuse Enable
#define FIRE_TEST

#ifdef MCU_TEST
bool light_state = false;
#endif

#define I2C_SCAN // 0x40 = tps25990, powered from 12V batt since VDD is conn to that.

#ifdef ENABLE_E22
TelemetryBackend e22; // its pins, frequency and LoRa settings are in common/telemetry_backend
#endif

#ifdef ENABLE_SENSE
// This is from bench calib for some reason 12 V = 10.77 Volts for some reason...? ESP32 ADC issues..
#define SENSE_SCALE (12.00 / 10.77)
#endif

#ifdef ENABLE_EFUSE
#define TPS25990_ADDR 0x40
#define EFUSE_NO_ANSWER "eFuse: FAILED, no answer at 0x40 (it needs the 12 V battery)"

static int pmbus_word(uint8_t cmd)
{
  uint8_t b[2];

  if (!i2c_read(TPS25990_ADDR, cmd, b, 2))
    return -1;

  // b[0] is lower byte, b[1] is upper byte
  uint16_t value = (uint16_t)b[0] | ((uint16_t)b[1] << 8);

  return (int)value;
}
#endif

#ifdef FIRE_TEST
#define FIRE_PULSE_MS_SHORT 1000
#define FIRE_PULSE_MS_MED 5000
#define FIRE_PULSE_MS_LONG 10000
#define FIRE_COMMANDS "Type one of: ARM, DISARM, FIRE1, FIRE2, ALARM"

static void pulse(uint8_t pin, const char *name, int mode)
{
  int firePulseLength = 0; // ms
  if (mode == 0)
  {
    // short
    firePulseLength = FIRE_PULSE_MS_SHORT;
  }
  else if (mode == 1)
  {
    // med
    firePulseLength = FIRE_PULSE_MS_MED;
  }
  else if (mode == 2)
  {
    // long
    firePulseLength = FIRE_PULSE_MS_LONG;
  }
  else
  {
    Serial.println("[pulse()]: Please input a right mode length: 0 = short, 1 = medium, 2 = long pulse.");
  }

  Serial.printf("%s high for %d ms\n", name, firePulseLength);
  digitalWrite(pin, HIGH);
  delay(firePulseLength);
  digitalWrite(pin, LOW);
  Serial.printf("%s low\n", name);
}

#endif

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

#ifdef WAIT_FOR_SERIAL
  while (!Serial)
  {
  };
  Serial.println("Hello :)");
#endif

  delay(1000);

  Wire.begin(I2C_SDA, I2C_SCL);

  pinMode(LED_RED, OUTPUT);
  pinMode(LED_ORANGE, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);
  pinMode(CONTINUITY_1_LED, OUTPUT);
  pinMode(CONTINUITY_2_LED, OUTPUT);

  pinMode(SX1262_CS, OUTPUT);
  digitalWrite(SX1262_CS, HIGH);

#ifdef ENABLE_EFUSE
  pinMode(PG, INPUT); // PG = 0 means "OFF", PG = 1 means "ON/READY", active high
  pinMode(NFAULT, INPUT);
  pinMode(SMBUS_ALERT, INPUT);
#endif

#ifdef ENABLE_E22
  SPI.begin(SPI0_SCK, SPI0_MISO, SPI0_MOSI);
  Serial.println("E22900 begin");
  // 21 = BUSY stuck high after reset. 22 = BUSY stuck high later, or the chip did not answer the sync word readback.
  ErrorCode state = e22.init();
  if (state == ErrorCode::NoError)
  {
    Serial.println("E22 init ok");
  }
  else
  {
    Serial.println("E22 init failed, error code:");
    Serial.println(state);
  }
#endif

#ifdef FIRE_TEST
  Serial.println("FIRE_TEST is on");
  Serial.println(FIRE_COMMANDS);
#endif
}

void loop()
{

#ifdef MCU_TEST
  Serial.println("hello world");

  light_state = !light_state;

  digitalWrite(LED_RED, light_state ? HIGH : LOW);
  digitalWrite(LED_ORANGE, light_state ? HIGH : LOW);
  digitalWrite(LED_GREEN, light_state ? HIGH : LOW);
  digitalWrite(LED_BLUE, light_state ? HIGH : LOW);
  digitalWrite(CONTINUITY_1_LED, light_state ? HIGH : LOW);
  digitalWrite(CONTINUITY_2_LED, light_state ? HIGH : LOW);
#endif

#ifdef I2C_SCAN
  i2c_scan(I2C_SDA, I2C_SCL);
#endif

#ifdef ENABLE_SENSE
  Serial.printf("V_IGN: %.2f V IGN1: %.2f V IGN2: %.2f V VSYS: %.2f V 3V3: %.2f V\n",
                analogReadMilliVolts(VPRYO_SENSE) * (222.0 / 22) / 1000 * SENSE_SCALE,
                analogReadMilliVolts(IGN1_SENSE) * (222.0 / 22) / 1000 * SENSE_SCALE,
                analogReadMilliVolts(IGN2_SENSE) * (222.0 / 22) / 1000 * SENSE_SCALE,
                analogReadMilliVolts(cmp_in_reg_rail) * (222.0 / 22) / 1000 * SENSE_SCALE,
                analogReadMilliVolts(cmp_out_reg_rail) * (226.1 / 26.1) / 1000 * SENSE_SCALE);
#endif

#ifdef ENABLE_EFUSE
  int vin = pmbus_word(0x88);    // READ_VIN
  int vout = pmbus_word(0x8B);   // READ_VOUT
  int iin = pmbus_word(0x89);    // READ_IIN
  int temp = pmbus_word(0x8D);   // READ_TEMPERATURE_1
  int status = pmbus_word(0x79); // STATUS_WORD
  if (vin < 0 || vout < 0 || iin < 0 || temp < 0 || status < 0)
  {
    Serial.println(EFUSE_NO_ANSWER);
  }
  else
  {
    // TPS25990 datasheet Table 8-69: 3650 is RIMON (R34) in ohms.
    Serial.printf("eFuse VIN: %.2f V VOUT: %.2f V IIN: %.2f A Temp: %.1f C STATUS_WORD: 0x%04X\n",
                  vin * 100.0 / 5251,
                  vout * 100.0 / 5251,
                  iin * 1000.0 / (9.538 * 3650),
                  (temp * 100.0 - 32100) / 140,
                  status);
  }
  Serial.printf("PG: %d NFAULT: %d SMBUS_ALERT: %d\n", digitalRead(PG), digitalRead(NFAULT), digitalRead(SMBUS_ALERT));
#endif

#ifdef ENABLE_E22
  Serial.println("[E22] PING");
  e22.send("PING");
#endif

#ifdef FIRE_TEST
  if (Serial.available())
  {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd == "ARM")
    {
      digitalWrite(VPYRO_ENABLE, HIGH);
      Serial.println("VPYRO_ENABLE high: eFuse on, igniter rail is live");
    }
    else if (cmd == "DISARM")
    {
      digitalWrite(VPYRO_ENABLE, LOW);
      Serial.println("VPYRO_ENABLE low: eFuse off");
    }
    else if (cmd == "FIRE1")
    {
      pulse(FIRE_1, "FIRE_1", 2);
    }
    else if (cmd == "FIRE2")
    {
      pulse(FIRE_2, "FIRE_2", 2);
    }
    else if (cmd == "ALARM")
    {
      pulse(ALARM, "ALARM", 2);
    }
    else
    {
      Serial.println(FIRE_COMMANDS);
    }
  }
#endif

  delay(1000);
}
#endif