
// ==========================================
// MINIGAME: WIRES (Conexión de Cables)
// ==========================================
// Objetivo: Conectar los 4 cables (poner inputs a GND).
// Hardware: 
// - 4 Cables (conectados a pines, al conectar cierran circuito a GND)
// - 2 LEDs de estado (OK y ERROR)

// ==========================================
// CONFIGURACIÓN PINES
// ==========================================
const int PINS_WIRES_IN[] = {32, 33, 25, 26}; // Cables (INPUT_PULLUP)
const int NUM_WIRES = 4;

const int PIN_WIRE_LED_ERR = 27; 
const int PIN_WIRE_LED_OK  = 14;

// ==========================================
// VARIABLES
// ==========================================
bool taskCompleted = false;

void setup() {
    Serial.begin(115200);
    
    // Configurar Inputs (Cables)
    for (int i = 0; i < NUM_WIRES; i++) {
        pinMode(PINS_WIRES_IN[i], INPUT_PULLUP);
    }
    
    // Configurar LEDs
    pinMode(PIN_WIRE_LED_OK, OUTPUT);
    digitalWrite(PIN_WIRE_LED_OK, LOW);
    
    pinMode(PIN_WIRE_LED_ERR, OUTPUT);
    digitalWrite(PIN_WIRE_LED_ERR, LOW);

    Serial.println("TASK: WIRES - READY");
    Serial.println("Connect all 4 wires to GND to win.");
}

void loop() {
    if (taskCompleted) {
        // Efecto visual de 'Completado' (LED OK parpadeando suave o fijo)
        digitalWrite(PIN_WIRE_LED_OK, HIGH);
        delay(500);
        digitalWrite(PIN_WIRE_LED_OK, LOW);
        delay(500);
        return; 
    }

    // Lógica del Juego: Verificar conexiones
    bool allConnected = true;
    int connectedCount = 0;

    for (int i = 0; i < NUM_WIRES; i++) {
        // Leemos el pin. Si es LOW, está conectado a GND (INPUT_PULLUP).
        bool isConnected = (digitalRead(PINS_WIRES_IN[i]) == LOW);
        
        if (!isConnected) {
            allConnected = false;
        } else {
            connectedCount++;
        }
    }

    if (allConnected) {
        // ¡Victoria!
        resultWin();
    } else {
        // Feedback parcial
        // Encender LED ERROR si falta alguno? O apagarlo?
        // Vamos a mantener OK apagado y ERR encendido si hay 0 conectados?
        // Mejor: ERR encendido si hay algun cable desconectado.
        digitalWrite(PIN_WIRE_LED_OK, LOW);
        digitalWrite(PIN_WIRE_LED_ERR, HIGH); 
        
        // Debug
        // Serial.print("Connected: "); Serial.println(connectedCount);
    }
    
    delay(100);
}

void resultWin() {
    taskCompleted = true;
    Serial.println("WIRES CONNECTED! TASK COMPLETE.");
    
    digitalWrite(PIN_WIRE_LED_ERR, LOW);
    digitalWrite(PIN_WIRE_LED_OK, HIGH);
    
    // Animación de victoria
    for(int i=0; i<5; i++) {
        digitalWrite(PIN_WIRE_LED_OK, LOW); delay(100);
        digitalWrite(PIN_WIRE_LED_OK, HIGH); delay(100);
    }
    digitalWrite(PIN_WIRE_LED_OK, HIGH); // Dejar encendido
}
