#ifndef _VARIANT_ESP32C3_SUPER_MINI_SX1278_NO_LED_MODULE_
#define _VARIANT_ESP32C3_SUPER_MINI_SX1278_NO_LED_MODULE_

#ifdef __cplusplus
extern "C" {
#endif

// ---------- Pulsante (opzionale ma utile) ----------
#define HAS_BUTTON 1
#define BUTTON_PIN 9  // GPIO9 = tasto BOOT

// ---------- LoRa SX1278 ----------
#define USE_RF95  // Driver per SX1276/78

// Pin SPI e LoRa (secondo la tua tabella)
#define LORA_SCK (4)
#define LORA_MISO (5)
#define LORA_MOSI (6)
#define LORA_CS (7)
#define LORA_RESET (1)
#define LORA_DIO0 (0)

// Pin non connessi
#define LORA_DIO1 RADIOLIB_NC
#define LORA_DIO2 RADIOLIB_NC
#define LORA_BUSY RADIOLIB_NC
#define LORA_RXEN RADIOLIB_NC
#define LORA_TXEN RADIOLIB_NC

// ---------- Disabilita tutto ciò che non hai ----------
#define HAS_SCREEN 0   // nessun display
#define HAS_GPS 0      // nessun GPS
#define HAS_BATTERY 0  // nessun monitoraggio batteria (se non hai partitore)

// Se vuoi risparmiare risorse puoi anche disabilitare I2C completamente
// (ma non è obbligatorio, il firmware gestisce l'assenza di dispositivi)
#define HAS_WIRE 0

// Abilita il LedModule PIN 3 e 10 canale 'ledctrl'
// #define ENABLE_LED_CONTROL_MODULE

#ifdef __cplusplus
}
#endif

#endif