// SenArch ARCH-1 co-host: RP2040 + SX1276. Pins as in Co-HostSW/main.cpp.
// Not used by Meshtastic: GPIO6 LED, 8/9 UART1, 11 config, 22 PIR,
// 23 main host restart, 25 fall detector.

#define ARDUINO_ARCH_AVR

#define USE_RF95 // SX127x

#undef LORA_SCK
#undef LORA_MISO
#undef LORA_MOSI
#undef LORA_CS

#define LORA_SCK 18
#define LORA_MISO 16
#define LORA_MOSI 19
#define LORA_CS 17

#define LORA_RESET 13
#define LORA_DIO0 15
#define LORA_DIO1 10
#define LORA_DIO2 RADIOLIB_NC
#define LORA_DIO3 RADIOLIB_NC
