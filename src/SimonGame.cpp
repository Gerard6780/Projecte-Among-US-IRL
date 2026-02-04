#include "SimonGame.h"

void SimonGame::setup() {
    for (int i = 0; i < SIMON_COUNT; i++) {
        pinMode(PINS_SIMON_BTNS[i], INPUT_PULLUP);
        pinMode(PINS_SIMON_LEDS[i], OUTPUT);
        digitalWrite(PINS_SIMON_LEDS[i], LOW);
    }
    reset();
}

void SimonGame::start(bool sabotageMode) {
    _sabotageMode = sabotageMode;
    _startTime = millis();
    _currentLevel = 0;
    _inputIndex = 0;
    _gameState = SIMON_SHOWING;
    _lastUpdate = millis();
    
    // Generate full sequence
    for (int i = 0; i < MAX_LEVELS; i++) {
        _sequence[i] = random(0, SIMON_COUNT);
    }
    
    _showState = 0; // Start showing
}

GameState SimonGame::loop() {
    if (millis() - _startTime > GAME_TIMEOUT_MS) {
        return GAME_LOST;
    }

    if (_gameState == SIMON_SHOWING) {
        handleShowingSequence();
    } else if (_gameState == SIMON_INPUT) {
        return handleInput();
    }
    
    return GAME_RUNNING;
}

void SimonGame::reset() {
    for (int i = 0; i < SIMON_COUNT; i++) {
        digitalWrite(PINS_SIMON_LEDS[i], LOW);
    }
}

void SimonGame::handleShowingSequence() {
    unsigned long now = millis();
    if (now - _lastUpdate < 500) return; // Speed of sequence
    _lastUpdate = now;

    // _showState: even = LED ON, odd = LED OFF
    int step = _showState / 2;
    bool ledOn = (_showState % 2) == 0;

    if (step > _currentLevel) {
        _gameState = SIMON_INPUT;
        _inputIndex = 0;
        return;
    }

    // Turn all off first
    for(int i=0; i<SIMON_COUNT; i++) digitalWrite(PINS_SIMON_LEDS[i], LOW);

    if (ledOn) {
        int target = _sequence[step];
        
        // SABOTAGE: Invert Display?
        // "LEDs muestran la secuencia invertida"
        // If target is 0, show 3. 1->2.
        if (_sabotageMode) {
            target = (SIMON_COUNT - 1) - target;
        }
        
        digitalWrite(PINS_SIMON_LEDS[target], HIGH);
    }
    
    _showState++;
}

GameState SimonGame::handleInput() {
    // Detect button press (Falling edge due to INPUT_PULLUP)
    for (int i = 0; i < SIMON_COUNT; i++) {
        int reading = digitalRead(PINS_SIMON_BTNS[i]);
        
        if (reading == LOW && _lastBtnState[i] == HIGH) { // Pressed
            _btnReleaseWait = true;
            // Visual feedback on press
            digitalWrite(PINS_SIMON_LEDS[i], HIGH);
            
            int expected = _sequence[_inputIndex];
            
            // Note: In sabotage, only the DISPLAY is inverted. The core sequence is the same.
            // Prompt: "El jugador debe repetirla (la aleatoria)". 
            // Sabotage: "LEDs muestran la invertida".
            // So if LED 3 lit up (Sabotage for 0), User must press logic 0? 
            // Usually Simon Says means "Press what input matched the light". 
            // If Light 3 lit up, I press Button 3.
            // If Sabotage means "Visual is inverted", it means I SEE Light 3, but the system internally thought '0'.
            // To pass, do I press 3 (Match Visual) or 0 (Match Logic)?
            // "LEDs muestran la secuencia invertida" implies the TRICK is the visual.
            // If the user presses what they SAW, and the system expects Logic, they fail.
            // So the user must know it's sabotage and press the INVERSE of what they saw.
            // i.e. See 3, Press 0.
            
            if (i == expected) {
                // Correct
                _inputIndex++;
                if (_inputIndex > _currentLevel) {
                    // Level Complete
                    _currentLevel++;
                    if (_currentLevel >= WIN_LEVELS) return GAME_WON;
                    
                    _gameState = SIMON_SHOWING;
                    _showState = 0;
                    _lastUpdate = millis();
                    delay(500); // Pause before next sequence
                }
            } else {
                return GAME_LOST;
            }
        }
        else if (reading == HIGH && _lastBtnState[i] == LOW) { // Released
             digitalWrite(PINS_SIMON_LEDS[i], LOW); // Off feedback
        }
        _lastBtnState[i] = reading;
    }
    return GAME_RUNNING;
}
