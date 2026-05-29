#pragma once
#include "car.h"

// -----------------------------------------------------------------------------
//  PlayerCar  –  the F1 car user controls.
// -----------------------------------------------------------------------------

class PlayerCar : public Car {
private:
    float speed;
    float maxSpeed;
    float boostTimer;    // counts down while a speed boost is active 
    float boostAmount;   // extra speed units granted by the active boost
    float invincTimer;   // counts down while the player is invincible 

    void keepOnRoad();

public:
    PlayerCar(float x, float y, float maxSpeed = 12.f);

    float getSpeed() const { return speed; }
    void rampUp();
    void applySpeedBoost(float extraSpeed, float duration);
    void applyInvincibility(float duration);
    bool isInvincible() const { return invincTimer > 0.f; }
    void update(float dt, float scrollSpeed) override;  
};
