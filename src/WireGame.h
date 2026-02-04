#ifndef WIRE_GAME_H
#define WIRE_GAME_H

#include "GameEngine.h"
#include "Config.h"

#ifdef GAME_TYPE_WIRES

class WireGame : public GameEngine {
public:
    void setup() override;
    void start(bool sabotageMode) override;
    GameState loop() override;
    void reset() override;

private:
    void generateMapping();
    
    bool _sabotageMode;
    unsigned long _startTime;
    unsigned long _lastSabotageTime;
    bool _requiredState[NUM_WIRES];
};

#else
// Dummy class if not selected, or simply exclude from compilation
#endif

#endif
