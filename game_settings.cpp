#include "game_settings.h"

// -----------------------------------------------------------------------------
//  GameSettings which shows the values of each parameters in 3 different difficulties.
// -----------------------------------------------------------------------------
GameSettings GameSettings::easy(){
    return {1.6f, 1.0f,  7.f, "EASY"};
    }
GameSettings GameSettings::normal(){
    return {1.1f, 1.5f,  9.f, "NORMAL"};
    }
GameSettings GameSettings::hard(){
    return {0.3f, 2.0f, 12.f, "HARD"}; 
    }
