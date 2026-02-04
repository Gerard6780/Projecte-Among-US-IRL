#include <Arduino.h>

// ==========================================
// CONFIGURACIÓN RÁPIDA
// ==========================================
// Usamos los mismos pines que definimos antes para aprovechar el hardware
// Botón para "Descargar/Robar"
#define PIN_BUTTON 34 

// Barra de Progreso (LEDs)
const int PIN_LEDS[] = {25, 26, 27, 14};
const int NUM_LEDS = 4;

// Tiempo para completar (ms)
#define DOWNLOAD_TIME 5000 

// ==========================================
// VARIABLES
// ==========================================
unsigned long pressStartTime = 0;
bool isDownloading = false;
bool taskCompleted = false;

void setup() {
    Serial.begin(115200);
    
    // Configurar Botón
    pinMode(PIN_BUTTON, INPUT_PULLUP); // Asume que el botón conecta a GND
    
    // Configurar LEDs
    for(int i=0; i<NUM_LEDS; i++) {
        pinMode(PIN_LEDS[i], OUTPUT);
        digitalWrite(PIN_LEDS[i], LOW);
    }
    
    Serial.println("TASK: DOWNLOAD DATA - READY");
    Serial.println("Hold Button on GPIO 34 to Download...");
}

void loop() {
    if (taskCompleted) {
        // Efecto de 'Completado' (Parpadeo rápido o 'Knight Rider')
        for(int i=0; i<NUM_LEDS; i++) digitalWrite(PIN_LEDS[i], HIGH);
        delay(200);
        for(int i=0; i<NUM_LEDS; i++) digitalWrite(PIN_LEDS[i], LOW);
        delay(200);
        return; // Fin del juego, reiniciar ESP para jugar de nuevo
    }

    // Leer Botón (LOW = Presionado con INPUT_PULLUP)
    bool btnPressed = (digitalRead(PIN_BUTTON) == LOW);

    if (btnPressed) {
        if (!isDownloading) {
            // Empezar descarga
            isDownloading = true;
            pressStartTime = millis();
            Serial.println("Downloading...");
        }

        // Calcular Progreso
        unsigned long elapsed = millis() - pressStartTime;
        float progress = (float)elapsed / DOWNLOAD_TIME; // 0.0 a 1.0

        if (progress >= 1.0) {
            taskCompleted = true;
            Serial.println("DOWNLOAD COMPLETE!");
            // Encender todos
            for(int i=0; i<NUM_LEDS; i++) digitalWrite(PIN_LEDS[i], HIGH);
        } else {
            // Actualizar LEDs según porcentaje
            // Mapear 0.0-1.0 a 0-NUM_LEDS
            int ledsLit = (int)(progress * NUM_LEDS) + 1; // +1 para que el primero se encienda pronto
            if (ledsLit > NUM_LEDS) ledsLit = NUM_LEDS;

            for(int i=0; i<NUM_LEDS; i++) {
                if (i < ledsLit) digitalWrite(PIN_LEDS[i], HIGH);
                else digitalWrite(PIN_LEDS[i], LOW);
            }
        }
    } else {
        // Botón soltado
        if (isDownloading) {
            Serial.println("Download Failed/Cancelled.");
            isDownloading = false;
            // Resetear LEDs
            for(int i=0; i<NUM_LEDS; i++) digitalWrite(PIN_LEDS[i], LOW);
        }
    }
    
    delay(20); // Debounce simple
}
