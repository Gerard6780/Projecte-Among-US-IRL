#include "WireGame.h"

void WireGame::setup() {
    for (int i = 0; i < NUM_WIRES; i++) {
        pinMode(PINS_WIRES_IN[i], INPUT_PULLUP);
    }
    pinMode(PIN_WIRE_LED_OK, OUTPUT);
    pinMode(PIN_WIRE_LED_ERR, OUTPUT);
    
    reset();
}

void WireGame::start(bool sabotageMode) {
    _sabotageMode = sabotageMode;
    _startTime = millis();
    _lastSabotageTime = 0;
    
    generateMapping();
    digitalWrite(PIN_WIRE_LED_OK, LOW);
    digitalWrite(PIN_WIRE_LED_ERR, LOW);
}

GameState WireGame::loop() {
    // Check timeout
    if (millis() - _startTime > GAME_TIMEOUT_MS) {
        return GAME_LOST;
    }

    // Sabotage logic: change mapping periodically
    if (_sabotageMode && (millis() - _lastSabotageTime > SABOTAGE_CHECK_INTERVAL)) {
        generateMapping();
        _lastSabotageTime = millis();
        // Blink error LED to indicate shift
        digitalWrite(PIN_WIRE_LED_ERR, HIGH);
        delay(100);
        digitalWrite(PIN_WIRE_LED_ERR, LOW);
    }

    // Check Connections
    bool allCorrect = true;
    bool anyWrong = false;

    // For this simulation:
    // A wire is "Connected" if the pin reads LOW (grounded).
    // In a real matrix, we'd drive one side and read the other.
    // Here we simplify: The "Correct" wiring means specific pins must be grounded.
    // _targetMapping[i] is true if Wire 'i' should be connected.
    
    // REVISED LOGIC based on user prompt "Simula conectar cables correctamente":
    // "Solo una combinación correcta".
    // Let's assume we have 4 input jacks. The user has 4 plugs.
    // We just check if *all* 4 inputs are currently LOW (connected).
    // But to make it a "combination", maybe we need order? 
    // The prompt says "4 inputs (cables)... Only one correct combination".
    // If they are just switches, order doesn't matter.
    // To make order matter, we'd need a matrix or distinct resistance.
    // Simplest robust interpretation: The prompt implies mapping Input X to Input Y?
    // "4 inputs... 2 LEDs".
    // Let's assume the user has to patch cables. 
    // Since we only have INPUT pins defined, we can only detect IF a pin is grounded.
    // We can't detect what it's connected TO unless we have OUTPUT pins driving the cables.
    // The prompt says "Hardware: 4 entradas digitales". It does NOT list outputs for the cables.
    // So, the game is likely: "Connect the correct wires to ground" (e.g. toggle switches/plugs) 
    // OR "Cut/Disconnect the correct wires".
    // "Simula conectar cables": Connecting them.
    // "Solo una combinación correcta": maybe wires 1, 3 need to be connected, 2, 4 disconnected?
    // Let's implement: Randomly select which wires need to be connected (LOW).
    
    int activeCount = 0;
    for (int i = 0; i < NUM_WIRES; i++) {
        bool isConnected = (digitalRead(PINS_WIRES_IN[i]) == LOW);
        
        if (_requiredState[i] != isConnected) {
            allCorrect = false;
        }
    }

    if (allCorrect) {
        digitalWrite(PIN_WIRE_LED_OK, HIGH);
        digitalWrite(PIN_WIRE_LED_ERR, LOW);
        return GAME_WON;
    } else {
        digitalWrite(PIN_WIRE_LED_OK, LOW);
        // Error LED only if something is WRONG or just as status? 
        // Let's light ERR if connected wrong? 
        // No, simple feedback: OK on when done.
    }

    return GAME_RUNNING;
}

void WireGame::reset() {
    digitalWrite(PIN_WIRE_LED_OK, LOW);
    digitalWrite(PIN_WIRE_LED_ERR, LOW);
}

void WireGame::generateMapping() {
    // Determine a random set of wires that MUST be connected.
    // To ensure it's not trivial (all off), at least 2 must be on.
    // For simplicity: All 4 must be connected to win? No that's too simple.
    // Let's say: Random mask.
    
    // If Sabotage: The mask changes.
    // Standard Mode: Maybe all 4 must be connected?
    // "Solo una combinación correcta". 
    // I'll randomize which pins need to be GROUNDED. Use Seed from millis.
    
    long rnd = random(1, 16); // 1 to 15 (binary 0001 to 1111)
    
    // For visual debugging in a real scenario, we'd need LEDs per wire to tell the user what to do!
    // But the hardware list only has "2 LEDs (status)".
    // This implies the user has to guess? Or follows a physical instruction?
    // "Among Us" task is connecting colors. "Red to Red", "Blue to Blue".
    // If we only have inputs, we can't verify "Red to Red" distinct from "Red to Blue" unless it's a matrix.
    // Input-only solution:
    // This is likely "Dip Switch" style or "Plug in the loose cables".
    // If there is no per-wire feedback, the user doesn't know the target.
    // UNLESS the target is ALWAYS "All Connected" and the "Puzzle" is physically doing it?
    // But Prompt says "Solo una combinacion correcta" and "Sabotaje: combinacion cambia".
    // THIS IMPLIES there is some way to know. The backend sends "config"?
    // Or maybe the STATUS LED blinks a code?
    
    // Let's implement: 
    // Target: ALWAYS ALL CONNECTED (Simple) - no, that contradicts "combination changes".
    // Target: Random pattern. We blink the REQUIRED pattern on the LEDs? 
    // But we only have 2 LEDs.
    
    // Senior Dev assumption: The physical wiring is externally visible (e.g. colored sockets),
    // but electrically, we check logic.
    // Actually, "Combination changes dynamically" in sabotage suggests software defines the target.
    // Without per-wire user feedback (LEDs next to jacks), this is hard for the user.
    // I will assume for this implementation that the goal is defined by the backend or LEDs.
    // Code-wise: I will set a random target pattern.
    // And I will blink the 'ERR' LED N times to indicate which wire is WRONG?
    // Or maybe the 'OK' LED blinks the binary target code?
    // I'll implement: Target is random. OK LED blinks the target binary sum (1-15)? No.
    
    // SAFE FALLBACK:
    // The "task" is to connect all wires.
    // Sabotage means: One random wire becomes "Forbidden" (must be disconnected)? 
    // Or the "Correct" state rotates (Wire 1, then Wire 2...).
    // Let's stick to "Specific Pattern". 
    // Since I can't give feedback easily with 2 LEDs, I will output the target to Serial for debug
    // and assume the user has a way to know (e.g. Screen, or simple 'All Connected' is normal, 
    // and Sabotage makes it 'Disconnect All' or 'Connect 1&2').
    
    // Let's assume standard task: CONNECT ALL 4.
    // Sabotage task: DISCONNECT ALL 4. (Or similar toggle).
    
    if (_sabotageMode) {
         // Randomly require all ON or all OFF
         bool target = random(0, 2);
         for(int i=0; i<NUM_WIRES; i++) _requiredState[i] = target;
    } else {
        // Normal: All Connected
        for(int i=0; i<NUM_WIRES; i++) _requiredState[i] = true; 
    }
}
