
// ==========================================
// MINIGAME: SIMON (Secuencia de Memoria)
// ==========================================
// Objetivo: Repetir la secuencia de luces mostrada.
// Hardware: 
// - 4 Botones (Inputs con Pullup)
// - 4 LEDs (Outputs)

// ==========================================
// CONFIGURACIÓN PINES
// ==========================================
// Botones (Conectar a GND)
const int PINS_SIMON_BTNS[] = {34, 35, 32, 33}; 
// LEDs
const int PINS_SIMON_LEDS[] = {25, 26, 27, 14};

const int SIMON_COUNT = 4;
const int LEVELS_TO_WIN = 5; // Niveles para ganar

// ==========================================
// VARIABLES
// ==========================================
int sequence[LEVELS_TO_WIN];
int currentLevel = 0;
int inputIndex = 0;

enum GameState {
    SHOWING_SEQUENCE,
    WAITING_INPUT,
    GAME_OVER,
    GAME_WON,
    START_DELAY
};

GameState state = START_DELAY;
unsigned long lastUpdate = 0;
int showStep = 0; // Pasos para mostrar secuencia
int lastBtnState[] = {HIGH, HIGH, HIGH, HIGH}; // Para detectar flancos

void setup() {
    Serial.begin(115200);
    
    // Configurar Hardware
    for (int i = 0; i < SIMON_COUNT; i++) {
        pinMode(PINS_SIMON_BTNS[i], INPUT_PULLUP);
        pinMode(PINS_SIMON_LEDS[i], OUTPUT);
        digitalWrite(PINS_SIMON_LEDS[i], LOW);
    }
    
    randomSeed(analogRead(0)); // Semilla aleatoria
    
    Serial.println("TASK: SIMON SAYS - READY");
    Serial.println("Press any button to start OR wait 3 seconds...");
    lastUpdate = millis();
}

void loop() {
    switch (state) {
        case START_DELAY:
            if (millis() - lastUpdate > 3000) {
                startGame();
            }
            // Check start button?
            break;
            
        case SHOWING_SEQUENCE:
            handleShowing();
            break;
            
        case WAITING_INPUT:
            handleInput();
            break;
            
        case GAME_WON:
            victoryEffect();
            startGame(); // Restart
            break;
            
        case GAME_OVER:
            failEffect();
            startGame(); // Restart
            break;
    }
}

void startGame() {
    Serial.println("Starting Game...");
    
    // Generate Sequence
    for (int i = 0; i < LEVELS_TO_WIN; i++) {
        sequence[i] = random(0, SIMON_COUNT);
    }
    
    currentLevel = 0;
    inputIndex = 0;
    state = SHOWING_SEQUENCE;
    showStep = 0;
    lastUpdate = millis();
    
    // Blink all to signal start
    delay(500);
    for(int i=0; i<SIMON_COUNT; i++) digitalWrite(PINS_SIMON_LEDS[i], HIGH);
    delay(500);
    for(int i=0; i<SIMON_COUNT; i++) digitalWrite(PINS_SIMON_LEDS[i], LOW);
    delay(1000);
}

void handleShowing() {
    unsigned long now = millis();
    if (now - lastUpdate < 600) return; // Velocidad de muestra
    lastUpdate = now;

    // showStep: Pares = LED ON, Impares = LED OFF
    int seqIndex = showStep / 2;
    bool turnOn = (showStep % 2) == 0;

    if (seqIndex > currentLevel) {
        // Fin de mostrar secuencia actual
        state = WAITING_INPUT;
        inputIndex = 0;
        Serial.println("Your turn!");
        return;
    }

    // Apagar todos primero
    for(int i=0; i<SIMON_COUNT; i++) digitalWrite(PINS_SIMON_LEDS[i], LOW);

    if (turnOn) {
        int targetLed = sequence[seqIndex];
        digitalWrite(PINS_SIMON_LEDS[targetLed], HIGH);
        // Tono opcional si hubiera buzzer
    }
    
    showStep++;
}

void handleInput() {
    // Detectar pulsación
    for (int i = 0; i < SIMON_COUNT; i++) {
        int reading = digitalRead(PINS_SIMON_BTNS[i]);
        
        if (reading == LOW && lastBtnState[i] == HIGH) { // Pressed
            // Feedback visual al pulsar
            digitalWrite(PINS_SIMON_LEDS[i], HIGH);
            
            // Verificar
            int expected = sequence[inputIndex];
            
            if (i == expected) {
                Serial.println("Correct!");
                inputIndex++;
                
                // Nivel completado?
                if (inputIndex > currentLevel) {
                    delay(200); // Pequeña pausa
                    digitalWrite(PINS_SIMON_LEDS[i], LOW); // Apagar último
                    
                    currentLevel++;
                    if (currentLevel >= LEVELS_TO_WIN) {
                        state = GAME_WON;
                    } else {
                        Serial.println("Next Level...");
                        state = SHOWING_SEQUENCE;
                        showStep = 0;
                        lastUpdate = millis();
                        delay(500);
                    }
                }
            } else {
                Serial.println("Wrong! Game Over.");
                state = GAME_OVER;
            }
        } 
        else if (reading == HIGH && lastBtnState[i] == LOW) { // Released
             digitalWrite(PINS_SIMON_LEDS[i], LOW); 
        }
        
        lastBtnState[i] = reading;
    }
}

void victoryEffect() {
    Serial.println("VICTORY!");
    // Knight Rider effect
    for (int k=0; k<3; k++) {
        for(int i=0; i<SIMON_COUNT; i++) { digitalWrite(PINS_SIMON_LEDS[i], HIGH); delay(50); digitalWrite(PINS_SIMON_LEDS[i], LOW); }
        for(int i=SIMON_COUNT-1; i>=0; i--) { digitalWrite(PINS_SIMON_LEDS[i], HIGH); delay(50); digitalWrite(PINS_SIMON_LEDS[i], LOW); }
    }
    delay(1000);
}

void failEffect() {
    // Blink all RED (or all LEDs) 3 times
    for(int k=0; k<3; k++) {
        for(int i=0; i<SIMON_COUNT; i++) digitalWrite(PINS_SIMON_LEDS[i], HIGH);
        delay(200);
        for(int i=0; i<SIMON_COUNT; i++) digitalWrite(PINS_SIMON_LEDS[i], LOW);
        delay(200);
    }
    delay(1000);
}
