#pragma once

#ifndef _pins_h_
#define _pins_h_

#ifdef IS_RECEIVER_TEST
// ESP32-S3 ADC1 channel names shown on the schematic; values are GPIO numbers.
#define ADC1_CH0 1
#define ADC1_CH1 2
#define ADC1_CH2 3
#define ADC1_CH3 4
#define ADC1_CH4 5
#define ADC1_CH5 6
#define ADC1_CH6 7

#define BOOT_SW 0
#define IGN2_SENSE ADC1_CH0
#define IGN1_SENSE ADC1_CH1
#define cmp_out_reg_rail ADC1_CH3
#define cmp_in_reg_rail ADC1_CH4
#define VPRYO_SENSE ADC1_CH5

#define CONTINUITY_1_LED 8
#define CONTINUITY_2_LED 9
#define ALARM 10
#define FIRE_1 11
#define FIRE_2 12
#define SX1262_GPIO_2 13
#define SX1262_GPIO_1 14
#define LED_BLUE 15
#define LED_GREEN 16
#define LED_ORANGE 17
#define LED_RED 18

#define PG 21
#define SX1262_BUSY 26
#define SX1262_RESET 33
#define SPI0_MISO 34
#define SPI0_MOSI 35
#define SPI0_SCK 36
#define SX1262_TX_EN 37
#define SX1262_RX_EN 38
#define I2C_SDA 40
#define I2C_SCL 41
#define SMBUS_ALERT 42
#define SX1262_CS 44
#define NFAULT 47
#define VPYRO_ENABLE 48

// RESET_SW is wired to EN, not to a GPIO.
#define RESET_SW (-1)

#define USER_INTERFACE_I2C_ADDRESS 0x40

#endif

#ifdef IS_GROUND_TEST

// using IO pin numbers from ESP32 (i.e IO5 is pin 5)
#define BOOT_SW 0

#define LED_RED_IGNITER_1_ARMED 1
#define LED_RED_IGNITER_2_ARMED 2
#define LED_RED_IGNITER_1_CONTINUITY 3
#define LED_RED_IGNITER_2_CONTINUITY 4

#define ARMED_1 5
#define ARMED_2 6

#define LAUNCH 7

// SPIO
#define SPI0_SCK 14
#define SPI0_MOSI 16
#define SPI0_MISO 18

#define BUZZER 26

// SX1262
#define SX1262_CS 12
#define SX1262_RESET 34
#define SX1262_BUSY 37
#define SX1262_RX_EN 39
#define SX1262_TX_EN 40
#define SX1262_GPIO_2 41
#define SX1262_GPIO_1 42

#endif
#endif