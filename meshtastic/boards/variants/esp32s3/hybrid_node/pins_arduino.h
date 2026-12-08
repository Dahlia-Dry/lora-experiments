#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#include <stdint.h>

#define USB_VID 0x2886
#define USB_PID 0x0059

// Default Wire is the carrier I2C bus (SHT40)
static const uint8_t SDA = 44; // D7
static const uint8_t SCL = 43; // D6

// Default SPI is the radio
static const uint8_t MISO = 8;
static const uint8_t SCK = 7;
static const uint8_t MOSI = 9;
static const uint8_t SS = 41;

#endif
