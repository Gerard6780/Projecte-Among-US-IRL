#ifndef SIMON_GAME_H
#define SIMON_GAME_H

#include "GameEngine.h"
#include "Config.h"

#ifdef GAME_TYPE_SIMON

#define MAX_LEVELS 10
#define WIN_LEVELS 5 // Number of rounds to win

enum SimonState {
    SIMON_SHOWING,
    SIMON_INPUT
};

class SimonGame : public GameEngine {
public:
    void setup() override;
    void start(bool sabotageMode) override;
    GameState loop() override;
    void reset() override;

private:
    void handleShowingSequence();
    GameState handleInput();

    bool _sabotageMode;
    unsigned long _startTime;
    unsigned long _lastUpdate;
    
    int _sequence[MAX_LEVELS];
    int _currentLevel;
    int _inputIndex;
    int _showState; // Progress through showing sequence
    
    SimonState _gameState;
    int _lastBtnState[SIMON_COUNT];
    bool _btnReleaseWait;
};

#else
// Dummy if not active
class SimonGame : public GameEngine { public: void setup(){} void start(bool s){} GameState loop(){return GAME_WON;} void reset(){} };
#endif

#endif
