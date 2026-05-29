#pragma once
#include <string>

// -----------------------------------------------------------------------------
//  GameSettings
// -----------------------------------------------------------------------------

class GameSettings {
public:
    float       enemySpawnInterval;
    float       coinSpawnInterval; 
    float       startMaxSpeed;  // the initial maximum speed of the player car when it starts.
    std::string label;          // display the name for the difficulty ("EASY", "NORMAL", "HARD").

    static GameSettings easy();
    static GameSettings normal();
    static GameSettings hard();
};
