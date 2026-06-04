#include "game_settings.h"

// -----------------------------------------------------------------------------
//  GameSettings which shows the values of each parameters in 3 different difficulties.
// -----------------------------------------------------------------------------
GameSettings GameSettings::easy(){
    return {1.3f, 1.0f,  7.f, "EASY"};
    }
GameSettings GameSettings::normal(){
    return {0.8f, 1.5f,  12.f, "NORMAL"};
    }
GameSettings GameSettings::hard(){
    return {0.3f, 2.0f, 15.f, "HARD"}; 
    }
