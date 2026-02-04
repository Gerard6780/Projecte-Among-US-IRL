#ifndef GAME_ENGINE_H
#define GAME_ENGINE_H

#include <Arduino.h>

enum GameState {
    GAME_RUNNING,
    GAME_WON,
    GAME_LOST
};

class GameEngine {
public:
    virtual void setup() = 0;
    virtual void start(bool sabotageMode) = 0;
    virtual GameState loop() = 0;
    virtual void reset() = 0;
    
    // Virtual destructor to ensure proper cleanup if deleted via base pointer
    virtual ~GameEngine() {}
};

#endif
