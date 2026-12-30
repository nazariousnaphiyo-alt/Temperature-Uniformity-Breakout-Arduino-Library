#ifndef TU_BOARD_CONFIG_H
#define TU_BOARD_CONFIG_H
#include <Arduino.h>
// Fixed connections extracted from the KiCad V1.0.0 PCB net assignments.
namespace TUBoard {
static const uint8_t MUX_SIGNAL = A0;
static const uint8_t MUX_S0 = 9;
static const uint8_t MUX_S1 = 8;
static const uint8_t MUX_S2 = 7;
static const uint8_t MUX_S3 = 6;
// CD74HC4067 active-low enable is hard-wired to GND.
static const uint8_t BUTTON_1 = 3;
static const uint8_t BUTTON_2 = 4;
static const uint8_t BUTTON_3 = 5;
static const uint8_t BUZZER = 2;
static const uint8_t OLED_SDA = A4;
static const uint8_t OLED_SCL = A5;
static const uint8_t SD_CS = 10;
static const uint8_t SD_MOSI = 11;
static const uint8_t SD_MISO = 12;
static const uint8_t SD_SCK = 13;
// NTC1..NTC9 connect to CD74HC4067 I0..I8 respectively.
static const uint8_t NTC_CHANNELS[9] = {0,1,2,3,4,5,6,7,8};
static const uint8_t NTC_COUNT = 9;
}
#endif
