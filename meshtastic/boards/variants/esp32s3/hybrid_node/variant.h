// hybrid_node: XIAO ESP32-S3 + Wio-SX1262 on the hybrid_node carrier PCB.
// Radio, LED and button settings follow stock variants/esp32s3/seeed_xiao_s3.

#define LED_POWER 48
#define LED_STATE_ON 1

#define BUTTON_PIN 21
#define BUTTON_NEED_PULLUP

#define ADC_CHANNEL ADC_CHANNEL_0
#define BATTERY_SENSE_RESOLUTION_BITS 12

// The stock variant puts GPS on GPIO43/44, which is the carrier I2C bus
#define HAS_GPS 0

// Carrier I2C bus, SHT40 at 0x44
#define I2C_SDA 44
#define I2C_SCL 43

#define USE_SX1262

#define LORA_MISO 8
#define LORA_SCK 7
#define LORA_MOSI 9
#define LORA_CS 41

#define LORA_RESET 42
#define LORA_DIO1 39
#define LORA_DIO2 38

#define SX126X_CS LORA_CS
#define SX126X_DIO1 LORA_DIO1
#define SX126X_BUSY 40
#define SX126X_RESET LORA_RESET
#define SX126X_DIO2_AS_RF_SWITCH
#define SX126X_RXEN 38
#define SX126X_TXEN RADIOLIB_NC
#define SX126X_DIO3_TCXO_VOLTAGE 1.8
