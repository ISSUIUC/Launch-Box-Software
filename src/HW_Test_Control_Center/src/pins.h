#pragma once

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