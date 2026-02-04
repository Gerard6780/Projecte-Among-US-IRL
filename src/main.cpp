#include <Arduino.h>
#include "Config.h"
#include "NetworkManager.h"
#include "RfidReader.h"
#include "GameEngine.h"

// Include specific game headers
#include "WireGame.h"
#include "SimonGame.h"

// ==========================================
// OBJECTS & GLOBALS
// ==========================================
WiFiClient espClient;
PubSubClient mqttClient(espClient);
NetworkManager network(mqttClient);
RfidReader rfid;

GameEngine* currentGame;

// FSM States
enum SystemState {
    STATE_IDLE,
    STATE_AUTHORIZING,
    STATE_GAME_RUNNING,
    STATE_RESULT
};

SystemState currentState = STATE_IDLE;
unsigned long stateStartTime = 0;

// Auth Session Data
String currentPlayerId = "";
String taskType = ""; 
// Note: In a real system, taskType might come from the Card or be fixed per Device.
// Here config defines device type, so we tell the backend "I am a WIRES device".

// ==========================================
// CALLBACKS
// ==========================================
void mqttCallback(char* topic, byte* payload, unsigned int length) {
    String msg;
    for (int i = 0; i < length; i++) {
        msg += (char)payload[i];
    }
    Serial.print("Message arrived [");
    Serial.print(topic);
    Serial.print("]: ");
    Serial.println(msg);

    // Parse JSON
    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, msg);

    if (error) {
        Serial.print("deserializeJson() failed: ");
        Serial.println(error.c_str());
        return;
    }

    // Only process responses if we are waiting for one
    if (currentState == STATE_AUTHORIZING) {
        const char* access = doc["access"]; // "ALLOW", "DENY", "SABOTAGE"
        
        if (strcmp(access, "ALLOW") == 0) {
            Serial.println("Access ALLOWED. Starting Game...");
            // Normal Mode
            currentGame->start(false); 
            currentState = STATE_GAME_RUNNING;
        } 
        else if (strcmp(access, "SABOTAGE") == 0) {
            Serial.println("SABOTAGE MODE Triggered!");
            // Sabotage Mode
            currentGame->start(true); 
            currentState = STATE_GAME_RUNNING;
        } 
        else {
            Serial.println("Access DENIED.");
            currentState = STATE_IDLE; // Or show error state
            // Blink LED Red
            for(int i=0; i<3; i++) {
                digitalWrite(PIN_LED_STATUS, HIGH); delay(100); digitalWrite(PIN_LED_STATUS, LOW); delay(100);
            }
        }
    }
}

// ==========================================
// SETUP
// ==========================================
void setup() {
    Serial.begin(115200);
    
    // Init Hardware
    pinMode(PIN_LED_STATUS, OUTPUT);
    digitalWrite(PIN_LED_STATUS, LOW); // Off

    // Init Managers
    rfid.setup();
    network.setup();
    mqttClient.setCallback(mqttCallback);

    // Init Game
    #ifdef GAME_TYPE_WIRES
        currentGame = new WireGame();
        taskType = "WIRES";
    #elif defined(GAME_TYPE_SIMON)
        currentGame = new SimonGame();
        taskType = "SIMON";
    #else
        #error "No Game Type Selected in Config.h"
    #endif

    currentGame->setup();
    
    Serial.println("System Initialized. State: IDLE");
}

// ==========================================
// MAIN LOOP
// ==========================================
void loop() {
    // 1. Maintain Network (WiFi + MQTT)
    network.loop();

    // 2. FSM SYSTEM
    switch (currentState) {
        case STATE_IDLE:
        {
            String uid = rfid.checkForCard();
            if (uid != "") {
                Serial.println("Card Detected: " + uid);
                currentPlayerId = uid;
                
                // Send Auth Request
                network.sendAuthRequest(currentPlayerId, taskType);
                
                currentState = STATE_AUTHORIZING;
                stateStartTime = millis();
                
                // Indication: LED ON
                digitalWrite(PIN_LED_STATUS, HIGH);
            }
            break;
        }
            
        case STATE_AUTHORIZING:
        {
            // Wait for MQTT Callback (handled asynchronously in network.loop -> mqttCallback)
            // Check Timeout
            if (millis() - stateStartTime > AUTH_TIMEOUT_MS) {
                Serial.println("Auth Timeout.");
                digitalWrite(PIN_LED_STATUS, LOW);
                currentState = STATE_IDLE;
            }
            break;
        }
            
        case STATE_GAME_RUNNING:
        {
            // Execute Game Logic
            GameState gResult = currentGame->loop();
            
            if (gResult != GAME_RUNNING) {
                bool success = (gResult == GAME_WON);
                long duration = millis() - stateStartTime; // Rough duration
                
                Serial.println(success ? "Game WON!" : "Game LOST!");
                
                // Send Result
                network.sendGameResult(currentPlayerId, success, duration);
                
                // Visual Feedback
                // Here we might want to keep the game's LEDs on for a moment
                // But the game loop is over.
                // Reset game hardware (turn off lights)
                currentGame->reset();
                
                currentState = STATE_RESULT;
                stateStartTime = millis();
            }
            break;
        }
            
        case STATE_RESULT:
        {
            // Just a delay state to prevent instant re-read or to show status
            // Maybe blink Status LED Green/Red?
            // For now, fast reset.
            if (millis() - stateStartTime > 2000) {
                digitalWrite(PIN_LED_STATUS, LOW);
                currentState = STATE_IDLE;
            }
            break;
        }
    }
}
