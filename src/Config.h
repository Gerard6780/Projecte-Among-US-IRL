#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ==========================================
// SYSTEM CONFIGURATION
// ==========================================

// WiFi Credentials
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASS "YOUR_WIFI_PASSWORD"

// MQTT Broker
#define MQTT_SERVER "192.168.1.100" // Backend IP
#define MQTT_PORT 1883
#define MQTT_USER "mqtt_user"
#define MQTT_PASS "mqtt_pass"

// Device Identity
#define DEVICE_ID "game_module_01" 

// Game Type Selection (Uncomment only one)
// #define GAME_TYPE_WIRES
#define GAME_TYPE_SIMON

// ==========================================
// HARDWARE PINS (ESP32)
// ==========================================

// RFID (SPI)
#define PIN_RFID_SDA  21
#define PIN_RFID_SCK  18
#define PIN_RFID_MOSI 23
#define PIN_RFID_MISO 19
#define PIN_RFID_RST  22

// Status LED (Common)
#define PIN_LED_STATUS 2 // Built-in LED

// ==========================================
// MINIGAME 1: WIRES (Conexión de Energía)
// ==========================================
#ifdef GAME_TYPE_WIRES
    // Inputs (The "Wires") - Connect to GND to activate
    const uint8_t PINS_WIRES_IN[] = {32, 33, 25, 26};
    #define NUM_WIRES 4
    
    // Feedback LEDs
    #define PIN_WIRE_LED_ERR 27 
    #define PIN_WIRE_LED_OK  14
#endif

// ==========================================
// MINIGAME 2: SIMON (Secuencia de Control)
// ==========================================
#ifdef GAME_TYPE_SIMON
    // Buttons (Inputs) - Connect to GND
    const uint8_t PINS_SIMON_BTNS[] = {34, 35, 32, 33}; 
    
    // LEDs (Outputs)
    const uint8_t PINS_SIMON_LEDS[] = {25, 26, 27, 14};
    
    #define SIMON_COUNT 4
#endif

// ==========================================
// TIMING & LOGIC
// ==========================================
#define AUTH_TIMEOUT_MS 5000
#define GAME_TIMEOUT_MS 30000 // 30 seconds max per game if not specified
#define SABOTAGE_CHECK_INTERVAL 5000

#endif
